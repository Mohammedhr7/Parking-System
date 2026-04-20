/*
================================================================================
SMART PARKING SYSTEM - 1 SLOT AVEC SERVI
================================================================================
Composants:
- Capteur HC-SR04 (TRIG=11, ECHO=10)
- LED Verte (Pin 13)
- LED Rouge (Pin 8)
- LCD I2C (SDA=A4, SCL=A5)
- Servo moteur (Pin 9)

Fonctionnement:
- Place libre (>20cm) → LED verte, Servo OUVERT (90°)
- Place occupée (<20cm) → LED rouge, Servo FERME (0°)
================================================================================
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// ==================== LCD I2C ====================
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Si écran vide, essaie 0x3F

// ==================== CAPTEUR HC-SR04 ====================
#define TRIG_PIN 11
#define ECHO_PIN 10

// ==================== LEDs ====================
#define LED_VERTE  13
#define LED_ROUGE  8

// ==================== SERVO ====================
#define SERVO_PIN 6
Servo monServo;

// ==================== PARAMÈTRES ====================
int distanceThreshold = 20;  // Seuil: <20cm = voiture présente
int angleOuvert = 90;        // Angle servo quand ouvert (place libre)
int angleFerme = 0;          // Angle servo quand fermé (place occupée)

// ==================== FONCTION LECTURE DISTANCE ====================
float mesurerDistance() {
  // Envoi signal
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  // Lecture retour
  long duree = pulseIn(ECHO_PIN, HIGH, 50000);
  
  if (duree == 0) {
    return 400;  // Pas de signal → retourne grande distance
  }
  
  float distance = duree * 0.034 / 2;
  
  // Limites
  if (distance > 400) distance = 400;
  if (distance < 2) distance = 2;
  
  return distance;
}

// ==================== FONCTION GESTION SERVO ====================
void gererServo(boolean placeLibre) {
  if (placeLibre) {
    monServo.write(angleOuvert);
    Serial.println("SERVO: OUVERT (90°)");
  } else {
    monServo.write(angleFerme);
    Serial.println("SERVO: FERME (0°)");
  }
}

// ==================== FONCTION AFFICHAGE LCD ====================
void afficherLCD(float distance, boolean placeLibre) {
  lcd.clear();
  
  // Ligne 0 : Distance
  lcd.setCursor(0, 0);
  lcd.print("Dist: ");
  lcd.print(distance);
  lcd.print(" cm");
  
  // Ligne 1 : État + icône servo
  lcd.setCursor(0, 1);
  
  if (placeLibre) {
    lcd.print("LIBRE  ");
    lcd.setCursor(8, 1);
    lcd.print("SERVO:[]");  // Icône ouvert
  } else {
    lcd.print("OCCUPEE");
    lcd.setCursor(8, 1);
    lcd.print("SERVO:X");   // Icône fermé
  }
  
  // LED status sur LCD
  lcd.setCursor(14, 0);
  if (placeLibre) {
    lcd.print("G");  // Vert
  } else {
    lcd.print("R");  // Rouge
  }
}

// ==================== SETUP ====================
void setup() {
  Serial.begin(9600);
  Serial.println("=== SMART PARKING SYSTEM AVEC SERVO ===");
  
  // Initialisation capteur
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  
  // Initialisation LEDs
  pinMode(LED_VERTE, OUTPUT);
  pinMode(LED_ROUGE, OUTPUT);
  
  // Éteindre LEDs au démarrage
  digitalWrite(LED_VERTE, LOW);
  digitalWrite(LED_ROUGE, LOW);
  
  // Initialisation Servo
  monServo.attach(SERVO_PIN);
  monServo.write(angleFerme);  // Démarre fermé
  Serial.println("Servo initialise - Position FERMEE");
  
  // Initialisation LCD I2C
  Wire.begin();
  lcd.init();
  lcd.backlight();
  
  // Écran d'accueil
  lcd.setCursor(0, 0);
  lcd.print("Smart Parking");
  lcd.setCursor(0, 1);
  lcd.print("System Ready!");
  delay(2000);
  lcd.clear();
  
  Serial.println("Systeme pret !");
  Serial.println("Placez un objet devant le capteur pour tester");
  Serial.println("");
  delay(1000);
}

// ==================== LOOP PRINCIPALE ====================
void loop() {
  // 1. Mesurer la distance
  float distance = mesurerDistance();
  
  // 2. Déterminer si place libre
  boolean placeLibre = (distance > distanceThreshold);
  
  // 3. Afficher dans Serial Monitor (debug)
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | ");
  Serial.print(placeLibre ? "LIBRE" : "OCCUPEE");
  Serial.print(" | ");
  
  // 4. Gérer les LEDs
  if (placeLibre) {
    digitalWrite(LED_VERTE, HIGH);
    digitalWrite(LED_ROUGE, LOW);
  } else {
    digitalWrite(LED_VERTE, LOW);
    digitalWrite(LED_ROUGE, HIGH);
  }
  
  // 5. Gérer le Servo
  gererServo(placeLibre);
  
  // 6. Afficher sur LCD
  afficherLCD(distance, placeLibre);
  
  // 7. Pause
  delay(500);
}