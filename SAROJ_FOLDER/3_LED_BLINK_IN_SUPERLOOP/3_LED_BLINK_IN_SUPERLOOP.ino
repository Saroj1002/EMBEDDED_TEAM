
//to blink the red led 1 sec, blue led 2 sec and green led 3sec
unsigned long t1 = 0;
#define LED1 11
#define LED2 12
#define LED3 13

void setup() {
 
pinMode(11,HIGH);
pinMode(12,HIGH);
pinMode(13,HIGH);

}

void loop() {

if (millis() - t1 >= 1000) {
    digitalWrite(LED1, !digitalRead(LED1));
}

if (millis() - t1 >= 1000) {
    digitalWrite(LED2, !digitalRead(LED2));
}

if (millis() - t1 >= 1000) {
    digitalWrite(LED3, !digitalRead(LED3));
}
delay(1000);
}
