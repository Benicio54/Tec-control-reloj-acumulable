int segundos = 0;                  // Guarda los segundos acumulados
unsigned long inicio;              // Guarda el tiempo de inicio
unsigned long ultimoSegundo;       // Guarda el último segundo contado

void setup() {
    pinMode(2, INPUT_PULLUP);      // Configura D2 como entrada con pull-up
    Serial.begin(9600);            // Inicia comunicación serie

    inicio = millis();             // Guarda el tiempo inicial
    ultimoSegundo = inicio;        // Inicializa referencia del último segundo
}

void loop() {
    unsigned long ahora = millis();   // Tiempo actual en milisegundos

    unsigned long tiempoTotal = ahora - inicio;
    // Milisegundos totales desde que arrancó

    unsigned long tiempoDesdeUltimoSegundo = ahora - ultimoSegundo;
    // Tiempo desde el último segundo contado

    // Cada vez que pasa 1 segundo
    if (tiempoDesdeUltimoSegundo >= 1000) {
        segundos++;   // Acumula segundos

        Serial.print("Pasaron ");
        Serial.print(segundos);
        Serial.println(" segundo(s)");

        ultimoSegundo = ahora;   // Reinicia referencia
    }

    // Leer estado del pin D2
    int pulsador = digitalRead(2);

    if (pulsador == LOW) {
        Serial.println("Boton presionado en D2");
        delay(200);   // anti-rebote simple
    }
}