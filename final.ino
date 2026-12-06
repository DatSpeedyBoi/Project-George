/*
Final Project Code
Desky Buddy & Study Timer
George
*/

#include <Adafruit_SSD1306.h> // includes the libraries needed
#include <FluxGarage_RoboEyes.h> // imported library
#include <Servo.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define lightPin A0 // defines all the pins that are used
#define servoPin 10
#define timerStartPin 2
#define resetPin 3
#define buzzerPin 9
#define pirPin 8

// create a RoboEyes instance using an Adafruit_SSD1306 display driver
RoboEyes<Adafruit_SSD1306> roboEyes(display); 

Servo myServo;

const unsigned int interval = 2000; // sets the interval for servo moving, as well as the timers
const unsigned long startTime = 3000;//10UL * 60 * 1000;
const unsigned long extraTime = 3000;//5UL * 60 * 1000;
unsigned int pastMillis = 0;
bool idle = true;

void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // checks if the screen fails
    Serial.println("SSD1306 initialization failed");
    while (true) {
      delay(100);
    }
  }

  roboEyes.begin(SCREEN_WIDTH, SCREEN_HEIGHT, 100);// sets up the robo eyes
  roboEyes.setPosition(DEFAULT);
  roboEyes.setAutoblinker(ON, 3, 2);
  roboEyes.setIdleMode(ON, 2, 2);

  myServo.attach(servoPin);// gets the servo ready

  pinMode(2, INPUT_PULLUP); // establishes all the pin modes
  pinMode(3, INPUT_PULLUP);
  pinMode(timerStartPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  pinMode(pirPin, INPUT);
}

void loop() {
  static unsigned long timerStarted = 0; // establishes the timers
  static unsigned long timerDuration;
  int movement = digitalRead(pirPin); // reads a PIR
  if(digitalRead(timerStartPin) == LOW) // runs idle condition
    {
      delay(100);
      if(idle) // checks the idle condition
      {
        idle = false; // if diling, stop and start the counter
        timerStarted = millis();
        timerDuration = startTime;
      } else
      {
        timerDuration += extraTime; // adds extra time when needed
      }
    }
    if (digitalRead(resetPin) == LOW) // reset pin
    {
      idle = true;
      noTone(buzzerPin);
    }

  if(idle) // if idle
  {
    int lightLevel = analogRead(lightPin); // reads light level
    if(lightLevel < 200)
    {
      roboEyes.setMood(TIRED); // show tired if low light
    } else if (movement == HIGH)
    {
      roboEyes.setMood(ANGRY); // be mad if movement is shown
      tone(buzzerPin, 750);
      delay(500);
      noTone(buzzerPin);
    } else
    {
      roboEyes.setMood(HAPPY); // default is happy
    }
    roboEyes.update(); // update eyes drawings

    long currentMillis = millis(); // keeps track of time
    if(currentMillis - pastMillis >= interval) // moves the servo every so often
    {
      int randomAngle = random(1,4);
      if(randomAngle == 1)
      {
        myServo.write(85);
      } else if (randomAngle == 2)
      {
        myServo.write(59);
      }else
      {
        myServo.write(144);
      }
      pastMillis = currentMillis;
    }
  }
  if(!idle)
  {
    unsigned long elapsedTime = millis() - timerStarted;
    if(elapsedTime >= timerDuration) // set off the buzzer if time is up
    {
      idle = true;
      tone(buzzerPin, 750);
    } else 
    {
      unsigned long timeLeft = timerDuration - elapsedTime; // arithemetic for the itme remaining in hours, mins, and secs
      timeLeft = (timeLeft + 999) / 1000;
      int hours = timeLeft / 3600;
      int minutes = (timeLeft / 60) % 60;
      int seconds = timeLeft % 60;

      display.clearDisplay(); // establishes the display setup for the timer
      display.setTextColor(SSD1306_WHITE);
      display.setTextSize(2.8);
      display.setCursor(16, 24);
      myServo.write(90);

      if (hours < 10) { // prints out the time with leading 0's where needed
        display.print('0');
      }
      display.print(hours);
      display.print(':');

      if (minutes < 10) {
        display.print('0');
      }
      display.print(minutes);
      display.print(':');

      if (seconds < 10) {
        display.print('0');
      }
      display.print(seconds);

      display.display();
    }
  }
}
