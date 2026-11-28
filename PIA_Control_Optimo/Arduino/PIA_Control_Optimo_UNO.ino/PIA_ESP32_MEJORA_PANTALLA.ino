
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <math.h>

// ======================================================
// PIA CONTROL OPTIMO
// BASE: PROGRAMA DEL REPORTE DE GABRIEL
// ADAPTACION: TFT ILI9341 Y ESP32 CORE 3.x
// ======================================================

// TFT
Adafruit_ILI9341 tft(15, 2, 23, 18, 4, 19);

// PINES ORIGINALES
#define X2_1 33
#define X2_2 32
#define X1_3 35
#define X2_3 34
#define X1_4 39
#define X2_4 36

#define REF_PIN 25

#define PWM1 13
#define PWM2 14
#define PWM3 27
#define PWM4 26

#define BTN_ON  16
#define BTN_OFF 17

// COMPONENTES ORIGINALES
const float R1 = 1000000.0f;
const float R2 = 1000000.0f;
const float R3 = 1000000.0f;
const float C1 = 0.000001f;
const float C2 = 0.000001f;

// TIEMPO ORIGINAL
const unsigned long TS = 50;
const float Tseg = 0.05f;

// PWM
const int PWM_FREQ = 5000;
const int PWM_RES = 8;
const int PWM_PINS[4] = {PWM1, PWM2, PWM3, PWM4};

// VARIABLES GENERALES
float R = 0;
bool Habilitado = false;

// MODELO
float Am11, Am12, Am21, Am22, Bm1, Bm2;

// SISTEMA 1: POLOS
float Xe1_1 = 0, Xe2_1 = 0;
float K1_1, K2_1, Kp_1;
float H1_1, H2_1;
float U1 = 0, Y1 = 0;

// SISTEMA 2: INTEGRAL
float Xe1_2 = 0, Xe2_2 = 0, X0_2 = 0;
float K0_2, K1_2, K2_2;
float H1_2, H2_2;
float U2 = 0, Y2 = 0;

// SISTEMA 3: LQR
float K1_3 = 0.41421356f;
float K2_3 = 0.41421356f;
float Kp_3;
float X13 = 0, X23 = 0;
float U3 = 0, Y3 = 0;

// SISTEMA 4: LQI
float K0_4 = 3.16227766f;
float K1_4 = 0.41495869f;
float K2_4 = 0.41601274f;
float X0_4 = 0;
float X14 = 0, X24 = 0;
float U4 = 0, Y4 = 0;

// ======================================================
// TFT - GRAFICAS
// ======================================================

const int GX = 32;
const int GY = 48;
const int GW = 280;
const int GH = 124;

// Vista ampliada; no cambia el control
const float GRAPH_MAX = 0.65f;

const uint16_t COLORES[4] = {
  ILI9341_CYAN,
  ILI9341_YELLOW,
  ILI9341_GREEN,
  ILI9341_MAGENTA
};

float historial[278][5];
int muestras = 0;

unsigned long ultimoControl = 0;
unsigned long ultimaGrafica = 0;
unsigned int divisorCSV = 0;

bool botonOnAnterior = HIGH;
bool botonOffAnterior = HIGH;

// ======================================================
// ADC Y PWM
// ======================================================

float leerADC(int pin) {
  uint32_t suma = 0;

  for (int i = 0; i < 8; i++) {
    suma += analogReadMilliVolts(pin);
  }

  return suma / 8000.0f;
}

void aplicarPWM(int indice, float voltaje) {
  voltaje = constrain(voltaje, 0.0f, 3.3f);

  int duty = (int)roundf(voltaje * 255.0f / 3.3f);
  duty = constrain(duty, 0, 255);

  ledcWrite(PWM_PINS[indice], duty);
}

void apagarPWM() {
  for (int i = 0; i < 4; i++) {
    ledcWrite(PWM_PINS[i], 0);
  }

  U1 = U2 = U3 = U4 = 0;
}

void reiniciarEstados() {
  Xe1_1 = Xe2_1 = 0;
  Xe1_2 = Xe2_2 = X0_2 = 0;
  X0_4 = 0;
}

// ======================================================
// CALCULO ORIGINAL DE GANANCIAS
// ======================================================

