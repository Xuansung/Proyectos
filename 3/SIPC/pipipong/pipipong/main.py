import pygame
import pymunk
import math
from hands import HandDetector

WHITE = pygame.Color(255, 255, 255)
BLACK = pygame.Color(0, 0, 0)


def to_surface_position(surface_height, position):
    return (position[0], -position[1] + surface_height)


class Ball:
    INITIAL_VELOCITY = (300, 300)

    def __init__(self, space, position):
        self.body = pymunk.Body()
        self.body.position = position
        self.body.velocity = self.INITIAL_VELOCITY
        self.radius = 8
        self.shape = pymunk.Circle(self.body, self.radius)
        self.shape.density = 1
        self.shape.elasticity = 1
        self.shape.collision_type = 1
        space.add(self.body, self.shape)

    def draw(self, surface):
        pygame.draw.circle(
            surface,
            WHITE,
            to_surface_position(surface.get_height(), self.body.position),
            self.radius,
        )


class Wall:
    def __init__(self, space, point_1, point_2, collision_type=None):
        self.body = pymunk.Body(body_type=pymunk.Body.STATIC)
        self.thickness = 10
        self.shape = pymunk.Segment(self.body, point_1, point_2, radius=self.thickness)
        self.shape.elasticity = 1
        if collision_type:
            self.shape.collision_type = collision_type
        space.add(self.body, self.shape)

    def draw(self, surface):
        pygame.draw.line(
            surface,
            WHITE,
            to_surface_position(surface.get_height(), self.shape.a),
            to_surface_position(surface.get_height(), self.shape.b),
            self.thickness,
        )


class Player:
    SIZE = ((0, 60), (0, -60), 10)

    def __init__(
        self,
        space,
        position,
        walls_offset,
    ):
        self.body = pymunk.Body(body_type=pymunk.Body.KINEMATIC)
        self.body.position = position
        self.shape = pymunk.Segment(self.body, *self.SIZE)
        self.shape.elasticity = 1
        space.add(self.body, self.shape)

        self._walls_offset = walls_offset
        self.target_y = position[1]

    def draw(self, surface):
        p1 = to_surface_position(
            surface.get_height(), self.body.local_to_world(self.shape.a)
        )
        p2 = to_surface_position(
            surface.get_height(), self.body.local_to_world(self.shape.b)
        )
        pygame.draw.line(surface, WHITE, p1, p2, self.SIZE[-1])

    def _update_hand_control(self):
        # Directly set paddle position to match hand position
        new_y = self.target_y

        # Paddle is 120 pixels tall (from -60 to +60 in local coordinates)
        # Keep within bounds: clamp to ensure paddle doesn't go outside walls
        paddle_half_height = 60
        min_y = (
            self._walls_offset[0] + 10 + paddle_half_height
        )  # Bottom wall + padding + half paddle
        max_y = (
            self._walls_offset[1] - 10 - paddle_half_height
        )  # Top wall - padding - half paddle

        # Clamp the position
        new_y = max(min_y, min(max_y, new_y))

        # Update position directly (no smoothing, no threshold)
        self.body.position = (self.body.position[0], new_y)

    def update(self, delta=None):
        self._update_hand_control()


