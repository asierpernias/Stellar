#include <FastLED.h>
#include <ESP_I2S.h>

CRGB leds[31];
I2SClass mic;
int maximo = 1000;

void setup() {
  FastLED.addLeds<WS2812B, 5, GRB>(leds, 31);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 500);
  mic.setPins(14, 15, -1, 32);   
  mic.begin(I2S_MODE_STD, 16000, I2S_DATA_BIT_WIDTH_32BIT,I2S_SLOT_MODE_MONO, I2S_STD_SLOT_LEFT);
}

void loop() {
  int32_t m[256];
  mic.readBytes((char*)m, sizeof(m));

  int alto = m[0] >> 14, bajo = alto;
  for (int i = 1; i < 256; i++) {
    int v = m[i] >> 14;
    alto = max(alto, v);
    bajo = min(bajo, v);
  }
  int nivel = alto - bajo;

  maximo = max(max(nivel, maximo * 99 / 100), 1000);
  int encendidos = min(31, nivel * 31 / maximo);
  fadeToBlackBy(leds, 31, 60);                 
  fill_rainbow(leds, encendidos, 0, 8);       
  FastLED.show();
}