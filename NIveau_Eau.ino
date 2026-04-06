const int detector = A0;
const int red_1 = 5;
const int red_2 = 4;
const int yellow_1 = 8;
const int yellow_2 = 7;
const int green_1 = 9;
const int green_2 = 10;
const int button = 2; 

// Seuils 
const int LOW_LEVEL = 120;
const int MID_LEVEL = 140;
bool systemOn = false;

void setup() {
  pinMode(detector, INPUT);
  pinMode(button, INPUT_PULLUP);
  pinMode(red_1, OUTPUT);
  pinMode(red_2, OUTPUT);
  pinMode(yellow_1, OUTPUT);
  pinMode(yellow_2, OUTPUT);
  pinMode(green_1, OUTPUT);
  pinMode(green_2, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  // Gestion du bouton
  if (digitalRead(button) == LOW) {
    systemOn = !systemOn; 
    delay(300); 
  }

  if (systemOn) {
    int water_level = analogRead(detector);

    Serial.print("Niveau d'eau : ");
    Serial.println(water_level);

    afficherNiveau(water_level);
  } else {
    eteindreLEDs();
  }
}

// Fonction pour éteindre toutes les LEDs
void eteindreLEDs() {
  digitalWrite(red_1, LOW);
  digitalWrite(red_2, LOW);
  digitalWrite(yellow_1, LOW);
  digitalWrite(yellow_2, LOW);
  digitalWrite(green_1, LOW);
  digitalWrite(green_2, LOW);
}

// Fonction pour gérer les LEDs
void afficherNiveau(int level) {

  eteindreLEDs();

  if (level < LOW_LEVEL) {
    digitalWrite(red_1, HIGH);
    digitalWrite(red_2, HIGH);
  }
  else if (level < MID_LEVEL) {
    digitalWrite(yellow_1, HIGH);
    digitalWrite(yellow_2, HIGH);
  }
  else {
    digitalWrite(green_1, HIGH);
    digitalWrite(green_2, HIGH);
  }
}