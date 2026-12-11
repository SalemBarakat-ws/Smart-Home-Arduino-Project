

#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <DHT.h>
#include <SoftwareSerial.h>
 SoftwareSerial Bluetooth(0,1);

DHT dht(8,DHT11);
Servo s;
LiquidCrystal_I2C lcd(0x27,16,2);
#define relay1 4
#define relay2 5
#define gled1 48
#define gled2 49
#define led 7
#define buz 9
#define flame 6
#define gas A1
#define soil A0
#define dhtpin 8
#define RST_PIN 11
#define SS_PIN 53
//medal id:71A63527
//card id :80D09A22
byte readCard[4];
String MasterTag = "80D09A22";	// REPLACE this Tag ID with your Tag ID!!!
String tagID = "";

// Create instances
MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
s.attach(10);
  s.write(0);
    lcd.init();
  lcd.clear();         
  lcd.backlight();
  // Initiating
  SPI.begin(); // SPI bus
  mfrc522.PCD_Init(); // MFRC522
  pinMode(gled1,OUTPUT);
   pinMode(gled2,OUTPUT);
    pinMode(led,OUTPUT);
     pinMode(relay1,OUTPUT);
     pinMode(relay2,OUTPUT);
     pinMode(soil,INPUT);
     pinMode(gas,INPUT);
     pinMode(flame,INPUT);
     pinMode(buz,OUTPUT);
  dht.begin();

  lcd.clear();

}

void loop() {
  // put your main code here, to run repeatedly:
   
while (getID()) 
  {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" Access Control ");
  lcd.setCursor(0, 1);
  lcd.print("Scan Your Card>>");
    
    if (tagID == MasterTag) 
    {
      lcd.clear();
      
      lcd.print(" Access Granted!");
      // You can write any code here like opening doors, switching on a relay, lighting up an LED, or anything else you can think of.
    s.write(90);
    digitalWrite(gled1,1);
    digitalWrite(gled2,1);
    delay(1000);
    s.write(0);
    digitalWrite(gled1,0);
    digitalWrite(gled2,0);
    }
    else
    {
      lcd.print(" Access Denied!");
      s.write(0);
      digitalWrite(gled1,0);
    digitalWrite(gled2,0);
    }
    
      lcd.setCursor(0, 1);
      lcd.print(" ID : ");
      lcd.print(tagID);
      

}
  int v=digitalRead(flame);
  int v2=analogRead(gas);
  int v3=analogRead(soil);
  int v4=map(v2,0,1023,0,100);//gas
  int v5=map(v3,1023,0,0,100);//soil
  int t=dht.readTemperature();
  int h=dht.readHumidity();
  if(v==1){
    digitalWrite(buz,1);
   
  }
  else{
    digitalWrite(buz,0);

   
  }
  
  lcd.clear();
  lcd.setCursor(0,1);
  lcd.print("Gas ");
  lcd.print(v4);
  lcd.print(" %");
  
  lcd.setCursor(0,0);
  lcd.print("Temperature ");
  lcd.print(t);
  lcd.print(" C");
  delay(100);

  if (v5<50){
    digitalWrite(relay2,0);
  }
  else{
    digitalWrite(relay2,1);
  }
  if(t>33){
    digitalWrite(relay1,0);
  }
  else{
    digitalWrite(relay1,1);
  }

  if (Serial.available()>0) {
   char data = Serial.read();

    if (data=='1'){
      digitalWrite(led,1);
    }
    else if (data=='2')
    {
      digitalWrite(led,0);
    }
    else if (data=='3')
    {
      s.write(90);
      digitalWrite(gled1,1);
      digitalWrite(gled2,1);
    }
    else if (data=='4')
    {
      s.write(0);
       digitalWrite(gled1,0);
      digitalWrite(gled2,0);
    }

    else if (data=='5')
    {
      digitalWrite(relay1,0);
      delay(5000);
      
    }
   else if (data=='6')
    {
      digitalWrite(relay1,0);
      delay(6000);
      
    }
    else if (data=='7')
    {
      digitalWrite(relay1,0);
      delay(7000);
      
    }
    else if (data=='8')
    {
      digitalWrite(relay1,0);
      delay(8000);
      
    }
     else if (data=='9')
    {
      digitalWrite(relay1,0);
      delay(9000);
      
    }
     else if (data=='0')
    {
      digitalWrite(relay1,1);
      
      
    }
    
    
  }

}
boolean getID() 
{
  // Getting ready for Reading PICCs
  if ( ! mfrc522.PICC_IsNewCardPresent()) { //If a new PICC placed to RFID reader continue
  return false;
  }
  if ( ! mfrc522.PICC_ReadCardSerial()) { //Since a PICC placed get Serial and continue
  return false;
  }
  tagID = "";
  for ( uint8_t i = 0; i < 4; i++) { // The MIFARE PICCs that we use have 4 byte UID
  //readCard[i] = mfrc522.uid.uidByte[i];
  tagID.concat(String(mfrc522.uid.uidByte[i], HEX)); // Adds the 4 bytes in a single String variable
  }
  tagID.toUpperCase();
  mfrc522.PICC_HaltA(); // Stop reading
  return true;
}
