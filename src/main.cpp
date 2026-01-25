/*
#include <Arduino.h>
#include <math.h>

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>


// joystick pins
#define VRX1_PIN A4    //left joystick x
#define VRY1_PIN A5    //left joysticl y
#define VD1_PIN  2     //left joystick SW

#define VRX2_PIN A6    //right joystick x
#define VRY2_PIN A7    //right joystick y
#define VD2_PIN  3     //right joystick SW


// extra Buttons
#define BD1 4         
#define BD2 5

#define BD3 6 //Channel switch
#define BD4 7 //Channel switch


// LED 
#define LED1 8


// potentiometer
#define POT1 A3


// NRF24L01 module 
#define MISO 12
#define MOSI 11
#define SCK  13
#define CSN  10
#define CE   9


RF24 radio(CE, CSN); // CE, CSN
const byte address[6] = "00001"; // 5-byte address


//State machine for Transmitter
String Transmitter_States[5] = {"IDL ","BNDG","CNTD","CMDM","FAIL"};
#define IDLE             0
#define BINDING          1
#define CONNECTED        2
#define COMMANDMODE      3
#define FAILSAFE         4

//States for Drone
String Drone_States[7] = {"DAM ","AM  ","TKF ","FLT ","LNDG","EMRG","CALB"};
#define DISARMED      0
#define ARMED         1
#define TAKEOFF       2
#define FLIGHT        3
#define LANDING       4
#define EMERGENCY     5
#define CALLIBRATION  6



int val_x1  = 0;
int val_y1  = 0;
int val_x2  = 0;
int val_y2  = 0;
int val_pot = 0;

bool B_F1   = false;
bool B_F2   = false;
bool B_F3   = false;

bool V_F1   = false;
bool V_F2   = false;

// Define struct for data to be transmitted wire lessly
struct DataPacket {
  int state;
  int val1;
  int val2;
  int val3;
  int val4;
  bool sw1;
  bool sw2;

};



void GPIO_init()
{
  //pinMode(VD1_PIN,INPUT_PULLUP);
  //pinMode(VD2_PIN,INPUT_PULLUP);
  pinMode(BD1,INPUT_PULLUP);
  pinMode(BD2,INPUT_PULLUP);
  //pinMode(BD3,INPUT_PULLUP);

 //pinMode(LED1,OUTPUT);
//  digitalWrite(LED1 , LOW);

}

void timer1_init()
{
  TCCR1A = 0x00;                                                   // Normal mode
  TCCR1B = (1 << WGM12) | (0 << CS10) | (0 << CS11) | (1 << CS12);  // Prescaler = 256;
  OCR1A = 6250 - 1;                                                 // for 
  TCNT1 = 0;                                                       // Set Timer1 initial value
  // TIMSK1 = (1 << TOIE1);                                        // Enable Timer1 overflow
  TIMSK1 = (1 << OCIE1A);    
}



void readAnalogs()
{
  val_x1  = analogRead(VRX1_PIN);
  val_y1  = analogRead(VRY1_PIN);
  val_x2  = analogRead(VRX2_PIN);
  val_y2  = analogRead(VRY2_PIN);
  val_pot = analogRead(POT1);
}

DataPacket packet;  // packet class defined

void transmit(int state, int val1, int val2, int val3, int val4, bool sw1, bool sw2)
{
 
  packet.state = state;
  packet.val1 = val1;
  packet.val2 = val2;
  packet.val3 = val3;
  packet.val4 = val4;

  packet.sw1 = sw1;
  packet.sw2 = sw2;



  radio.write(&packet, sizeof(packet));
}



void TransmitterInit() {
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);  
  radio.setDataRate(RF24_250KBPS);  // Must match receiver
  radio.stopListening();          
}






void setup() {

  Serial.begin(115200);
  GPIO_init();
  //timer1_init();
  TransmitterInit();

}

void loop() {
  readAnalogs();
  transmit(COMMANDMODE, val_x1, val_y1, val_x2, val_y2, LOW, LOW);
  delay(50);
 
}


ISR(TIMER1_COMPA_vect)
{
  
  //Serial.println(String(val_pot)+","+String(val_x1)+","+String(val_y1)+","+String(val_x2)+","+String(val_y2));
  
}

*/


/*
#include <Arduino.h>
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
RF24 radio(9, 10); // CE, CSN
const byte address[6] = "00001";
void setup() {
 Serial.begin(9600);
 radio.begin();
 radio.openWritingPipe(address);
 radio.setPALevel(RF24_PA_HIGH);
 radio.stopListening();
}
void loop() {
 const char text[] = "Hello from Nano";
 bool success = radio.write(&text, sizeof(text));
 if (success) {
   Serial.println("Message sent successfully!");
 } else {
   Serial.println("Message failed to send.");
 }
 delay(100);
}
 */
 

 
 #include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
RF24 radio(9, 10); // CE, CSN
const byte address[6] = "00001";
void setup() {
 Serial.begin(9600);
 radio.begin();
 radio.openReadingPipe(0, address);
 radio.setPALevel(RF24_PA_HIGH);
 radio.startListening();
}
void loop() {
 if (radio.available()) {
   char text[32] = "";
   radio.read(&text, sizeof(text));
   Serial.print("Received: ");
   Serial.println(text);
 }
}
 