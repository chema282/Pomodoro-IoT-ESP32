#include <lvgl.h> //para dibujar
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h> // para detectar la presion
#include "ui.h" //el dibujo de pomodoro
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

const char* ssid = "DIGIFIBRA-4Q4S"; //El nombre de mi wifi
const char* password = "HketeK2ERbyy"; //Contraseña
String GOOGLE_SCRIPT_ID = "AKfycbw5HJE_WbNZHqD__1VR77-Qn2m9y0BBSf968ECcyL7NskduWce4a25oqCEM3PzUreRk"; //El Id que nos da la hoja de cálculo

// ---------------------------------------------------------
// OJO, CONFIGURACIÓN DEL TÁCTIL, PUEDE CAMBIAR SEGÚN EL MODELO
// ---------------------------------------------------------
#define XPT2046_IRQ 36 // táctil avisa al ESP32 cuando detecta un toque
#define XPT2046_MOSI 32 //envia datos al tactil
#define XPT2046_MISO 39 //recibe datos del tactil
#define XPT2046_CLK 25
#define XPT2046_CS 33

// Variables usadas 
bool timer_activo = false;       
unsigned long tiempo_anterior = 0; 
int segundos_restantes = 0;      
String asignatura_actual = ""; 
int tiempo_inicial = 0;

// Enviar los datos a la nube
void enviar_a_google(String asig, int tiempo_minutos) {
    if(WiFi.status() == WL_CONNECTED) {
        WiFiClientSecure client;
        client.setInsecure(); 
        HTTPClient http;
        
        // Crear una copia para sustituir los espacios, así se evita el error codigo 400 ( por los espacios ), se puede evitar si las asignaturas que ponemos son sin espacios
        String asig_url = asig;
        asig_url.replace(" ", "%20"); 
    
        String url = "https://script.google.com/macros/s/" + GOOGLE_SCRIPT_ID + "/exec?asignatura=" + asig_url + "&tiempo=" + String(tiempo_minutos);
        
        Serial.println("Enviando datos a Google...");
        Serial.println(url);

        http.begin(client, url);
        http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
        int codigo_respuesta = http.GET();
        
        //Depuración
        if (codigo_respuesta == 200) {  // Solo 200 es éxito real
            Serial.print("¡Éxito real! Código: ");
            Serial.println(codigo_respuesta);
        } else {
            Serial.print("Error enviando. Código: ");
            Serial.println(codigo_respuesta);
        }
        
        http.end(); 
    } else {
        Serial.println("Error: No hay Wi-Fi");
    }
}

//Función para que haga un sonido al acabar el pomodoro
#define PIN_BUZZER 22
void sonar_alarma() {
    
    Serial.println("Sonando alarma...");
    
    tone(PIN_BUZZER, 1000); 
    delay(200);
    noTone(PIN_BUZZER); 
    delay(50);

    tone(PIN_BUZZER, 1500);
    delay(200);
    noTone(PIN_BUZZER);
    delay(50);

    tone(PIN_BUZZER, 2000);
    delay(400);
    noTone(PIN_BUZZER); // Apagar al final siempre
}


//Eventos relacionados con las asignaturas. Para cambiar el nombre de las asignaturas, basta con modificar esto además de la propia interfaz
static void al_elegir_inst_electr(lv_event_t * e) {
    asignatura_actual = "Instrumentación electrónica"; 
    Serial.println("Asignatura: Instrumentación electrónica");
}

static void al_elegir_robotica(lv_event_t * e) {
    asignatura_actual = "Robótica";
    Serial.println("Asignatura: Robótica");
}

static void al_elegir_proyectos(lv_event_t * e) {
    asignatura_actual = "Proyectos";
    Serial.println("Asignatura: Proyectos");
}

static void al_elegir_elec_poten(lv_event_t * e) {
    asignatura_actual = "Electrónica de potencia";
    Serial.println("Asignatura: Electrónica de potencia");
}

static void al_elegir_empresa(lv_event_t * e) {
    asignatura_actual = "Empresa";
    Serial.println("Asignatura: Empresa");
}

static void al_elegir_redes(lv_event_t * e) {
    asignatura_actual = "Redes";
    Serial.println("Asignatura: Redes");
}


// Esta función se activará cada vez que se mueve el arco un milímetro
void al_mover_arco(lv_event_t * e) {
    int valor = lv_arc_get_value(ui_uiArcTime);
    char buffer[10]; //Tamaño de sobra
    sprintf(buffer, "%02d:00", valor);
    lv_label_set_text(ui_uiLabelTime, buffer);
}


//Evento que se da cuando pulsamos el start, configura la accesibilidad de los botones
static void al_pulsar_start(lv_event_t * e) {

    if (timer_activo == true) return;
    int minutos = lv_arc_get_value(ui_uiArcTime);
    tiempo_inicial = minutos;
    if (minutos == 0 && segundos_restantes == 0) return; //Que no haga nada porque esta en 0 el arco

    if (segundos_restantes == 0){ //Significa que empezamos de 0 y por tanto quiero saber cuales son esos segundos
    segundos_restantes = minutos * 60;
    }

    timer_activo = true;
    lv_obj_add_state(ui_Button2, LV_STATE_DISABLED);
    }

