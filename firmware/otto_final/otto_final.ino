#include <Servo.h>

// PINES
const byte PIN_SERVO[4] = {4, 5, 6, 7};  // pie izq, pie der, pierna izq, pierna der
const byte TRIG   = 8;
const byte ECHO   = 9;
const byte BUZZER = 10;

// ---------------- CALIBRACION ---------------------
// true  = los 4 servos quedan quietos en 90 grados (para armar y ajustar)
// false = funcionamiento normal
const bool MODO_CALIBRACION = false;

// Correccion fina de cada servo, en grados (ej: -5, 3)
int trim[4] = {0, 0, 0, 0};

// Si Otto camina hacia atras cuando debe avanzar, cambia a -1
const int SENTIDO = 1;

// ---------------- MOVIMIENTO ----------------------
const int AMP_PIE    = 20;    // inclinacion de los pies
const int AMP_PIERNA = 30;    // largo del paso
const int PERIODO    = 1100;  // ms por ciclo (menor = mas rapido)

// ---------------- SENSOR --------------------------
const int DIST_ALERTA   = 15;  // cm: detectar obstaculo
const int DIST_LIBRE    = 25;  // cm: camino despejado
const int CONFIRMACION  = 2;   // lecturas seguidas para confirmar

Servo servo[4];
float actual[4] = {90, 90, 90, 90};
int lecturasCerca = 0;

// ==================================================
// SERVOS
// ==================================================

void escribir(int i, float angulo) {
  actual[i] = angulo;
  servo[i].write(constrain((int)angulo + trim[i], 0, 180));
}

// Mueve los 4 servos juntos, acelerando y frenando suavemente
void moverSuave(const float destino[4], int duracion) {
  float inicio[4];
  for (int i = 0; i < 4; i++) inicio[i] = actual[i];

  int pasos = max(1, duracion / 20);
  for (int p = 1; p <= pasos; p++) {
    float k = (1 - cos(PI * p / pasos)) / 2;
    for (int i = 0; i < 4; i++) {
      escribir(i, inicio[i] + (destino[i] - inicio[i]) * k);
    }
    delay(20);
  }
}

void reposo() {
  const float centro[4] = {90, 90, 90, 90};
  moverSuave(centro, 300);
}

// ==================================================
// SENSOR ULTRASONICO
// ==================================================

int leerUnaVez() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(3);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  // Limite de 6000 us (~1 m) para no frenar la caminata
  unsigned long t = pulseIn(ECHO, HIGH, 6000);
  if (t == 0) return 999;
  return t * 0.0343 / 2;
}

// Mediana de 3 lecturas: descarta valores falsos
int medirDistancia() {
  int a = leerUnaVez(); delay(15);
  int b = leerUnaVez(); delay(15);
  int c = leerUnaVez();
  return max(min(a, b), min(max(a, b), c));
}

// Exige varias detecciones seguidas antes de reaccionar
bool hayObstaculo() {
  int d = leerUnaVez();
  if (d <= DIST_ALERTA) lecturasCerca++;
  else lecturasCerca = 0;
  return lecturasCerca >= CONFIRMACION;
}

// ==================================================
// CAMINATA (movimiento tipo onda)
// ==================================================

// Un ciclo completo. Si vigilar = true y aparece un
// obstaculo, se interrumpe y devuelve false.
bool ciclo(int ampIzq, int ampDer, int direccion, bool vigilar) {
  const int amp[4]    = {AMP_PIE, AMP_PIE, ampIzq, ampDer};
  const int offset[4] = {4, -4, 0, 0};
  float fasePie = -PI / 2 * direccion * SENTIDO;
  const float fase[4] = {fasePie, fasePie, 0, 0};

  // Entrar suavemente a la postura inicial
  float inicio[4];
  for (int i = 0; i < 4; i++) {
    inicio[i] = 90 + offset[i] + amp[i] * sin(fase[i]);
  }
  if (fabs(actual[0] - inicio[0]) > 5 || fabs(actual[2] - inicio[2]) > 5) {
    moverSuave(inicio, 250);
  }

  unsigned long t0 = millis();
  unsigned long ultimaLectura = t0;

  while (millis() - t0 < PERIODO) {
    float ang = 2 * PI * (millis() - t0) / PERIODO;
    for (int i = 0; i < 4; i++) {
      escribir(i, 90 + offset[i] + amp[i] * sin(ang + fase[i]));
    }

    if (vigilar && millis() - ultimaLectura >= 80) {
      ultimaLectura = millis();
      if (hayObstaculo()) return false;
    }
    delay(10);
  }
  return true;
}

bool avanzar() {
  return ciclo(AMP_PIERNA, AMP_PIERNA, 1, true);
}

void retroceder(int veces) {
  for (int i = 0; i < veces; i++) ciclo(AMP_PIERNA, AMP_PIERNA, -1, false);
}

void girar(bool izquierda, int veces) {
  int ampIzq = izquierda ? AMP_PIERNA : 10;
  int ampDer = izquierda ? 10 : AMP_PIERNA;
  for (int i = 0; i < veces; i++) ciclo(ampIzq, ampDer, 1, false);
}

// ==================================================
// SONIDOS
// ==================================================

void nota(int frecuencia, int duracion) {
  tone(BUZZER, frecuencia, duracion);
  delay(duracion + 30);
}

// Barrido de tono, da sonido "robotico"
void barrido(int desde, int hasta, int pausa) {
  int paso = (desde < hasta) ? 40 : -40;
  for (int f = desde; abs(hasta - f) >= 40; f += paso) {
    tone(BUZZER, f);
    delay(pausa);
  }
  noTone(BUZZER);
}

void sonidoInicio()  { nota(523, 100); nota(659, 100); nota(784, 100); nota(1047, 200); }
void sonidoAlerta()  { for (int i = 0; i < 2; i++) { barrido(800, 2000, 4); barrido(2000, 800, 4); } }
void sonidoPensar()  { nota(1200, 60); nota(900, 60); nota(1500, 60); }
void sonidoLibre()   { barrido(600, 1800, 6); nota(2000, 100); }

// Pequeno "salto" de sorpresa levantando ambos pies
void sorpresa() {
  const float susto[4] = {60, 120, 90, 90};
  moverSuave(susto, 150);
  sonidoAlerta();
  reposo();
}

// ==================================================
// EVITAR OBSTACULOS
// ==================================================

void evitarObstaculo() {
  Serial.println(F("OBSTACULO DETECTADO"));
  reposo();
  sorpresa();
  retroceder(2);

  bool izquierda = random(2);  // elige un lado al azar

  for (int intento = 1; intento <= 4; intento++) {
    sonidoPensar();
    girar(izquierda, 3);
    reposo();
    delay(150);

    int d = medirDistancia();
    Serial.print(F("Revisando: "));
    Serial.println(d);

    if (d > DIST_LIBRE) {
      sonidoLibre();
      break;
    }
  }
  lecturasCerca = 0;
}

// ==================================================
// INICIO Y CICLO PRINCIPAL
// ==================================================

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  randomSeed(analogRead(A0));

  for (int i = 0; i < 4; i++) {
    escribir(i, 90);
    servo[i].attach(PIN_SERVO[i]);
    escribir(i, 90);
  }

  sonidoInicio();
  Serial.println(F("OTTO DIY MXR LISTO"));
  delay(1500);
}

void loop() {
  if (MODO_CALIBRACION) return;

  if (!avanzar()) evitarObstaculo();
}
