#include <SoftwareSerial.h>
SoftwareSerial BT_Serial(2, 3); // RX, TX

#define enA 10 // Enable1 L298 Pin enA 
#define in1 9  // Motor1  L298 Pin in1 
#define in2 8  // Motor1  L298 Pin in2
#define in3 7  // Motor2  L298 Pin in3 
#define in4 6  // Motor2  L298 Pin in4 
#define enB 5  // Enable2 L298 Pin enB 

int bt_data; // variable to receive data from the serial port
int Speed = 130;  

void setup(){ 
  pinMode(enA, OUTPUT); 
  pinMode(in1, OUTPUT); 
  pinMode(in2, OUTPUT); 
  pinMode(in3, OUTPUT);   
  pinMode(in4, OUTPUT); 
  pinMode(enB, OUTPUT); 

  Serial.begin(9600); // start serial communication at 9600bps
  BT_Serial.begin(9600); 

  Stop();
}

void loop(){  
  if(BT_Serial.available() > 0){       
    bt_data = BT_Serial.read(); 
    Serial.println(bt_data);     
    
    // Values > 20 are used for Speed control
    if(bt_data > 20){
      Speed = bt_data;
      if (Speed > 255) Speed = 255;
    } 
    else if(bt_data == 1 || bt_data == '1' || bt_data == 'F' || bt_data == 'f'){ forword(); }  
    else if(bt_data == 2 || bt_data == '2' || bt_data == 'B' || bt_data == 'b'){ backword();}  
    else if(bt_data == 3 || bt_data == '3' || bt_data == 'L' || bt_data == 'l'){ turnLeft();}  
    else if(bt_data == 4 || bt_data == '4' || bt_data == 'R' || bt_data == 'r'){ turnRight();} 
    else if(bt_data == 5 || bt_data == '5' || bt_data == 'S' || bt_data == 's'){ Stop(); }     
  }

  analogWrite(enA, Speed); 
  analogWrite(enB, Speed); 

  delay(10);
}

void forword(){  
  digitalWrite(in1, HIGH); 
  digitalWrite(in2, LOW);  
  digitalWrite(in3, HIGH);  
  digitalWrite(in4, LOW); 
}

void backword(){ 
  digitalWrite(in1, LOW);  
  digitalWrite(in2, HIGH); 
  digitalWrite(in3, LOW); 
  digitalWrite(in4, HIGH);  
}

void turnRight(){ 
  digitalWrite(in1, HIGH);  
  digitalWrite(in2, LOW);  
  digitalWrite(in3, LOW);  
  digitalWrite(in4, HIGH); 
}

void turnLeft(){ 
  digitalWrite(in1, LOW); 
  digitalWrite(in2, HIGH);  
  digitalWrite(in3, HIGH); 
  digitalWrite(in4, LOW);  
}

void Stop(){ 
  digitalWrite(in1, LOW); 
  digitalWrite(in2, LOW); 
  digitalWrite(in3, LOW); 
  digitalWrite(in4, LOW); 
}

