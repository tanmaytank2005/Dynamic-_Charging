// Define IR sensor input pins (D2 to D9) 
const int irPins[8] = {2, 3, 4, 5, 6, 7, 8, 9}; 


// Define Relay output pins (D10 to D17) 
const int relayPins[8] = {10, 11, 12, 13, A0, A1, A2, A3}; 

void setup() { 
// Initialize Serial Monitor (optional) 
Serial.begin(9600); 

// Set IR sensor pins as INPUT 
for (int i = 0; i < 8; i++) { 
pinMode(irPins[i], INPUT); 
} 

// Set Relay pins as OUTPUT and keep them OFF initially 
for (int i = 0; i < 8; i++) { 
pinMode(relayPins[i], OUTPUT); 
digitalWrite(relayPins[i], HIGH); // Assuming active LOW relay 
}

void loop() { 
for (int i = 0; i < 8; i++) { 
int sensorValue = digitalRead(irPins[i]);
}

// If IR sensor is triggered (LOW), turn on the corresponding relay 
if (sensorValue == LOW) { 
digitalWrite(relayPins[i], LOW); // Turn ON relay (active LOW) 
Serial.print("Car detected at IR "); 
Serial.println(i + 1); 
} 
else { 
digitalWrite(relayPins[i], HIGH); // Turn OFF relay 
} 

delay(100); // Small delay for stability 
}