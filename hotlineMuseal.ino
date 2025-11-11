#include "Arduino.h"
#include <Keypad.h>
#include "DFRobotDFPlayerMini.h"

#if (defined(ARDUINO_AVR_UNO) || defined(ESP8266))  // Using a soft serial port
#include <SoftwareSerial.h>
SoftwareSerial softSerial(/*rx =*/10, /*tx =*/11);
#define FPSerial softSerial
#else
#define FPSerial Serial1
#endif

DFRobotDFPlayerMini myDFPlayer;
void printDetail(uint8_t type, int value);

const int ROW_NUM = 4;  //four rows
const int COLUMN_NUM = 4;

// TOUCHES CHOIX
int touchePrecedente = 0;
int toucheSuivante = 0;
int toucheEntree = 0;

// TOUCHES NIVEAUX
int toucheNiveau = 0;
char niveau = 'A';
int toucheNiveau1 = 0;
int toucheNiveau2 = 0;
int toucheNiveau3 = 0;

int mp3ToPlay = 0;

int convertKeypadToInt(char key) {
  return key - '0';
}

char playlists_nv_1[2][3] = {
  { 1, 2, 3 },
  { 1, 2, 3 }
};
char playlist_nv_2[2] = {};

//four columns

char keys[ROW_NUM][COLUMN_NUM] = {
  { '1', '2', '3', 'A' },
  { '4', '5', '6', 'B' },
  { '7', '8', '9', 'C' },
  { '*', '0', '#', 'D' }
};

byte pin_rows[ROW_NUM] = { 9, 8, 7, 6 };       //connect to the row pinouts of the keypad
byte pin_column[COLUMN_NUM] = { 5, 4, 3, 2 };  //connect to the column pinouts of the keypad

Keypad keypad = Keypad(makeKeymap(keys), pin_rows, pin_column, ROW_NUM, COLUMN_NUM);

int niveau1[2];
int niveau2[2][2];
int niveau3[2][2][2];

