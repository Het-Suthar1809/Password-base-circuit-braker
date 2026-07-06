#include <Keypad.h>
//Created By Het Suthar

// FIXED: Added 'const' to prevent the string constant conversion error
const char* password = "2006";  // change the password here, just pick any 4 numbers

int position = 0;

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = { 9, 8, 7, 6 };
byte colPins[COLS] = { 5, 4, 3, 2 };

Keypad keypad = Keypad( makeKeymap(keys), rowPins, colPins, ROWS, COLS );

int Lock = 13;

void setup() {
  pinMode(Lock, OUTPUT);
  LockedPosition(true);
}

void loop() {
  char key = keypad.getKey();

  if (key) { // Only do something if a key was actually pressed
    
    // Reset if * or # is pressed
    if (key == '*' || key == '#') {
      position = 0;
      LockedPosition(true);
    }
    // Check if the pressed key matches the correct password character
    else if (key == password[position]) {
      position++;
    } 
    // OPTIONAL: Reset position if the WRONG key is pressed
    else {
      position = 0; 
    }

    // Unlock if all 4 digits are correct
    if (position == 4) {
      LockedPosition(false);
      position = 0; // Reset position so it doesn't get stuck unlocked
    }
  }
  
  delay(10); // 100ms is a bit long for keypad reading, 10ms is more responsive
}

void LockedPosition(int locked) {
  if (locked) {
    digitalWrite(Lock, HIGH);
  } else {
    digitalWrite(Lock, LOW);
  }
}
