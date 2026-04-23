#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ===== CONFIG =====
#define TEST_MODE false  // Set to true to test without MP3 module

// ===== Pins (SAME AS MusicBox_003) =====
#define ENC_CLK 3      // MUST be interrupt pin
#define ENC_DT  4
#define ENC_SW  5
#define PAUSE_BTN 9
#define VOL_UP 8
#define VOL_DOWN 10

#define DF_RX 11
#define DF_TX 12

// ===== I2C LCD (16x2) =====
// Arduino Nano I2C pins: A4 (SDA), A5 (SCL)
#define LCD_ADDR 0x27
#define LCD_COLS 16
#define LCD_ROWS 2

SoftwareSerial dfSerial(DF_RX, DF_TX);
DFRobotDFPlayerMini dfPlayer;
LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);

// ===== NAVIGATION STATES =====
enum NavState {
  NAV_CATEGORY_SELECT,
  NAV_SONG_SELECT,
  NAV_PLAYING,
  NAV_PAUSED
};

NavState currentNavState = NAV_CATEGORY_SELECT;

// ===== CATEGORIES & SONGS CONFIGURATION =====
#define NUM_CATEGORIES 133
#define SONGS_PER_CATEGORY 10
#define TOTAL_SONGS (NUM_CATEGORIES * SONGS_PER_CATEGORY)

#include <avr/pgmspace.h>

// ===== SONG NAME DATA STRUCTURE =====
// Store song names as pointers to PROGMEM strings
// This is more memory efficient than a fixed 3D array

// Category names (133 entries, each is a PROGMEM string)
const char cat001[] PROGMEM = "001. Category 001";
const char cat002[] PROGMEM = "002. Category 002";
const char cat003[] PROGMEM = "003. Category 003";
// ... Add all 133 category names here

// Create an array of pointers to category names in PROGMEM
const char* const categoryNames[] PROGMEM = {
  cat001, cat002, cat003,
  // ... Add remaining 130 category name pointers
};

// Song names for each category
// Each category has 10 songs
// Example for Category 1:
const char s001_01[] PROGMEM = "01. Song 01";
const char s001_02[] PROGMEM = "02. Song 02";
const char s001_03[] PROGMEM = "03. Song 03";
const char s001_04[] PROGMEM = "04. Song 04";
const char s001_05[] PROGMEM = "05. Song 05";
const char s001_06[] PROGMEM = "06. Song 06";
const char s001_07[] PROGMEM = "07. Song 07";
const char s001_08[] PROGMEM = "08. Song 08";
const char s001_09[] PROGMEM = "09. Song 09";
const char s001_10[] PROGMEM = "10. Song 10";

// Create an array of pointers for each category's songs
const char* const songsCat001[] PROGMEM = {
  s001_01, s001_02, s001_03, s001_04, s001_05,
  s001_06, s001_07, s001_08, s001_09, s001_10
};

// ... Add similar blocks for all 133 categories

// Master array of song arrays (pointers to the song arrays)
const char* const* const songsByCategory[] PROGMEM = {
  songsCat001,
  // ... Add remaining 132 category song array pointers
};

// ===== VARIABLES =====
volatile int categoryNumber = 1;    // 1-133
volatile int songOption = 1;        // 1-11 (1-10 = songs, 11 = play all)
volatile bool encoderMoved = false;

bool isPlaying = false;
bool isPaused = false;
bool isPlayingAll = false;
int currentPlayingSong = 0;

int currentVolume = 20;

volatile unsigned long lastEncoderTime = 0;
unsigned long encoderPressTime = 0;
bool encoderPressed = false;
#define LONG_PRESS_DURATION 1500

unsigned long statusDisplayTime = 0;
bool showingStatus = false;

int currentPlayingTrack = 0;

// ===== INTERRUPT ENCODER =====
void readEncoderISR() {
  static unsigned long lastInterruptTime = 0;
  unsigned long now = millis();

  if (now - lastInterruptTime < 5) return;
  lastInterruptTime = now;

  bool clkState = digitalRead(ENC_CLK);
  bool dtState  = digitalRead(ENC_DT);

  if (clkState == dtState) {
    if (currentNavState == NAV_CATEGORY_SELECT) {
      categoryNumber++;
      if (categoryNumber > NUM_CATEGORIES) categoryNumber = 1;
    } else if (currentNavState == NAV_SONG_SELECT) {
      songOption++;
      if (songOption > 11) songOption = 1;
    }
  } else {
    if (currentNavState == NAV_CATEGORY_SELECT) {
      categoryNumber--;
      if (categoryNumber < 1) categoryNumber = NUM_CATEGORIES;
    } else if (currentNavState == NAV_SONG_SELECT) {
      songOption--;
      if (songOption < 1) songOption = 11;
    }
  }

  encoderMoved = true;
}

