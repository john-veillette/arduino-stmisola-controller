#include <Wire.h>//Include the Wire library to talk I2C
#include <Adafruit_MCP4725.h>

//This is the I2C Address of the MCP4725, by default (A0 pulled to GND).
//Please note that this breakout is for the MCP4725A0. 
#define MCP4725_ADDR 0x60   
//For devices with A0 pulled HIGH, use 0x61
Adafruit_MCP4725 dac; // declare DAC control object

// declare an array to receive data over serial from control computer
const byte numChars = 32;
char receivedChars[numChars];
boolean newData = false;

void setup()
{
  Wire.begin();

  // Set A2 and A3 as Outputs to make them our GND and Vcc,
  //which will power the MCP4725
  pinMode(A2, OUTPUT);
  pinMode(A3, OUTPUT);
  pinMode(A6, INPUT); // just making sure these two
  pinMode(A7, INPUT); // aren't doing anything disruptive
  digitalWrite(A2, LOW);//Set A2 as GND
  digitalWrite(A3, HIGH);//Set A3 as Vcc
  // I2C communication with MCP4725 is on A4 and A5

  Serial.begin(9600); // baud rate 
  dac.begin(MCP4725_ADDR); 
  dac.setVoltage(0, false);// start voltage at zero
}

void recvWithStartEndMarkers() {
    static boolean recvInProgress = false;
    static byte ndx = 0;
    char startMarker = '<';
    char endMarker = '>';
    char rc;
 
    while (Serial.available() > 0 && newData == false) {
        rc = Serial.read();

        if (recvInProgress == true) {
            if (rc != endMarker) {
                receivedChars[ndx] = rc;
                ndx++;
                if (ndx >= numChars) {
                    ndx = numChars - 1;
                }
            }
            else {
                receivedChars[ndx] = '\0'; // terminate the string
                recvInProgress = false;
                ndx = 0;
                newData = true;
            }
        }

        else if (rc == startMarker) {
            recvInProgress = true;
        }
    }
}

void deliverPulse() {
    if (newData == true) {
        int pulse_num;
        for (pulse_num = 0; pulse_num < 10; pulse_num++) { // 10 pulses
            dac.setVoltage(atoi(receivedChars), false); 
            delay(10); // pulse width in ms
            dac.setVoltage(0, false); 
            delay(10); // time between pulses
        }
        newData = false;
    }
}

//---------------------------------------------------
void loop()
{
  recvWithStartEndMarkers();
  deliverPulse();
}
