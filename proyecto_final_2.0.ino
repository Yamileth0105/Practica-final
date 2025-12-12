/*
  Control de 3 LEDs y Sensor Ultrasónico mediante comunicación serial
*/

// Pines de los LEDs
const int led1Pin = 9;
const int led2Pin = 10;
const int led3Pin = 11;

// Pines del Sensor Ultrasónico
const int trigPin = 6;
const int echoPin = 7;

long duration;
int distance;

// Variable para controlar el tiempo del envío de datos
long lastSendTime = 0;
const long sendInterval = 1000; // Enviar datos cada 1000 ms (1 segundo)

void setup() {
  Serial.begin(9600);

  // Configurar pines de LEDs
  pinMode(led1Pin, OUTPUT);
  pinMode(led2Pin, OUTPUT);
  pinMode(led3Pin, OUTPUT);
  digitalWrite(led1Pin, LOW);
  digitalWrite(led2Pin, LOW);
  digitalWrite(led3Pin, LOW);

  // Configurar pines del sensor
  pinMode(trigPin, OUTPUT); // Trigger pin will output sound
  pinMode(echoPin, INPUT);  // Echo pin will read the sound reflection
}

void loop() {
  // === Lógica de control de LEDs (recibir comandos del PC) ===
  if (Serial.available() > 0) {
    char comando = Serial.read();

    switch (comando) {
      case 'E':
        digitalWrite(led1Pin, HIGH);
        break;
      case 'I':
        digitalWrite(led2Pin, HIGH);
        break;
      case 'U':
        digitalWrite(led3Pin, HIGH);
        break;
      case 'F':
        digitalWrite(led1Pin, LOW);
        digitalWrite(led2Pin, LOW);
        digitalWrite(led3Pin, LOW);
        break;
    }
  }

  // === Lógica del Sensor Ultrasónico (enviar datos al PC) ===
  if (millis() - lastSendTime >= sendInterval) {
    // Limpiar el pin Trigger
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    // Enviar pulso alto (10 microsegundos)
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Leer el pin Echo, devuelve el tiempo de viaje de la onda en microsegundos
    duration = pulseIn(echoPin, HIGH);

    // Calcular la distancia (velocidad del sonido ~0.0343 cm/us)
    distance = duration * 0.0343 / 2;

    // Enviar la distancia al PC con un prefijo claro, por ejemplo "D"
    Serial.print("D"); // Prefijo para identificar que es un dato de distancia
    Serial.println(distance);
    
    lastSendTime = millis();
  }
}

