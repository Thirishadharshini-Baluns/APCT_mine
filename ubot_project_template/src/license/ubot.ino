
int pin1 = 4, pin2 = 5;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  while(!Serial);
  pinMode(pin1, OUTPUT);
  pinMode(pin2, OUTPUT);
}

void serialFlush(){
  while(Serial.available() > 0) {
    char t = Serial.read();
  }
}  

void loop() {
  // put your main code here, to run repeatedly:
  while(Serial.available()){
    uint8_t ip_bytes[5]= {0};
    int8_t op = 0;
    uint8_t no_of_bytes = Serial.readBytes(ip_bytes, 5); 
    if(ip_bytes[0] == 0xAA && ip_bytes[4] == 0x55){
      switch(ip_bytes[1]){
        case 0x01:
          digitalWrite(pin1, HIGH);
          delay(ip_bytes[2] * 10);
          digitalWrite(pin1, LOW);
          break;
        case 0x02:
          digitalWrite(pin2, HIGH);
          delay(ip_bytes[2] * 10);
          digitalWrite(pin2, LOW);
          break;
        default:
          delay(1);
          op = -1;
          break;
      }
      
      //Serial.write(op);
    //  serialFlush();   
    }
  }
}
