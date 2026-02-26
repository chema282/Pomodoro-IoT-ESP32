## *IoT Pomodoro Timer*

Un temporizador Pomodoro físico diseñado desde cero para mejorar la productividad, con registro automático de sesiones en la nube. Creado como proyecto personal aplicando conocimientos del Grado en Ingeniería electrónica, robótica y mecatrónica (GIERM).

## Características
-Temporizador visual personalizable para técnica Pomodoro 

-IoT Data Logging: Conexión WiFi para enviar automáticamente el registro de cada sesión completada a una base de datos en Google Sheets.

-Interfaz gráfica intuitiva.

## Hardware Utilizado
-Módulo de pantalla táctil TFT LCD ESP32 de 2,8 pulgadas, placa de desarrollo de doble núcleo ESP-32 WIFI BLE de 2,8

-Otros componentes: Buzzer pasivo

## Software y Tecnologías
-Lenguaje: C++

-Programa usado para el diseño de la interfaz: SquareLine Studio

-API de Google Apps Script para la conexión con Google Sheets.

-Motor Gráfico (GUI): Interfaz desarrollada usando la librería de código abierto LVGL (Light and Versatile Graphics Library).

## Aclaración IMPORTANTE❗❗
Si es la primera vez que se usa una pantalla táctil TFT LCD ESP32 (o conocida como Cheap Yellow Display Board) se recomienda seguir el tutorial (y en definitiva, todos los tutoriales de la pantalla) hechos por Random
Nerd tutorials: https://randomnerdtutorials.com/lvgl-cheap-yellow-display-esp32-2432s028r/
Esto es debido a que el programa funciona según el archivo User_Setup.h del tutorial, si se usa otro no funcionaría.

Para incluir la interfaz del pomodoro, se deben añadir a la misma carpeta donde se encuentre el archivo .ino (ya se encuentra incluido)

Para hacer que los datos del microprocesador se guarden en la hoja de cálculo, es necesario usar el AppScript de la propia hoja (se proporciona). Para ello, se abre la Hoja de Cálculo-> Extensiones -> AppScript y se pega el contenido. Se puede modificar para que haga lo que se desea con los datos.
