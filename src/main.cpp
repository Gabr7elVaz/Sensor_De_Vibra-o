#include <Arduino.h>
#include <math.h>

#define PIN_X 0
#define PIN_Y 1
#define PIN_Z 3 

// Variáveis para armazenar o repouso do sensor
long baseX = 0;
long baseY = 0;
long baseZ = 0;

void setup() {
  Serial.begin(115200);
  
  delay(3000); 

  analogReadResolution(12);
  
  Serial.println("Calibrando o sensor... Mantenha-o imovel!");
  delay(2000); 

  // Coleta 100 amostras para calcular a média de repouso (Baseline)
  for(int i = 0; i < 100; i++) {
    baseX += analogRead(PIN_X);
    baseY += analogRead(PIN_Y);
    baseZ += analogRead(PIN_Z);
    delay(10);
  }
  
  // Divide pelo total de amostras para obter a média
  baseX /= 100;
  baseY /= 100;
  baseZ /= 100;

  Serial.println("Calibracao concluida! Iniciando leitura de vibracoes...");
}

void loop() {
  // Lê a voltagem bruta e subtrai a linha de base
  int deltaX = analogRead(PIN_X) - baseX;
  int deltaY = analogRead(PIN_Y) - baseY;
  int deltaZ = analogRead(PIN_Z) - baseZ;

  // Calcula a magnitude da vibração
  float vibracaoReal = sqrt(pow(deltaX, 2) + pow(deltaY, 2) + pow(deltaZ, 2));

 // Imprime os dados no formato exigido pela extensão Teleplot (>Variavel:Valor)
  Serial.print(">X:");
  Serial.println(deltaX);
  
  Serial.print(">Y:");
  Serial.println(deltaY);
  
  Serial.print(">Z:");
  Serial.println(deltaZ);
  
  Serial.print(">Vibracao:");
  Serial.println(vibracaoReal);

  // Define um limite de segurança
  int limiteAlerta = 150; 

  if (vibracaoReal > limiteAlerta) {
    Serial.println("⚠️ ALERTA: Impacto ou anomalia estrutural detectada!");
  }

  // Delay de 20ms (50Hz)
  delay(20); 
}