class PipipongHands:
    def __init__(self, width, height):
        self._width = width
        self._hand_rots = [None, None]
        self._serve_pending = False
        self._serve_loser = None
        self._serve_elapsed = 0.0
        self._serve_hold_s = 3.0
        self._serve_base_rot = None
        self._serve_max_twist_deg = 90
        self._serve_max_angle_deg = 60
        self._serve_invert = 1
        self._height = height
        self._fps = 60
        self._match_time = 0.0
        self._speed_growth = 0.03
        self._max_speed_multiplier = 3.0
        self._game_running = False
        self._score_1 = 0
        self._score_2 = 0
        self.hand_controller = HandDetector("models/hand_landmarker.task")

    def _init_pymunk(self):
        self._space = pymunk.Space()
        self._ball = Ball(self._space, (self._width / 2.0, self._height / 2.0))
        WALL_OFFSET = 25
        self._wall_left = Wall(
            self._space,
            (WALL_OFFSET, WALL_OFFSET),
            (WALL_OFFSET, self._height - WALL_OFFSET),
            2,
        )
        self._wall_right = Wall(
            self._space,
            (self._width - WALL_OFFSET, WALL_OFFSET),
            (self._width - WALL_OFFSET, self._height - WALL_OFFSET),
            3,
        )
        self._wall_down = Wall(
            self._space,
            (WALL_OFFSET, WALL_OFFSET),
            (self._width - WALL_OFFSET, WALL_OFFSET),
        )
        self._wall_up = Wall(
            self._space,
            (WALL_OFFSET, self._height - WALL_OFFSET),
            (self._width - WALL_OFFSET, self._height - WALL_OFFSET),
        )
        self._player_1 = Player(
            self._space,
            (WALL_OFFSET * 2, self._height / 2),
            (WALL_OFFSET, self._height - WALL_OFFSET),
        )
        self._player_2 = Player(
            self._space,
            (self._width - WALL_OFFSET * 2, self._height / 2),
            (WALL_OFFSET, self._height - WALL_OFFSET),
        )

        self._space.on_collision(1, 2, begin=self._goal_left)
        self._space.on_collision(1, 3, begin=self._goal_right)

    def _init_pygame(self):
        pygame.init()
        self._display = pygame.display.set_mode((self._width, self._height))
        pygame.display.set_caption("Pipipong - Control por Manos")
        self._clock = pygame.time.Clock()
        self._font = pygame.font.SysFont(None, 72)
        self._small_font = pygame.font.SysFont(None, 24)
        self._count_font = pygame.font.SysFont(None, 140)

    def _init_game(self):
        self._init_pygame()
        self._init_pymunk()

    def _process_events(self):
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                self._game_running = False
            elif event.type == pygame.KEYDOWN:
                if event.key == pygame.K_ESCAPE:
                    self._game_running = False
                elif event.key == pygame.K_r:
                    # Reset scores
                    self._score_1 = 0
                    self._score_2 = 0
                    self._match_time = 0.0

    def _update_game_state(self, delta):
        self.hand_controller.update()
        p1_y, p2_y, p1_rot, p2_rot = self.hand_controller.get_hand_y_and_rotations(
            self._height
        )

        self._hand_rots[0] = p1_rot
        self._hand_rots[1] = p2_rot

        if p1_y is not None:
            self._player_1.target_y = p1_y
        if p2_y is not None:
            self._player_2.target_y = p2_y

        self._player_1.update(delta)
        self._player_2.update(delta)

        self._space.step(1 / self._fps)

        if self._serve_pending:
            self._serve_elapsed += delta
            self._ball.body.position = (self._width / 2, self._height / 2)
            self._ball.body.velocity = (0, 0)

            if self._serve_base_rot is None and self._serve_loser is not None:
                rot = self._hand_rots[self._serve_loser - 1]
                if rot is not None:
                    self._serve_base_rot = rot

            if self._serve_elapsed >= self._serve_hold_s:
                self._launch_serve()
            return

        self._match_time += delta
        self._apply_ball_speed()

    def _speed_multiplier(self):
        mult = 1.0 + self._speed_growth * self._match_time
        return min(mult, self._max_speed_multiplier)

    def _apply_ball_speed(self):
        m = self._speed_multiplier()
        vx, vy = self._ball.body.velocity
        speed = (vx**2 + vy**2) ** 0.5
        init_speed = (
            Ball.INITIAL_VELOCITY[0] ** 2 + Ball.INITIAL_VELOCITY[1] ** 2
        ) ** 0.5
        target_speed = init_speed * m
        if speed == 0:
            return
        scale = target_speed / speed
        self._ball.body.velocity = (vx * scale, vy * scale)

    def _wrap_pi(self, angle):
        return (angle + math.pi) % (2 * math.pi) - math.pi

    def _start_serve(self, loser_player: int):
        self._serve_pending = True
        self._serve_loser = loser_player
        self._serve_elapsed = 0.0
        self._serve_base_rot = None
        self._match_time = 0.0

        self._ball.body.position = (self._width / 2, self._height / 2)
        self._ball.body.velocity = (0, 0)

    def _serve_angle_rad(self):
        if not self._serve_pending or self._serve_loser is None:
            return 0.0

        rot = self._hand_rots[self._serve_loser - 1]
        if rot is None:
            return 0.0

        if self._serve_base_rot is None:
            return 0.0

        delta = self._wrap_pi(rot - self._serve_base_rot)

        max_twist = math.radians(self._serve_max_twist_deg)
        delta = max(-max_twist, min(max_twist, delta))

        max_angle = math.radians(self._serve_max_angle_deg)
        angle = (delta / max_twist) * max_angle

        return angle * self._serve_invert

    def _launch_serve(self):
        angle = self._serve_angle_rad()

        base_speed = (
            Ball.INITIAL_VELOCITY[0] ** 2 + Ball.INITIAL_VELOCITY[1] ** 2
        ) ** 0.5

        dir_x = 1 if self._serve_loser == 1 else -1

        vx = math.cos(angle) * base_speed * dir_x
        vy = math.sin(angle) * base_speed

        self._ball.body.position = (self._width / 2, self._height / 2)
        self._ball.body.velocity = (vx, vy)

        self._serve_pending = False
        self._serve_loser = None
        self._serve_base_rot = None
        self._match_time = 0.0

    def _ball_reset(self, arbiter, space, data):
        self._ball.body.position = (self._width / 2, self._height / 2)
        m = self._speed_multiplier()
        vx, vy = Ball.INITIAL_VELOCITY
        self._ball.body.velocity = (vx * m, vy * m)
        return False

    def _goal_left(self, arbiter, space, data):
        self._score_2 += 1
        self._start_serve(loser_player=1)
        return False

    def _goal_right(self, arbiter, space, data):
        self._score_1 += 1
        self._start_serve(loser_player=2)
        return False

    def _tick(self):
        return self._clock.tick(self._fps) / 1000.0

    def _draw_center_line(self):
        center_p1 = (
            self._width / 2,
            to_surface_position(self._height, self._wall_up.shape.a)[1],
        )
        center_p2 = (
            self._width / 2,
            to_surface_position(self._height, self._wall_down.shape.a)[1],
        )
        pygame.draw.line(self._display, WHITE, center_p1, center_p2, 5)

    def _draw_score(self):
        s1 = self._font.render(str(self._score_1), True, WHITE)
        s2 = self._font.render(str(self._score_2), True, WHITE)
        y = 50
        self._display.blit(s1, (self._width * 0.25 - s1.get_width() / 2, y))
        self._display.blit(s2, (self._width * 0.75 - s2.get_width() / 2, y))

    def _draw_instructions(self):
        """Draw minimal instructions."""
        esc_text = self._small_font.render("ESC para salir", True, WHITE)
        # Posición en la esquina inferior derecha
        self._display.blit(
            esc_text, (self._width - esc_text.get_width() - 40, self._height - 70)
        )

    def _draw_serve_countdown(self):
        """Draw a countdown while the serve is pending, on the side of the player who serves."""
        if not self._serve_pending:
            return

        remaining = max(0.0, self._serve_hold_s - self._serve_elapsed)

        # With short serve times (e.g. 0.8s) show decimals; otherwise show 3..2..1.
        if remaining >= 1.0:
            counter_txt = str(int(math.ceil(remaining)))
        else:
            counter_txt = f"{remaining:.1f}"

        # Place the countdown on the side of the player who is serving (the one who lost the point).
        if self._serve_loser == 1:
            cx = self._width * 0.25  # lado jugador 1 (izquierda)
        elif self._serve_loser == 2:
            cx = self._width * 0.75  # lado jugador 2 (derecha)
        else:
            cx = self._width * 0.5  # fallback

        top_y = 120  # ajusta si lo quieres más arriba/abajo

        counter_surf = self._count_font.render(counter_txt, True, WHITE)
        self._display.blit(counter_surf, (cx - counter_surf.get_width() / 2, top_y))

        label = self._small_font.render("SAQUE", True, WHITE)
        label_y = top_y + counter_surf.get_height() - 5
        self._display.blit(label, (cx - label.get_width() / 2, label_y))

        if self.hand_controller and self._serve_loser is not None:
            hint = self._small_font.render("Gira la mano para apuntar", True, WHITE)
            hint_y = label_y + label.get_height() + 2
            self._display.blit(hint, (cx - hint.get_width() / 2, hint_y))

    def _draw_game(self):
        self._display.fill(BLACK)
        self._draw_serve_countdown()
        self._draw_instructions()

        # Draw game elements
        self._draw_center_line()
        self._draw_score()
        self._ball.draw(self._display)
        self._wall_left.draw(self._display)
        self._wall_right.draw(self._display)
        self._wall_up.draw(self._display)
        self._wall_down.draw(self._display)
        self._player_1.draw(self._display)
        self._player_2.draw(self._display)

        # Draw UI elements (on top of game)
        self._draw_instructions()

        pygame.display.flip()

    def start_game(self):
        self._init_game()
        self._game_running = True
        while self._game_running:
            delta = self._tick()
            self._process_events()
            self._update_game_state(delta)
            self._draw_game()

        # Cleanup
        if self.hand_controller:
            self.hand_controller.release()
        pygame.quit()


def main():
    pipipong = PipipongHands(1280, 720)
    pipipong.start_game()


if __name__ == "__main__":
    main()
