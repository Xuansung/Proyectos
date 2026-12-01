import cv2
import mediapipe as mp
from mediapipe.tasks import python
from mediapipe.tasks.python import vision
import math
import time
import sys
import multiprocessing
from multiprocessing import Process, Queue


def hand_detection_worker(model_path, result_queue, stop_event):
    """
    Worker process that handles camera capture and hand detection.
    Runs in a separate process to avoid blocking the main game loop.
    """
    import os

    # Ensure display is accessible (for Linux/X11)
    if "DISPLAY" not in os.environ and os.path.exists("/tmp/.X11-unix"):
        # Try to set DISPLAY if not set
        os.environ["DISPLAY"] = ":0"

    # Initialize MediaPipe hands
    mp_hands = mp.solutions.hands

    # Create HandLandmarker options
    base_options = python.BaseOptions(model_asset_path=model_path)
    options = vision.HandLandmarkerOptions(
        base_options=base_options,
        num_hands=2,  # Detect up to 2 hands
        min_hand_detection_confidence=0.5,
        min_hand_presence_confidence=0.5,
        min_tracking_confidence=0.5,
        running_mode=vision.RunningMode.VIDEO,
    )

    # Create HandLandmarker
    detector = vision.HandLandmarker.create_from_options(options)

    # Timestamp for VIDEO mode (use actual time)
    start_time = time.time()

    # Start webcam
    cap = cv2.VideoCapture(0)
    if not cap.isOpened():
        print("Error: No se pudo acceder a la cámara")
        result_queue.put((None, None))  # Signal error
        return

    # Set camera properties
    cap.set(cv2.CAP_PROP_FRAME_WIDTH, 320)
    cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 240)
    cap.set(cv2.CAP_PROP_FPS, 15)  # Set camera FPS to 15

    try:
        while not stop_event.is_set():
            ret, frame = cap.read()
            if not ret:
                continue

            # Calculate timestamp for VIDEO mode (milliseconds since start)
            timestamp_ms = int((time.time() - start_time) * 1000)

            # Flip frame horizontally for mirror effect
            frame = cv2.flip(frame, 1)

            # Convert BGR to RGB
            rgb_frame = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)
            mp_image = mp.Image(image_format=mp.ImageFormat.SRGB, data=rgb_frame)

            # Detect hands using VIDEO mode
            detection_result = detector.detect_for_video(mp_image, timestamp_ms)

            # Process hand positions
            hand_positions = [None, None]

            if detection_result.hand_landmarks:
                for i, hand_landmarks in enumerate(
                    detection_result.hand_landmarks[:2]
                ):  # Process up to 2 hands
                    # Get wrist position (landmark 0)
                    wrist_y = hand_landmarks[0].y
                    idx_mcp = hand_landmarks[5]
                    pinky_mcp = hand_landmarks[17]
                    rot = math.atan2(pinky_mcp.y - idx_mcp.y, pinky_mcp.x - idx_mcp.x)
                    # Check handedness
                    if i < len(detection_result.handedness):
                        # Get the first category (most likely handedness)
                        category = detection_result.handedness[i][0]
                        handedness = category.display_name
                        confidence = category.score

                        # ¡IMPORTANTE! Debido al flip horizontal, invertimos izquierda/derecha
                        # Lo que MediaPipe detecta como "Left" es en realidad la mano derecha en el espejo
                        # Lo que MediaPipe detecta como "Right" es en realidad la mano izquierda en el espejo

                        # CORRECCIÓN: Invertir la asignación
                        if (
                            handedness == "Right" and confidence > 0.7
                        ):  # Mano IZQUIERDA real -> Jugador 1
                            hand_positions[0] = (
                                wrist_y,
                                -rot,
                            )  # Player 1 (lado izquierdo)
                        elif (
                            handedness == "Left" and confidence > 0.7
                        ):  # Mano DERECHA real -> Jugador 2
                            hand_positions[1] = (
                                wrist_y,
                                rot,
                            )  # Player 2 (lado derecho)

            # Send hand positions to main process (non-blocking)
            if not result_queue.full():
                result_queue.put(hand_positions)

            # Always show camera window with landmarks
            display_frame = frame.copy()
            # Always draw landmarks
            _draw_landmarks_worker(display_frame, detection_result, mp_hands)

            # Show frame in separate window (always visible)
            try:
                cv2.imshow("Hand Tracking", display_frame)
                cv2.waitKey(1)
            except Exception:
                # If display fails, continue without showing window
                # (hand detection still works)
                pass

    finally:
        cap.release()
        cv2.destroyAllWindows()


