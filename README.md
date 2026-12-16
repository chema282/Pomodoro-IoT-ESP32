# Temporizador Pomodoro IoT — ESP32, LVGL y Google Sheets

[![ESP32](https://img.shields.io/badge/MCU-ESP32%20CYD%202.8%22-007A87.svg)](#hardware-y-pinout)
[![GUI](https://img.shields.io/badge/GUI-LVGL%20%2B%20SquareLine-1B4D6E.svg)](#arquitectura-y-dependencias)
[![Cloud](https://img.shields.io/badge/IoT-Google%20Sheets%20API-2E7D32.svg)](#configuración-y-despliegue)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

Dispositivo físico de escritorio basado en **ESP32** con pantalla táctil TFT de `2,8"` (`320 × 240`) e interfaz gráfica desarrollada con **LVGL** y **SquareLine Studio**. Permite seleccionar asignatura, ajustar la duración de la sesión mediante un arco táctil, recibir aviso acústico al finalizar y registrar automáticamente cada sesión completada en **Google Sheets** por Wi-Fi mediante **Google Apps Script**.

## Características

* **Interfaz táctil interactiva (LVGL):** selección de duración arrastrando un arco circular (`Start` / `Pause` / `Stop`), bloqueo de cambio de pantalla mientras el temporizador está activo y selector rápido de asignaturas.
* **Registro automático en la nube (IoT Data Logging):** al terminar una sesión, el ESP32 realiza una petición HTTPS (`GET` con redirección estricta) a un endpoint de **Google Apps Script** que añade una fila con `Fecha | Asignatura | Minutos | Horas` en Google Sheets.
* **Aviso acústico local:** secuencia de tonos mediante buzzer pasivo al finalizar cada bloque de estudio.

## Hardware y pinout

| Componente | Especificación | Pines ESP32 |
| :--- | :--- | :--- |
| **Placa principal** | **ESP32-2432S028R** (*Cheap Yellow Display*, ESP32 dual-core + TFT `2,8"` `320 × 240`) | Integrado (`TFT_eSPI`) |
| **Panel táctil resistivo** | Controlador `XPT2046` sobre bus `VSPI` | `IRQ: 36` · `MOSI: 32` · `MISO: 39` · `CLK: 25` · `CS: 33` |
| **Buzzer pasivo** | Señal de aviso por tonos (`1000 / 1500 / 2000 Hz`) | `GPIO 22` |

## Arquitectura y dependencias

* **Lenguaje:** C / C++ (Arduino IDE para ESP32).
* **Librerías necesarias:**
  * `LVGL` (motor gráfico embebido)
  * `TFT_eSPI` (driver de pantalla)
  * `XPT2046_Touchscreen` (lectura táctil resistiva por SPI)
  * `WiFi`, `HTTPClient` y `WiFiClientSecure` (incluidas en el core de ESP32)
* **Diseño de interfaz:** exportado desde **SquareLine Studio** (`ui.c`, `ui_Screen1.c`, `ui_Screen2.c`, `ui_helpers.c`) dentro de [`pomodoro_completo/`](pomodoro_completo/).

> **Nota sobre `TFT_eSPI`:** en placas `ESP32-2432S028R` (CYD) es imprescindible configurar el archivo `User_Setup.h` de la librería `TFT_eSPI` acorde al modelo concreto de pantalla. Puede tomarse como referencia la configuración documentada en [Random Nerd Tutorials (LVGL + ESP32-2432S028R)](https://randomnerdtutorials.com/lvgl-cheap-yellow-display-esp32-2432s028r/).

## Configuración y despliegue

### 1. Configurar el endpoint en Google Sheets
1. Crea una hoja de cálculo en Google Sheets y abre **Extensiones → Apps Script**.
2. Pega el contenido del archivo [`appscript`](appscript) en el editor.
3. Pulsa **Implementar → Nueva implementación → Aplicación web** (acceso para cualquier usuario) y copia el **ID del script** de la URL generada (`.../macros/s/<GOOGLE_SCRIPT_ID>/exec`).

### 2. Configurar credenciales y compilar en Arduino IDE
1. Abre [`pomodoro_completo/pomodoro_completo.ino`](pomodoro_completo/pomodoro_completo.ino) en Arduino IDE (todos los archivos `.c`/`.h` de la UI ya están incluidos en la misma carpeta).
2. Rellena tus credenciales y el identificador del script en las líneas superiores:
   ```cpp
   const char* ssid = "TU_WIFI";
   const char* password = "TU_PASSWORD";
   String GOOGLE_SCRIPT_ID = "TU_GOOGLE_SCRIPT_ID";
   ```
3. Selecciona la placa **ESP32 Dev Module**, compila y sube el firmware. Si los colores apareciesen invertidos según la revisión del panel CYD, cambia `tft.invertDisplay(1)` a `0` en `setup()`.

## Estructura del repositorio

```text
Pomodoro-IoT-ESP32/
├── appscript                        # Script doGet() de Google Apps Script → Google Sheets
├── pomodoro_completo/
│   ├── pomodoro_completo.ino        # Lógica del temporizador, táctil XPT2046, buzzer y cliente HTTPS
│   ├── ui.c / ui.h                  # Inicialización de interfaz generada con SquareLine Studio
│   ├── ui_Screen1.c / ui_Screen2.c  # Pantallas de temporizador y selector de asignaturas
│   └── ui_helpers.c / ui_helpers.h  # Utilidades de interfaz LVGL
├── LICENSE
└── README.md
```

## Autor

**José María López Sánchez** — Ingeniería Electrónica, Robótica y Mecatrónica (UMA)  
Portfolio: [chema282.github.io](https://chema282.github.io) · GitHub: [@chema282](https://github.com/chema282)

## Licencia

Distribuido bajo licencia [MIT](LICENSE).
