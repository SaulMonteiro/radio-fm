//
// Exemplo para criar um radio FM com Oled (precisa de ser editado).
// By Saul Monteiro
//

// colocar aqui as definicoes do Radio

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Definições do display
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Definições dos pinos
#define BUTTON_UP_PIN 2    // Pino do botão "Acima"
#define BUTTON_DOWN_PIN 3  // Pino do botão "Abaixo"
#define BATTERY_PIN A0     // Pino analêgico para leitura da bateria

// Variêveis de estado
float currentFrequency = 100.50; // Frequência inicial em MHz
const float frequencyStep = 0.01; // Passo de sintonia em MHz
const float minFrequency = 50.00;
const float maxFrequency = 137.99;

// Variêveis de debounce
long lastButtonUpTime = 0;
long lastButtonDownTime = 0;
const long debounceDelay = 200; // 200 milissegundos

void setup() {
  Serial.begin(9600);

  // Configuração dos pinos dos botões
  pinMode(BUTTON_UP_PIN, INPUT_PULLUP);
  pinMode(BUTTON_DOWN_PIN, INPUT_PULLUP);

  // Inicialização do display OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("Falha ao alocar SSD1306"));
    for (;;);
  }
  display.clearDisplay();
}

void loop() {
  // Lida com os botões
  handleButtons();

  // Lê os valores
  float snrValue = readSnrValue();
  float batteryVoltage = readBatteryVoltage();
  
  // Limpa o display para a prêxima exibiçõo
  display.clearDisplay();

  // Desenha todos os elementos
  drawFrequency(currentFrequency);
  drawSnrBar(snrValue);
  drawBatteryBar(batteryVoltage);

  // Envia o buffer para o display
  display.display();

  delay(50); // Pequena pausa para evitar flickering
}

void handleButtons() {
  // Botêo "Acima"
  if (digitalRead(BUTTON_UP_PIN) == LOW && millis() - lastButtonUpTime > debounceDelay) {
    currentFrequency += frequencyStep;
    if (currentFrequency > maxFrequency) {
      currentFrequency = maxFrequency;
    }
    lastButtonUpTime = millis();
    // Você pode adicionar uma chamada de função aqui para sintonizar o rádio real.
  }

  // Botêo "Abaixo"
  if (digitalRead(BUTTON_DOWN_PIN) == LOW && millis() - lastButtonDownTime > debounceDelay) {
    currentFrequency -= frequencyStep;
    if (currentFrequency < minFrequency) {
      currentFrequency = minFrequency;
    }
    lastButtonDownTime = millis();
    // Você pode adicionar uma chamada de funçõo aqui para sintonizar o rêdio real.
  }
}

float readSnrValue() {
  // --- Substitua esta funçõo pela leitura real do seu mêdulo de rêdio ---
  // Exemplo: simula um valor de SNR aleatêrio
  return random(-10, 20);
}

float readBatteryVoltage() {
  // Lê a tensêo do pino analêgico
  int analogValue = analogRead(BATTERY_PIN);

  // Mapeia o valor de 0-1023 para 0-5V (se a bateria estiver conectada a um divisor de tensêo adequado)
  // Assumindo que 4.2V mapeia para o valor analêgico de 1023
  float voltage = analogValue * (4.2 / 1023.0); 

  // Ajuste esta fêrmula se você usar um divisor de tensêo com outra proporçõo
  // Por exemplo: se o divisor de 10k/10k, a fêrmula seria:
  // float voltage = analogValue * (5.0 / 1023.0) * 2;
  
  return voltage;
}

void drawFrequency(float freq) {
  display.setTextSize(3);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(freq, 2); display.setTextSize(1);
  display.print("MHz");
}

void drawSnrBar(float snr) {
  // Mapeia o valor do SNR (-20 a +20) para a largura da barra
  int barWidth = map(snr, -20, 20, 0, 127);
  if (barWidth < 0) barWidth = 0;
  if (barWidth > 127) barWidth = 127;

  // Desenha a barra de SNR
  display.drawRect(0, 30, 128, 10, SSD1306_WHITE); // Contorno
  display.fillRect(0, 30, barWidth, 10, SSD1306_WHITE); // Preenchimento
}


void drawBatteryBar(float voltage) {
  // Mapeia a tensêo da bateria (3.6V a 4.2V) para a largura da barra
  int barWidth = map((int)(voltage * 100), 360, 420, 0, 45); // Mapeia para uma barra de 45 pixels de largura
  if (barWidth < 0) barWidth = 0;
  if (barWidth > 45) barWidth = 45;

  // Posiçõo da barra de bateria
  int x = 75;
  int y = 50;
  int width = 45;
  int height = 10;

  // Desenha a bateria


  display.setCursor(0, 50);
  display.setTextSize(1);
  display.print(" Bateria");
  
  display.drawRect(x, y, width, height, SSD1306_WHITE); // Contorno da bateria
  display.fillRect(x + width, y + 2, 2, height - 4, SSD1306_WHITE); // "Pêlo" da bateria
  display.fillRect(x, y, barWidth, height, SSD1306_WHITE); // Preenchimento
}