def _draw_landmarks_worker(frame, detection_result, mp_hands):
    """Draw hand landmarks on frame for visualization (worker process)."""
    if detection_result.hand_landmarks:
        for hand_landmarks in detection_result.hand_landmarks:
            # Manual drawing for compatibility
            h, w, _ = frame.shape
            for i, landmark in enumerate(hand_landmarks):
                x = int(landmark.x * w)
                y = int(landmark.y * h)
                if i == 0:  # Wrist landmark used for movement
                    cv2.circle(frame, (x, y), 8, (0, 0, 255), -1)  # Red, larger
                else:
                    cv2.circle(frame, (x, y), 3, (0, 255, 0), -1)

            # Draw connections
            connections = mp_hands.HAND_CONNECTIONS
            for connection in connections:
                start_idx, end_idx = connection
                if start_idx < len(hand_landmarks) and end_idx < len(hand_landmarks):
                    x1 = int(hand_landmarks[start_idx].x * w)
                    y1 = int(hand_landmarks[start_idx].y * h)
                    x2 = int(hand_landmarks[end_idx].x * w)
                    y2 = int(hand_landmarks[end_idx].y * h)
                    cv2.line(frame, (x1, y1), (x2, y2), (0, 0, 255), 2)


class HandDetector:
    def __init__(self, model_path):
        """Initialize the hand detector with multiprocessing support."""
        self.model_path = model_path

        # Ensure multiprocessing is set up correctly
        # On Linux, 'fork' is default and works fine
        # On Windows/macOS, 'spawn' is needed but we'll let it use defaults
        if hasattr(multiprocessing, "set_start_method"):
            try:
                if sys.platform.startswith("win") or sys.platform == "darwin":
                    multiprocessing.set_start_method("spawn", force=False)
                else:
                    multiprocessing.set_start_method("fork", force=False)
            except (RuntimeError, ValueError):
                pass

        # Create queues for inter-process communication
        self.result_queue = Queue(maxsize=2)  # Store latest hand positions

        # Event to signal worker process to stop
        self.stop_event = multiprocessing.Event()

        # Start worker process
        self.worker_process = Process(
            target=hand_detection_worker,
            args=(model_path, self.result_queue, self.stop_event),
        )
        self.worker_process.start()

        # Hand positions (normalized to game height)
        self.hand_positions = [None, None]  # [player1_y, player2_y]

    def update(self):
        """
        Update hand positions from worker process.
        Non-blocking - reads latest positions from queue.
        """
        # Get latest hand positions from worker process (non-blocking)
        # Clear old positions first to get the latest
        while not self.result_queue.empty():
            try:
                self.hand_positions = self.result_queue.get_nowait()
            except Exception:
                break

    def get_hand_y_positions(self, game_height):
        """
        Get normalized Y positions for both players.
        Returns: (player1_y, player2_y) in game coordinates
        Maps a lower portion of the camera frame to the full game height
        so hands don't need to be raised as high.
        """
        p1_y = None
        p2_y = None

        # Map bottom 70% of camera frame (0.3 to 1.0) to full game height
        # This means hands can stay lower and still control the paddle
        camera_min = 0.3  # Start mapping from 30% down the frame
        camera_max = 1.0  # Bottom of frame
        camera_range = camera_max - camera_min

        p1_state = self.hand_positions[0]
        p2_state = self.hand_positions[1]

        p1_wrist_y = p1_state[0] if isinstance(p1_state, (tuple, list)) else p1_state
        p2_wrist_y = p2_state[0] if isinstance(p2_state, (tuple, list)) else p2_state

        if p1_wrist_y is not None:
            wrist_y = max(camera_min, min(camera_max, p1_wrist_y))
            normalized = (wrist_y - camera_min) / camera_range
            p1_y = (1 - normalized) * game_height

        if p2_wrist_y is not None:
            wrist_y = max(camera_min, min(camera_max, p2_wrist_y))
            normalized = (wrist_y - camera_min) / camera_range
            p2_y = (1 - normalized) * game_height

        return p1_y, p2_y

    def get_hand_y_and_rotations(self, game_height):
        p1_y, p2_y = self.get_hand_y_positions(game_height)

        p1_state = self.hand_positions[0]
        p2_state = self.hand_positions[1]

        p1_rot = p1_state[1] if isinstance(p1_state, (tuple, list)) else None
        p2_rot = p2_state[1] if isinstance(p2_state, (tuple, list)) else None

        return p1_y, p2_y, p1_rot, p2_rot

    def release(self):
        """Release resources and stop worker process."""
        # Signal worker to stop
        self.stop_event.set()

        # Wait for worker to finish (with timeout)
        self.worker_process.join(timeout=2.0)

        # Force terminate if still running
        if self.worker_process.is_alive():
            self.worker_process.terminate()
            self.worker_process.join()