static void al_pulsar_pause(lv_event_t * e){
    timer_activo = false;
    int minutos = lv_arc_get_value(ui_uiArcTime);
    if (minutos == 0 && segundos_restantes == 0) return; //Que no haga nada porque esta en 0 el arco
}

static void al_pulsar_stop(lv_event_t * e) {
    timer_activo = false;
    segundos_restantes = 0;
    lv_arc_set_value(ui_uiArcTime, 0);
    lv_label_set_text(ui_uiLabelTime, "00:00"); //Reseteamos el arco y la etiqueta de numero
    lv_obj_clear_state(ui_Button2, LV_STATE_DISABLED);
}


// Creamos la instancia del SPI para el táctil
SPIClass touchscreenSPI = SPIClass(VSPI); //comunicacion esp32 y tactil
XPT2046_Touchscreen touchscreen(XPT2046_CS, XPT2046_IRQ);

// Configuración de pantalla
static const uint16_t screenWidth  = 320;
static const uint16_t screenHeight = 240;

TFT_eSPI tft = TFT_eSPI();

// Buffer para LVGL
static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[screenWidth * 10];

// ---------------------------------------------------------
// FUNCIÓN DE LECTURA, PUEDE CAMBIAR SEGÚN EL MODELO
// ---------------------------------------------------------
void my_touchpad_read(lv_indev_drv_t * indev_driver, lv_indev_data_t * data) {
    // Preguntamos a la librería XPT2046 si hay toque
    if(touchscreen.touched()) { 
        TS_Point p = touchscreen.getPoint();

        //Calibración
        data->point.x = map(p.x, 200, 3700, 1, screenWidth);
        data->point.y = map(p.y, 240, 3800, 1, screenHeight);

        data->state = LV_INDEV_STATE_PR; // Pulsado
    } else {
        data->state = LV_INDEV_STATE_REL; // Soltado
    }
}

// ---------------------------------------------------------
// FUNCIÓN DE DIBUJO 
// ---------------------------------------------------------
void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h); //decimos a la pantalla donde vamos a pintar
    tft.pushColors((uint16_t *)&color_p->full, w * h, true); //enviamos los colores pixel a pixel
    tft.endWrite();

    lv_disp_flush_ready(disp); //avisamos a lvgl
}

void setup() {
    Serial.begin(115200);
  
    // WiFi
    WiFi.begin(ssid, password);
    Serial.print("Conectando a Wi-Fi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("");
    Serial.println("¡Wi-Fi Conectado!");


    pinMode(PIN_BUZZER,OUTPUT);
    digitalWrite(PIN_BUZZER,LOW);
    // Iniciar táctil
    touchscreenSPI.begin(XPT2046_CLK, XPT2046_MISO, XPT2046_MOSI, XPT2046_CS);
    touchscreen.begin(touchscreenSPI);
    touchscreen.setRotation(1); 

    // Iniciar pantalla 
    tft.init();
    tft.setRotation(1);
    tft.invertDisplay(1); // Colores correctos para CYD, OJO: Poner a 0 si el modelo hace bien la corrección de colores

    // Iniciar LVGL 
    lv_init();
    lv_disp_draw_buf_init(&draw_buf, buf, NULL, screenWidth * 10);

    // Registro de Pantalla
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = screenWidth;
    disp_drv.ver_res = screenHeight;
    disp_drv.flush_cb = my_disp_flush; 
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);

    // Registro del Táctil 
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = my_touchpad_read;
    lv_indev_drv_register(&indev_drv);

    // Cargamos el diseño
    ui_init();

    Serial.println("Sistema Pomodoro con Táctil XPT2046 Listo!");

    //Wnlazamos los eventos que hemos hecho para los botones con los propios botones
    lv_obj_add_event_cb(ui_uiBtnStart, al_pulsar_start, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(ui_uiBtnPause, al_pulsar_pause, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(ui_uiBtnStop,  al_pulsar_stop,  LV_EVENT_CLICKED, NULL);

    lv_obj_add_event_cb(ui_BtnInstElec, al_elegir_inst_electr,    LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(ui_BtnRobotica, al_elegir_robotica,    LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(ui_BtnProyectos, al_elegir_proyectos,    LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(ui_BtnPotencia, al_elegir_elec_poten,    LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(ui_BtnEmpresa, al_elegir_empresa,    LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(ui_BtnRedes, al_elegir_redes, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(ui_uiArcTime, al_mover_arco, LV_EVENT_VALUE_CHANGED, NULL);
}


//El loop se encargará de que baje el temporizador
void loop() {
    lv_timer_handler(); 
    delay(5);

    if (timer_activo)
    {
        if (millis()-tiempo_anterior >= 1000)
        {
            tiempo_anterior = millis();
            if (segundos_restantes > 0)
            {
                segundos_restantes--;
                int min = segundos_restantes / 60;
                int sec = segundos_restantes % 60;
                char buffer[10];
                sprintf(buffer, "%02d:%02d" , min, sec);
                lv_label_set_text(ui_uiLabelTime, buffer);
                lv_arc_set_value(ui_uiArcTime, min);
            }
            else{
                timer_activo = false;
                lv_obj_clear_state(ui_Button2, LV_STATE_DISABLED);
                lv_label_set_text(ui_uiLabelTime, "FIN");
                sonar_alarma();
                enviar_a_google(asignatura_actual, tiempo_inicial);
            }
        }

    }

}