void calcularGanancias() {

  float p11 = R1 * C1;
  float p12 = R1 * C2;
  float p21 = R2 * C1;
  float p22 = R2 * C2;
  float p32 = R3 * C2;

  Am11 = -1/p11 - 1/p21;
  Am12 = 1/p21;
  Am21 = 1/p22;
  Am22 = -1/p22 - 1/p32;

  Bm1 = 1/p11;
  Bm2 = 0;

  // SISTEMA 1
  float a1r = -1.25f;
  float a1i = -1.7320508f;
  float a2r = -1.25f;
  float a2i =  1.7320508f;

  float b1r = -10.0f;
  float b2r = -10.0f;

  float sum_a = -(a1r + a2r);
  float prod_a = a1r*a2r - a1i*a2i;

  float sum_b = -(b1r + b2r);
  float prod_b = b1r*b2r;

  K1_1 = p11 * (
    sum_a - 1/p11 - 1/p21 - 1/p22 - 1/p32
  );

  K2_1 = p12*p22 * (
    prod_a
    - 1/(p11*p22)
    - 1/(p11*p32)
    - 1/(p21*p22)
    - 1/(p21*p32)
    - K1_1/(p11*p22)
    - K1_1/(p11*p32)
    + 1/(p21*p22)
  );

  Kp_1 = K1_1 + K2_1 + 1
    + (K1_1*R2 + R1 + R2)/R3;

  H2_1 = sum_b
    - 1/p11 - 1/p21 - 1/p22 - 1/p32;

  H1_1 = p22 * (
    prod_b
    - 1/(p11*p22)
    - 1/(p11*p32)
    - 1/(p21*p22)
    - 1/(p21*p32)
    - H2_1/p11
    - H2_1/p21
    + 1/(p21*p22)
  );

  // SISTEMA 2
  float a3r = -1.0f;

  float sum_ai = -(a1r + a2r + a3r);
  float prod_ai = -prod_a * a3r;

  K0_2 = p11*p22*prod_ai;

  K1_2 = p11 * (
    sum_ai - 1/p11 - 1/p21 - 1/p22 - 1/p32
  );

  K2_2 = p11 * (
    p22 * (
      a1r*a3r + a2r*a3r + a1r*a2r
    )
    - 1/(p21*p32)
    - (1 + K1_2)/(p11*p32)
  ) - 1 - K1_2;

  H1_2 = H1_1;
  H2_2 = H2_1;

  // SISTEMA 3
  Kp_3 = K1_3 + K2_3 + 1
    + (K1_3*R2 + R1 + R2)/R3;
}

// ======================================================
// CONTROLADOR 1: POLOS
// ======================================================

void control_1() {

  Y1 = leerADC(X2_1);

  float e1 = Y1 - Xe2_1;

  float f1 =
    Am11*Xe1_1 + Am12*Xe2_1
    + Bm1*U1 + H1_1*e1;

  float f2 =
    Am21*Xe1_1 + Am22*Xe2_1
    + H2_1*e1;

  Xe1_1 += Tseg*f1;
  Xe2_1 += Tseg*f2;

  U1 = Kp_1*R - K1_1*Xe1_1 - K2_1*Xe2_1;

  U1 = constrain(U1, 0.0f, 3.3f);
}

// ======================================================
// CONTROLADOR 2: INTEGRAL
// ======================================================

void control_2() {

  Y2 = leerADC(X2_2);

  float e2 = Y2 - Xe2_2;

  float f1 =
    Am11*Xe1_2 + Am12*Xe2_2
    + Bm1*U2 + H1_2*e2;

  float f2 =
    Am21*Xe1_2 + Am22*Xe2_2
    + H2_2*e2;

  Xe1_2 += Tseg*f1;
  Xe2_2 += Tseg*f2;

  X0_2 += Tseg*(R - Y2);

  U2 = K0_2*X0_2
    - K1_2*Xe1_2
    - K2_2*Xe2_2;

  U2 = constrain(U2, 0.0f, 3.3f);
}

// ======================================================
// CONTROLADOR 3: LQR
// ======================================================

void control_3() {

  X13 = leerADC(X1_3);
  X23 = leerADC(X2_3);

  Y3 = X23;

  U3 = Kp_3*R
    - K1_3*X13
    - K2_3*X23;

  U3 = constrain(U3, 0.0f, 3.3f);
}

// ======================================================
// CONTROLADOR 4: LQI
// ======================================================

