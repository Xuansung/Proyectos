# Pipipong

## Mensaje para mis ñemas

Mis queridas ñemas,

Abajo tienen las instrucciones de instalación de todas las dependencias
para este proyecto de ñema. Es muy importante que instalen **Python 3.12**
ya que no va a funcionar con versiones más recientes.

Atentamente,
ñema

## Instalación

Ejecute este comando para instalar `uv`, gestor de paquetes para python:
- Windows: `powershell -ExecutionPolicy ByPass -c "irm https://astral.sh/uv/install.ps1 | iex"`
- Linux: a través de gestores de paquetes o con `curl -LsSf https://astral.sh/uv/install.sh | sh`

A continuación, tiene que clonar el proyecto y ejecutar estos comandos dentro del directorio del proyecto:
```
uv venv --python 3.12
uv pip install -r requirements.txt
```

Para ejecutar el juego, utilicen `uv run main.py`