// ===== GET GLOBAL TRACK NUMBER =====
int getTrackNumber(int cat, int song) {
  return (cat - 1) * SONGS_PER_CATEGORY + song;
}

// ===== READ STRING FROM PROGMEM =====
void readProgmemString(PGM_P progmemStr, char* buffer, size_t bufsize) {
  strncpy_P(buffer, progmemStr, bufsize);
  buffer[bufsize - 1] = '\0';
}

// ===== GET CATEGORY NAME =====
void getCategoryName(int index, char* buffer, size_t bufsize) {
  PGM_P namePtr;
  memcpy_P(&namePtr, &categoryNames[index], sizeof(PGM_P));
  readProgmemString(namePtr, buffer, bufsize);
}

// ===== GET SONG NAME =====
void getSongName(int catIndex, int songIndex, char* buffer, size_t bufsize) {
  PGM_P* songArrayPtr;
  PGM_P songPtr;
  
  // Get pointer to the song array for this category
  memcpy_P(&songArrayPtr, &songsByCategory[catIndex], sizeof(PGM_P*));
  // Get pointer to the specific song
  memcpy_P(&songPtr, &songArrayPtr[songIndex], sizeof(PGM_P));
  // Read the song name
  readProgmemString(songPtr, buffer, bufsize);
}

// ===== DISPLAY CATEGORY SELECTION =====
void displayCategorySelect() {
  char buf[17];
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Select Category");
  lcd.setCursor(0, 1);
  getCategoryName(categoryNumber - 1, buf, 17);
  lcd.print(buf);
}

// ===== DISPLAY SONG SELECTION =====
void displaySongSelect() {
  char buf[17];
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Cat: ");
  lcd.print(categoryNumber);
  if (songOption <= 10) {
    lcd.setCursor(0, 1);
    getSongName(categoryNumber - 1, songOption - 1, buf, 17);
    lcd.print(buf);
  } else {
    lcd.setCursor(0, 1);
    lcd.print("11.Play All 10");
  }
}

// ===== DISPLAY PLAYING STATUS =====
void displayPlaying() {
  lcd.clear();
  lcd.setCursor(0, 0);
  if (isPlayingAll) {
    lcd.print(">Playing All: ");
    lcd.print(currentPlayingSong);
    lcd.print("/10");
  } else {
    lcd.print(">Playing: ");
    lcd.print(songOption);
  }
  lcd.setCursor(0, 1);
  lcd.print("Cat: ");
  lcd.print(categoryNumber);
}

// ===== DISPLAY PAUSE STATUS =====
void displayPaused() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("> PAUSED         ");
  lcd.setCursor(0, 1);
  lcd.print("Press PB to play ");
}

// ===== DISPLAY VOLUME =====
void displayVolume(const char* action) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Volume: ");
  lcd.print(currentVolume);
  lcd.setCursor(0, 1);
  lcd.print(action);
}

// ===== PLAY SINGLE SONG =====
void playSong(int cat, int song) {
  int track = getTrackNumber(cat, song);
  if (!TEST_MODE) {
    dfPlayer.stop();
    delay(100);
    dfPlayer.play(track);
  }
  isPlaying = true;
  isPaused = false;
  isPlayingAll = false;
  currentPlayingSong = song;
  currentPlayingTrack = track;
  displayPlaying();
  statusDisplayTime = millis();
  showingStatus = true;
}

// ===== PLAY ALL SONGS IN CATEGORY =====
void playAllInCategory(int cat) {
  playSong(cat, 1);
  isPlayingAll = true;
  currentPlayingSong = 1;
}

// ===== HANDLE ENCODER BUTTON PRESS =====
void handleEncoderPress() {
  if (currentNavState == NAV_CATEGORY_SELECT) {
    songOption = 1;
    currentNavState = NAV_SONG_SELECT;
    displaySongSelect();
  } else if (currentNavState == NAV_SONG_SELECT) {
    if (songOption <= 10) {
      playSong(categoryNumber, songOption);
      currentNavState = NAV_PLAYING;
    } else {
      playAllInCategory(categoryNumber);
      currentNavState = NAV_PLAYING;
    }
  }
}

// ===== HANDLE LONG PRESS =====
void handleLongPress() {
  if (currentNavState == NAV_SONG_SELECT) {
    currentNavState = NAV_CATEGORY_SELECT;
    displayCategorySelect();
  }
}

