int kRedPin = 9;    // Red LED pin
int kGreenPin = 10;  // Green LED pin
int kBluePin = 11;   // Blue LED pin

int lRedPin = 3;    // Red LED pin
int lGreenPin = 5; // Green LED pin
int lBluePin = 6;   // Blue LED pin

#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

#define SEALEVELPRESSURE_HPA (1013.25)

Adafruit_BME280 bme; 
unsigned long previousMillis = 0;  // varijabla za praćenje proteklog vremena
const unsigned long interval = 5000;

String inputString = "";         // a string to hold incoming data
boolean stringComplete = false;  // whether the string is complete

void setup() {
  Serial.begin(9600);           // initialize serial communication
  pinMode(kRedPin, OUTPUT);      // set kRedPin as OUTPUT
  pinMode(kGreenPin, OUTPUT);    // set kGreenPin as OUTPUT
  pinMode(kBluePin, OUTPUT);     // set kBluePin as OUTPUT
  pinMode(lRedPin, OUTPUT);      // set lRedPin as OUTPUT
  pinMode(lGreenPin, OUTPUT);    // set lGreenPin as OUTPUT
  pinMode(lBluePin, OUTPUT);     // set lBluePin as OUTPUT

  if (!bme.begin(0x76)) { // Inicijalizacija BME280 senzora
    Serial.println("Could not find a valid BME280 sensor, check wiring!");
    while (1);
  }
}

void loop() {
  
  // send data only when you receive data:
  if (stringComplete) 
   {

    // Izvrši odgovarajuću akciju na temelju komande
    if (inputString.startsWith("analogWrite")) {
      // Parsiraj komandu kako bi dobio vrijednosti pina i intenziteta
      int spaceIndex = inputString.indexOf(' ');
      int pin = inputString.substring(spaceIndex + 1, inputString.indexOf(' ', spaceIndex + 1)).toInt();
      int intensity = inputString.substring(inputString.lastIndexOf(' ') + 1).toInt();
      //Serial.println("Analog Write pin: "+String(pin)+" intenzitet "+String(intensity));
      // Postavi analogni izlaz na određenom pinu
      analogWrite(pin, intensity);
    }
    else if (inputString.startsWith("LightOn")) {
      //Serial.println("Uklj");
      // Turn on LEDs
      
      analogWrite(lRedPin, 0);  
      analogWrite(lGreenPin, 0);
      analogWrite(lBluePin, 0); 
    } else if (inputString.startsWith("LightOff")) {
      //Serial.println("Isklj");
      // Turn off LEDs
      
      analogWrite(lRedPin, 255);  
      analogWrite(lGreenPin, 255);
      analogWrite(lBluePin, 255);
    } else if (inputString.startsWith("l")) {
      
      // Set LED colors
      int redVal, greenVal, blueVal;
      int comma1 = inputString.indexOf(',');
      int comma2 = inputString.indexOf(',', comma1 + 1);
      redVal = inputString.substring(2, comma1).toInt();
      greenVal = inputString.substring(comma1+1, comma2).toInt();
      blueVal = inputString.substring(comma2+1).toInt();
     
      analogWrite(lRedPin, 255 - redVal);   
      analogWrite(lGreenPin, 255 - greenVal);
      analogWrite(lBluePin,   255 - blueVal);
      Serial.println("Klima crveni: "+String(redVal)+" zeleni "+String(greenVal)+" plavi "+String(blueVal));
    } else if (inputString.startsWith("acOn") ){
      analogWrite(kRedPin,0);
      analogWrite(kGreenPin, 0);
      analogWrite(kBluePin,0);
    } else if(inputString.startsWith("acOff")){
      analogWrite(kRedPin,255);
      analogWrite(kGreenPin,255);
      analogWrite(kBluePin,255);
    }

    // clear the string:
    inputString = "";
    stringComplete = false;
  }

  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    
    float temperature = bme.readTemperature(); // Čitanje temperature u Celzijusima
    float humidity = bme.readHumidity(); // Čitanje relativne vlažnosti u postocima
    float pressure = bme.readPressure() / 100.0F; // Čitanje atmosferskog tlaka u hektopaskalima

    
    Serial.print("Temperature = ");
    Serial.print(temperature);
    Serial.println(" *C");

    Serial.print("Humidity = ");
    Serial.print(humidity);
    Serial.println(" %");

    Serial.print("Pressure = ");
    Serial.print(pressure);
    Serial.println(" hPa");



    previousMillis = currentMillis;
  
}
}

/*
  SerialEvent occurs whenever a new data comes in the
 hardware serial RX.  This routine is run between each
 time loop() runs, so using delay inside loop can delay
 response.  Multiple bytes of data may be available.
 */
void serialEvent() {
 
  while (Serial.available()) {
    // get the new byte:
   
    char inChar = (char)Serial.read(); 
    // add it to the inputString:
    inputString += inChar;
    // if the incoming character is a newline, set a flag
    // so the main loop can do something about it:
    if (inChar == '\n') {
      stringComplete = true;
    }
  }
}

