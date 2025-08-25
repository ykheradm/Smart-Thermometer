Part Aand B
//assuming max no load current is 60ma
//asuming beta is 100 is this the right assumption ?
// did the caluclation. 5-.7/6ma=860 ohmos we use almost 1 k resistor but is the beta really 100???
// not sure how to check if bot buttons are pressed at the same time it will stop turning


const int Btn_forward = 2;
const int Btn_reverse = 3;

enum state {forward, reverse, stop};

state current_state= stop;

bool lastFwd = HIGH;   // which basically means unpressed use this for memory
bool lastRev = HIGH;

void setup() {
  pinMode(Btn_forward, INPUT_PULLUP);
  pinMode(Btn_reverse, INPUT_PULLUP);

  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);

  pinMode(A0, INPUT); // Potentiometer

  Serial.begin(9600);
}


void loop() {
  bool fwdPressed = digitalRead(Btn_forward) == LOW;
  bool revPressed = digitalRead(Btn_reverse) == LOW;

// pwm calcu;ation
  int analog_value = analogRead(A0);
  float dig_value=analog_value/ 1023.0 ;
  int pwm = dig_value * 255;
 if (pwm>255) pwm=255;
 else if(pwm<0) pwm=0;


if (fwdPressed && revPressed) {
    current_state = stop;
  }
  else {
    // Detect new button press only (rising edge logic)
    if (fwdPressed && lastFwd == HIGH) {
      current_state = forward;
    }
    if (revPressed && lastRev == HIGH) {
      current_state = reverse;
    }
  }

  // Save last button states
  lastFwd = fwdPressed;
  lastRev = revPressed;


switch (current_state)
{
case forward:
    digitalWrite(8, LOW);   
    digitalWrite(9, HIGH);  
    analogWrite(10, pwm);    
    digitalWrite(11, LOW);   
   break;
  case reverse:
    digitalWrite(8, HIGH);
    digitalWrite(9, LOW);
    digitalWrite(10, LOW);
    analogWrite(11, pwm);
  break;
 case  stop:
    
    digitalWrite(8, HIGH);
    digitalWrite(9, HIGH);
    digitalWrite(10, LOW);
    digitalWrite(11, LOW);

    break;
  }



  delay(50); 
}

//////////////////////////////////////////////////////////////////////////////////////////
#include <LiquidCrystal.h>


const int RS= 12, EN= 11, D4 = 6, D5 = 5, D6 = 4, D7 = 3;  // same set up  as lec notes
LiquidCrystal myLCD (RS, EN, D4, D5, D6, D7);


void setup() {

Serial.begin(9600);    // initialize serial communication
  
  myLCD.begin(16, 2);

}

void loop() {

int   A0Value= analogRead(A0);
float V0=A0Value*5.0/1023.0;  
float V_motor=V0*2;  // bc of our voltage divider 

int A1value=analogRead(A1);
float resistor =(A1value/1023.0)*1000.0; // show in kohm

myLCD.setCursor(0, 0);
  myLCD.print("V = ");
  myLCD.print(V_motor, 2); // 2 decimal places
  myLCD.print(" V    ");

  myLCD.setCursor(0, 1);
  myLCD.print("R = ");
  myLCD.print((int)resistor); // Display as integer
  myLCD.print(" Ohms   ");

  delay(500);


}// PART C and 

