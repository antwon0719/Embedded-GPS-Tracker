/*/
 * GPS Coordinates + Signal Indicator on Micro OLED  (corrected)
 * -------------------------------------------------------------
 * Board  : Adafruit Feather M0 Proto        (https://www.adafruit.com/product/2772)
 * GPS    : Adafruit Ultimate GPS FeatherWing (https://www.adafruit.com/product/3133)  -> UART (Serial1)
 * Display: SparkFun Qwiic Micro OLED         (https://www.sparkfun.com/products/22495) -> I2C (Qwiic)
 *
 * Libraries (Arduino IDE Library Manager):
 *   - "Adafruit GPS Library"
 *   - "SparkFun Qwiic OLED Arduino Library"   (v1.0.10 if newer versions fail to compile on M0)
 *
 * About "signal strength": the Arduino Adafruit_GPS library only parses RMC/GGA
 * data, so it does NOT expose per-satellite SNR. The practical signal indicators
 * it DOES give are the number of satellites (GPS.satellites) and the fix quality
 * (GPS.fixquality: 0 = none, 1 = GPS fix, 2 = DGPS fix). More satellites / a higher
 * fix quality = a stronger, more reliable position. Those are shown below.
 */

#include <Adafruit_GPS.h> //libraries
#include <SparkFun_Qwiic_OLED.h>

// --- GPS on the M0's hardware serial port ---
#define GPSSerial Serial1 ///replaces serial1 with gpsserial for the port tx.rx pins
Adafruit_GPS GPS(&GPSSerial); ///gps in the code from now on mean gpsserial for the object

// --- Micro OLED over Qwiic / I2C ---
QwiicMicroOLED oled; ///name Oled

const unsigned long REFRESH_MS = 1000; ///refresh rate of 1 second,, refresh_ms is the name, unsigned mean cant be negative and long means i can use big numbers
unsigned long lastRefresh = 0; ///the last time the screen updated, time is 0 so it should be instant i believe..., there is no const because it cant be constant it need to change

void setup() {
  Serial.begin(115200); ///connection speed of 115200 baud

  Wire.begin();
  if (oled.begin() == false) { ///only runs if something is wrong and the oled will not display
    pinMode(LED_BUILTIN, OUTPUT); //red LED, blinks the LED
    while (true) { //freezes the program
      digitalWrite(LED_BUILTIN, HIGH); delay(200);
      digitalWrite(LED_BUILTIN, LOW);  delay(200);
    } //200 milliseconds turns on and off the led.
  }
  oled.erase();
  oled.text(0, 0, "GPS start"); //what we want on the screen
  oled.display(); //how it actually appears

  GPS.begin(9600); //starts the connection at  9600 baud
  GPS.sendCommand(PMTK_SET_NMEA_OUTPUT_RMCGGA); //tells the GPS to only send two types of data messages RMC and GGA.
  GPS.parse(GPS.lastNMEA()); //gives most recent complete sentence the GPS received, decodes into latitude, longitude, satellite count, fix quality
  }

  if (millis() - lastRefresh >= REFRESH_MS) { //slow down the refresh rate
    lastRefresh = millis(); //setting the most recent millis as lastrefresh, so in the equation you subtract that old millis to the new one
    drawScreen();
  }
}

void drawScreen() {
  char line[24]; //an array that is a 24 character line
  oled.erase();
  
  Serial.print("fix="); Serial.print((int)GPS.fix);
  Serial.print(" qual="); Serial.print((int)GPS.fixquality);
  Serial.print(" latDeg="); Serial.print(GPS.latitudeDegrees, 6);
  Serial.print(" lonDeg="); Serial.print(GPS.longitudeDegrees, 6);
  Serial.print(" rawLat="); Serial.print(GPS.latitude, 4);
  Serial.print(GPS.lat);
  Serial.print(" rawLon="); Serial.print(GPS.longitude, 4);
  Serial.println(GPS.lon); 

  if (GPS.fix) { //show real coordinates when it catches your position
    //snprintf(line, sizeof(line), "La %d", GPS.latitude_fixed);
    //snprintf(line,sizeof(line),"THAD %.2f", 1.1234);
    oled.setCursor(0,0);
    oled.print(GPS.latitudeDegrees,4);
    //oled.text(0, 0, line);

    //snprintf(line, sizeof(line), "Lo %d", GPS.longitude_fixed);
    //oled.text(0, 10, line);
    oled.setCursor(0, 10);
    oled.print(GPS.longitudeDegrees,4);

    snprintf(line, sizeof(line), "Sats %d", (int)GPS.satellites);
    oled.text(0, 20, line);

    snprintf(line, sizeof(line), "Qual %d", (int)GPS.fixquality);
    oled.text(0, 30, line);
  } else { //can't catch your position and displays "No GPS fix"
    oled.text(0, 0, "No GPS fix");
    snprintf(line, sizeof(line), "Sats %d", (int)GPS.satellites);
    oled.text(0, 12, line);
  }

  oled.display();
}
