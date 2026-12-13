#include <Mouse.h>
/*gnd==>gnd
  +5v==>5v
  vrx==>A0
  vry==>A1
  SW==>~3
  button==>10*/
const int X = A0;
const int Y = A1;
const int SW = 3.5;
const int MODE = 10;
const int scroll_radius=3;
const float sensitivity = 0.023;

void setup() {
  pinMode(MODE, INPUT_PULLUP);
  pinMode(SW, INPUT_PULLUP);
  Mouse.begin();
}

void loop() {
  int pin10 = digitalRead(MODE);
  int x = analogRead(X);
  int y = analogRead(Y);
  if (pin10==1) {
    int moveX = (x - 512) * sensitivity;
    int moveY = (y - 512) * sensitivity;
    Mouse.move(moveX, moveY, 0);
  }
  else {
    int moveY = map(y, 0, 1023, scroll_radius, -scroll_radius);
    if (y < 400) {moveY = map(y, 0, 480, scroll_radius, 0);}
    else if (y > 470 && y < 520 ) {moveY=0;}
    else {moveY = map(y, 544, 1023, 0, -scroll_radius);}
    Mouse.move(0, 0, moveY);
    delay(100);
  }
  if (digitalRead(SW) == LOW) {Mouse.press(MOUSE_LEFT);}
  else {Mouse.release(MOUSE_LEFT);}
  delay(10);
}