// ===== READ ENCODER BUTTON =====
void readEncoderButton() {
  if (digitalRead(ENC_SW) == LOW) {
    if (!encoderPressed) {
      encoderPressed = true;
      encoderPressTime = millis();
    } else {
      if (millis() - encoderPressTime >= LONG_PRESS_DURATION) {
        handleLongPress();
        encoderPressed = false;
        while (digitalRead(ENC_SW) == LOW);
        encoderPressed = false;
        return;
      }
    }
  } else {
    if (encoderPressed) {
      if (millis() - encoderPressTime < LONG_PRESS_DURATION) {
        handleEncoderPress();
      }
      encoderPressed = false;
    }
  }
}

// ===== PAUSE BUTTON =====
void readPauseButton() {
  if (digitalRead(PAUSE_BTN) == LOW && isPlaying) {
    delay(200);

    if (!isPaused) {
      if (!TEST_MODE) dfPlayer.pause();
      displayPaused();
      isPaused = true;
      currentNavState = NAV_PAUSED;
    } else {
      if (!TEST_MODE) dfPlayer.start();
      displayPlaying();
      isPaused = false;
      currentNavState = NAV_PLAYING;
    }

    statusDisplayTime = millis();
    showingStatus = true;
  }
}

// ===== VOLUME UP =====
void readVolumeUpButton() {
  if (digitalRead(VOL_UP) == LOW) {
    delay(200);

    if (currentVolume < 30) {
      currentVolume++;
      if (!TEST_MODE) dfPlayer.volume(currentVolume);
      displayVolume("Increased");
    }

    statusDisplayTime = millis();
    showingStatus = true;

    while (digitalRead(VOL_UP) == LOW);
  }
}

// ===== VOLUME DOWN =====
void readVolumeDownButton() {
  if (digitalRead(VOL_DOWN) == LOW) {
    delay(200);

    if (currentVolume > 0) {
      currentVolume--;
      if (!TEST_MODE) dfPlayer.volume(currentVolume);
      displayVolume("Decreased");
    }

    statusDisplayTime = millis();
    showingStatus = true;

    while (digitalRead(VOL_DOWN) == LOW);
  }
}

// ===== AUTO RETURN TO PREVIOUS DISPLAY =====
void autoReturnDisplay() {
  if (isPaused) return;

  if (isPlaying && showingStatus && millis() - statusDisplayTime > 5000) {
    if (currentNavState == NAV_PLAYING) {
      displayPlaying();
    }
    showingStatus = false;
  }
}

// ===== CHECK FOR TRACK COMPLETION =====
void checkTrackCompletion() {
  if (isPlaying && !isPaused && isPlayingAll) {
    if (dfPlayer.available()) {
      uint8_t type = dfPlayer.readType();
      
      if (type == DFPlayerPlayFinished) {
        currentPlayingSong++;
        
        if (currentPlayingSong > SONGS_PER_CATEGORY) {
          isPlaying = false;
          isPlayingAll = false;
          currentNavState = NAV_SONG_SELECT;
          songOption = 11;
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Category Done!");
          lcd.setCursor(0, 1);
          lcd.print("Cat: ");
          lcd.print(categoryNumber);
          return;
        }
        
        int track = getTrackNumber(categoryNumber, currentPlayingSong);
        if (!TEST_MODE) {
          dfPlayer.play(track);
        }
        currentPlayingTrack = track;
        displayPlaying();
        
        Serial.print("Playing: Cat ");
        Serial.print(categoryNumber);
        Serial.print(", Song ");
        Serial.println(currentPlayingSong);
      }
    }
  }
}

// ===== SETUP =====
void setup() {
  Serial.begin(9600);

  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);
  pinMode(PAUSE_BTN, INPUT_PULLUP);
  pinMode(VOL_UP, INPUT_PULLUP);
  pinMode(VOL_DOWN, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(ENC_CLK), readEncoderISR, FALLING);

  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Music Box v3.0");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(1000);

  displayCategorySelect();

  if (!TEST_MODE) {
    dfSerial.begin(9600);
    if (dfPlayer.begin(dfSerial)) {
      dfPlayer.volume(currentVolume);
    }
  }

  Serial.println("===== MUSIC PLAYER STARTED =====");
  Serial.print("Categories: ");
  Serial.println(NUM_CATEGORIES);
  Serial.print("Total Songs: ");
  Serial.println(TOTAL_SONGS);
}

// ===== LOOP =====
void loop() {
  readEncoderButton();
  readPauseButton();
  readVolumeUpButton();
  readVolumeDownButton();

  if (encoderMoved) {
    encoderMoved = false;
    if (currentNavState == NAV_CATEGORY_SELECT) {
      displayCategorySelect();
    } else if (currentNavState == NAV_SONG_SELECT) {
      displaySongSelect();
    }
  }

  autoReturnDisplay();
  checkTrackCompletion();
}