void control_4() {

  X14 = leerADC(X1_4);
  X24 = leerADC(X2_4);

  Y4 = X24;

  X0_4 += Tseg*(R - Y4);

  U4 = K0_4*X0_4
    - K1_4*X14
    - K2_4*X24;

  U4 = constrain(U4, 0.0f, 3.3f);
}

// ======================================================
// PANTALLA TFT
// ======================================================

int posicionY(float voltaje) {

  voltaje = constrain(
    voltaje, 0.0f, GRAPH_MAX
  );

  return GY + GH - 2
    - roundf(voltaje / GRAPH_MAX * (GH - 3));
}

void dibujarMarco() {

  tft.fillScreen(ILI9341_BLACK);

  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(25, 5);
  tft.print("PIA CONTROL OPTIMO");

  tft.setTextSize(1);
  tft.setCursor(75, 29);
  tft.print("4 PLANTAS RC - ESP32");

  tft.setCursor(2, 49);
  tft.print("0.65");

  tft.setCursor(14, 167);
  tft.print("0");

  tft.drawRect(
    GX, GY, GW, GH, ILI9341_WHITE
  );

  tft.setTextColor(ILI9341_CYAN);
  tft.setCursor(5, 183);
  tft.print("POLOS");

  tft.setTextColor(ILI9341_YELLOW);
  tft.setCursor(83, 183);
  tft.print("INTEGRAL");

  tft.setTextColor(ILI9341_GREEN);
  tft.setCursor(183, 183);
  tft.print("LQR");

  tft.setTextColor(ILI9341_MAGENTA);
  tft.setCursor(255, 183);
  tft.print("LQI");
}

void dibujarGrafica() {

  tft.fillRect(
    GX + 1, GY + 1,
    GW - 2, GH - 2,
    ILI9341_BLACK
  );

  // Cuadricula
  for (int i = 1; i < 4; i++) {

    int yy = GY + i*GH/4;

    tft.drawFastHLine(
      GX + 1, yy, GW - 2,
      ILI9341_DARKGREY
    );
  }

  // Curva de referencia y cuatro salidas
  for (int j = 0; j < 5; j++) {

    uint16_t color =
      (j == 4) ? ILI9341_RED : COLORES[j];

    for (int i = 1; i < muestras; i++) {

      int xAnterior = GX + i;
      int xActual = GX + i + 1;

      int yAnterior = posicionY(historial[i-1][j]);
      int yActual = posicionY(historial[i][j]);

      tft.drawLine(
        xAnterior, yAnterior,
        xActual, yActual,
        color
      );
    }
  }
}

void actualizarPanel() {

  tft.fillRect(
    0, 195, 320, 45,
    ILI9341_BLACK
  );

  tft.setTextSize(1);

  tft.setTextColor(ILI9341_RED);
  tft.setCursor(5, 199);
  tft.print("REF:");
  tft.print(R, 2);
  tft.print("V");

  tft.setCursor(160, 199);

  if (Habilitado) {
    tft.setTextColor(ILI9341_GREEN);
    tft.print("ESTADO: ON");
  } else {
    tft.setTextColor(ILI9341_YELLOW);
    tft.print("ESTADO: STOP");
  }

  float salidas[4] = {Y1, Y2, Y3, Y4};

  for (int i = 0; i < 4; i++) {

    tft.setTextColor(COLORES[i]);
    tft.setCursor(5 + i*80, 219);

    tft.print(salidas[i], 2);
    tft.print("V");
  }
}

void guardarMuestra() {

  if (muestras >= 278) {
    muestras = 0;
  }

  historial[muestras][0] = Y1;
  historial[muestras][1] = Y2;
  historial[muestras][2] = Y3;
  historial[muestras][3] = Y4;
  historial[muestras][4] = R;

  muestras++;
}

// ======================================================
// BOTONES
// ======================================================

void revisarBotones() {

  bool onActual = digitalRead(BTN_ON);
  bool offActual = digitalRead(BTN_OFF);

  // STOP prioritario
  if (offActual == LOW) {

    if (botonOffAnterior == HIGH) {
      Habilitado = false;
      R = 0;

      apagarPWM();
      reiniciarEstados();

      muestras = 0;

      Serial.println("SISTEMA DETENIDO");
    }

  } else if (
    onActual == LOW &&
    botonOnAnterior == HIGH
  ) {

    Habilitado = true;

    reiniciarEstados();
    muestras = 0;

    Serial.println("SISTEMA INICIADO");
  }

  botonOnAnterior = onActual;
  botonOffAnterior = offActual;
}

