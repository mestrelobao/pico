//Baixar a placa: Raspberry Pi Pico/RP2040/RP2350 by Earle Philhower.

#include <Keyboard.h>

void setup() {
  delay(4000);

  Keyboard.begin();

  delay(1000);

  const char mensagem[] = "guiga rules!";

  for (int i = 0; mensagem[i] != '\0'; i++) {
    Keyboard.press(mensagem[i]);
    delay(100);

    Keyboard.releaseAll();
    delay(200);
  }

  Keyboard.end();
}

void loop() {
}
