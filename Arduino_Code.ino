#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1); // Initialize the OLED display

// Variables to store user details
String name = "";
String age = "";
String address = "";
String occupation = "";
String mobile = "";

void setup() {
  // Start serial communication
  Serial.begin(9600); 
  
  // Initialize the OLED display
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // Infinite loop if display fails
  }
  
  display.display();  // Show initial splash screen
  delay(2000);  // Wait for 2 seconds
  display.clearDisplay();  // Clear the screen
}

void loop() {
  // Check if there is incoming data from Flask (Serial)
  if (Serial.available() > 0) {
    // Read the incoming string data
    String incomingData = Serial.readStringUntil('\n');
      // Debugging: Print the received data
    Serial.println("Received Data: " + incomingData);
    
    // Parse the data
    int firstComma = incomingData.indexOf(',');
    int secondComma = incomingData.indexOf(',', firstComma + 1);
    int thirdComma = incomingData.indexOf(',', secondComma + 1);
    int fourthComma = incomingData.indexOf(',', thirdComma + 1);
    
    if (firstComma != -1 && secondComma != -1 && thirdComma != -1 && fourthComma != -1) {
      // Extract individual fields from the received string
      name = incomingData.substring(0, firstComma);
      age = incomingData.substring(firstComma + 1, secondComma);
      address = incomingData.substring(secondComma + 1, thirdComma);
      occupation = incomingData.substring(thirdComma + 1, fourthComma);
      mobile = incomingData.substring(fourthComma + 1);
      
      // Display the data on the OLED
      display.clearDisplay();
      display.setTextSize(1);
      display.setTextColor(SSD1306_WHITE);
      display.setCursor(0, 0);
      display.print("Match Found");
      display.setCursor(0, 10);
      display.print("Name: " + name);
      display.setCursor(0, 20);
      display.print("Age: " + age);
      display.setCursor(0, 30);
      display.print("Address: " + address);
      display.setCursor(0, 40);
      display.print("Occupation: " + occupation);
      display.setCursor(0, 50);
      display.print("Mobile: " + mobile);
      
      display.display(); // Update the OLED with new data
  }
    }
    
    
}