// ======================================================
// SETUP
// ======================================================

void setup() {

  Serial.begin(115200);

  pinMode(BTN_ON, INPUT_PULLUP);
  pinMode(BTN_OFF, INPUT_PULLUP);

  analogReadResolution(12);

  const int adcPins[7] = {
    X2_1, X2_2, X1_3,
    X2_3, X1_4, X2_4,
    REF_PIN
  };

  for (int i = 0; i < 7; i++) {
    analogSetPinAttenuation(
      adcPins[i], ADC_11db
    );
  }

  for (int i = 0; i < 4; i++) {

    if (!ledcAttach(
      PWM_PINS[i], PWM_FREQ, PWM_RES
    )) {

      Serial.println("ERROR AL CONFIGURAR PWM");

      while (true) {
        delay(1000);
      }
    }

    ledcWrite(PWM_PINS[i], 0);
  }

  calcularGanancias();

  tft.begin();
  tft.setRotation(1);

  dibujarMarco();
  actualizarPanel();

  Serial.println("PIA CONTROL OPTIMO");
  Serial.println("BASE: REPORTE GABRIEL");
  Serial.println("VISUALIZACION: TFT ILI9341");

  Serial.print("K1 POLOS: ");
  Serial.println(K1_1, 6);

  Serial.print("K2 POLOS: ");
  Serial.println(K2_1, 6);

  Serial.print("Kp POLOS: ");
  Serial.println(Kp_1, 6);

  Serial.print("H1: ");
  Serial.println(H1_1, 6);

  Serial.print("H2: ");
  Serial.println(H2_1, 6);

  ultimoControl = millis();
  ultimaGrafica = millis();
}

// ======================================================
// REGISTRO CSV POR USB (solo durante START)
// X1 de plantas 1 y 2: estimacion del observador
// X1 de plantas 3 y 4: medicion ADC
// ======================================================

void enviarFilaCSV(unsigned long tiempoMs) {

  Serial.print("DATA,");
  Serial.print(tiempoMs / 1000.0f, 3); Serial.print(',');
  Serial.print(R, 5); Serial.print(',');

  Serial.print(Xe1_1, 5); Serial.print(',');
  Serial.print(Y1, 5); Serial.print(',');
  Serial.print(U1, 5); Serial.print(',');

  Serial.print(Xe1_2, 5); Serial.print(',');
  Serial.print(Y2, 5); Serial.print(',');
  Serial.print(U2, 5); Serial.print(',');

  Serial.print(X13, 5); Serial.print(',');
  Serial.print(Y3, 5); Serial.print(',');
  Serial.print(U3, 5); Serial.print(',');

  Serial.print(X14, 5); Serial.print(',');
  Serial.print(Y4, 5); Serial.print(',');
  Serial.println(U4, 5);
}

// ======================================================
// LOOP
// ======================================================

void loop() {

  revisarBotones();

  unsigned long ahora = millis();

  if (ahora - ultimoControl >= TS) {

    ultimoControl += TS;

    // Referencia original del potenciometro
    R = Habilitado ? leerADC(REF_PIN) : 0;

    if (Habilitado) {

      control_1();
      control_2();
      control_3();
      control_4();

      aplicarPWM(0, U1);
      aplicarPWM(1, U2);
      aplicarPWM(2, U3);
      aplicarPWM(3, U4);

    } else {

      apagarPWM();

      // Mostrar voltajes reales aun en STOP
      Y1 = leerADC(X2_1);
      Y2 = leerADC(X2_2);
      Y3 = leerADC(X2_3);
      Y4 = leerADC(X2_4);
    }

    // Envio cada dos ciclos de control (100 ms).
    // No modifica la TFT ni las leyes de control.
    if (Habilitado) {

      if (++divisorCSV >= 2) {
        divisorCSV = 0;
        enviarFilaCSV(millis());
      }

    } else {

      divisorCSV = 0;
    }
  }

  // Actualizacion visual cada 150 ms
  if (ahora - ultimaGrafica >= 150) {

    ultimaGrafica = ahora;

    guardarMuestra();
    dibujarGrafica();
    actualizarPanel();
  }
}