void setup() {
  Serial.println('hello');
  niveau1[0] = 1;
  niveau1[1] = 2;
  niveau2[0][0] = 11;
  niveau2[0][1] = 12;
  niveau2[1][0] = 21;
  niveau2[1][1] = 22;
  niveau3[0][0][0] = 111;
  niveau3[0][0][1] = 112;
  niveau3[0][1][0] = 121;
  niveau3[0][1][1] = 122;
  niveau3[1][0][0] = 211;
  niveau3[1][0][1] = 212;
  niveau3[1][1][0] = 221;
  niveau3[1][1][1] = 222;

#if (defined ESP32)
  FPSerial.begin(9600, SERIAL_8N1, /*rx =*/D3, /*tx =*/D2);
#else
  FPSerial.begin(9600);
#endif

  Serial.begin(115200);

  Serial.println();
  Serial.println(F("DFRobot DFPlayer Mini Demo"));
  Serial.println(F("Initializing DFPlayer ... (May take 3~5 seconds)"));

  if (!myDFPlayer.begin(FPSerial, /*isACK = */ true, /*doReset = */ true)) {  //Use serial to communicate with mp3.
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1.Please recheck the connection!"));
    Serial.println(F("2.Please insert the SD card!"));
    while (true) {
      delay(0);  // Code to compatible with ESP8266 watch dog.
    }
  }
  Serial.println(F("DFPlayer Mini online."));

  myDFPlayer.volume(30);  //Set volume value. From 0 to 30
  // myDFPlayer.playMp3Folder(2);  //Play the first mp3
  myDFPlayer.playMp3Folder(0);
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    int touche = convertKeypadToInt(key);
    Serial.print("Niveau=");
    Serial.println(niveau);
    switch (niveau) {
      case 'A':
        toucheNiveau1 = touche;
        Serial.print("toucheNiveau1=");
        Serial.println(toucheNiveau1);
        Serial.println("");

        mp3ToPlay = niveau1[toucheNiveau1 - 1];
        Serial.print("Niveau 1: playMP3=");
        Serial.println(mp3ToPlay);
        myDFPlayer.playMp3Folder(mp3ToPlay);
        niveau = 'B';
        delay(200);
        break;
      case 'B':
        toucheNiveau2 = touche;

        Serial.print("toucheNiveau1=");
        Serial.println(toucheNiveau1);
        Serial.print("toucheNiveau2=");
        Serial.println(toucheNiveau2);
        Serial.println("");

        mp3ToPlay = niveau2[toucheNiveau1 - 1][toucheNiveau2 - 1];
        Serial.print("Niveau 2: playMP3=");
        Serial.println(mp3ToPlay);
        myDFPlayer.playMp3Folder(mp3ToPlay);
        niveau = 'C';
        delay(200);
        break;
      case 'C':
        toucheNiveau3 = touche;


        Serial.print("toucheNiveau1=");
        Serial.println(toucheNiveau1);
        Serial.print("toucheNiveau2=");
        Serial.println(toucheNiveau2);

        Serial.print("toucheNiveau3=");
        Serial.println(toucheNiveau3);
        Serial.println("");


        mp3ToPlay = niveau3[toucheNiveau1 - 1][toucheNiveau2 - 1][toucheNiveau3 - 1];

        Serial.print("Niveau 3: playMP3=");
        Serial.println(mp3ToPlay);
        myDFPlayer.playMp3Folder(mp3ToPlay);
        niveau = 'A';
        delay(200);
        break;
    }
    return;
    // switch (touche) {
    //   case 1:
    //     Serial.println('piste1');
    //     myDFPlayer.playMp3Folder(1);
    //     char key = keypad.getKey();
    //     int toucheCourrante = convertKeypadToInt(key);
    //     Serial.println(toucheCourrante);
    //     Serial.println(sizeof(playlists_nv_1));

    //     for (int i = 0; i < sizeof(playlists_nv_1); i++) {
    //       if (toucheCourrante > 0 && toucheCourrante == 1) {
    //         int numerateur = playlists_nv_1[i][i + 1];
    //         Serial.println("hello cond positive");
    //         Serial.println(numerateur);

    //         myDFPlayer.playMp3Folder(numerateur);
    //         delay(30);
    //       } else if (toucheCourrante > 0 && toucheCourrante == 2) {
    //         int numerateur = playlists_nv_1[i][i + 2];
    //         Serial.println("hello cond negative");
    //         Serial.println(numerateur);
    //         myDFPlayer.playMp3Folder(numerateur);
    //         delay(30);
    //       }
    //     }
    //     break;
    //   case 2:
    //     Serial.println('piste2');
    //     myDFPlayer.playMp3Folder(2);
    //     break;
    // }
  }
}

void printDetail(uint8_t type, int value) {
  switch (type) {
    case TimeOut:
      Serial.println(F("Time Out!"));
      break;
    case WrongStack:
      Serial.println(F("Stack Wrong!"));
      break;
    case DFPlayerCardInserted:
      Serial.println(F("Card Inserted!"));
      break;
    case DFPlayerCardRemoved:
      Serial.println(F("Card Removed!"));
      break;
    case DFPlayerCardOnline:
      Serial.println(F("Card Online!"));
      break;
    case DFPlayerPlayFinished:
      Serial.print(F("Number:"));
      Serial.print(value);
      Serial.println(F(" Play Finished!"));
      break;
    case DFPlayerError:
      Serial.print(F("DFPlayerError:"));
      switch (value) {
        case Busy:
          Serial.println(F("Card not found"));
          break;
        case Sleeping:
          Serial.println(F("Sleeping"));
          break;
        case SerialWrongStack:
          Serial.println(F("Get Wrong Stack"));
          break;
        case CheckSumNotMatch:
          Serial.println(F("Check Sum Not Match"));
          break;
        case FileIndexOut:
          Serial.println(F("File Index Out of Bound"));
          break;
        case FileMismatch:
          Serial.println(F("Cannot Find File"));
          break;
        case Advertise:
          Serial.println(F("In Advertise"));
          break;
        default:
          break;
      }
      break;
    default:
      break;
  }
}
