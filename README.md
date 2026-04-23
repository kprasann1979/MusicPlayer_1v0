# 🎵 Arduino Music Box Project - Category Edition

An advanced Arduino music box project featuring a 16x2 LCD display, rotary encoder navigation, and support for 133 categories with 10 songs each (1330 total songs). Perfect for creating a comprehensive music library with organized categories!

## 📋 What This Project Does

This music box allows you to:
- **Browse 133 categories** using a rotary encoder
- **Select from 10 songs** within each category
- **Play all songs** in a category sequentially with "Play All" mode
- **View song/category names** on a 16x2 LCD display
- **Control volume** with dedicated buttons
- **Play and pause music** with a pause button
- **Navigate easily** with intuitive controls
- **Play MP3 files** using a DFPlayer Mini module

## 🛠️ What You'll Need

### Hardware Components
| Component | Quantity | Purpose |
|-----------|----------|---------|
| Arduino Nano (ATmega328P) | 1 | The brain of the project |
| DFPlayer Mini MP3 Module | 1 | Plays MP3 files |
| MicroSD Card (with MP3 files) | 1 | Stores your music (1330 tracks) |
| Rotary Encoder (with button) | 1 | Category/song selection |
| Push Button | 1 | Pause/Resume control |
| 16x2 LCD Display with I2C Module | 1 | Shows categories and song names |
| Volume Up Button | 1 | Increase volume |
| Volume Down Button | 1 | Decrease volume |
| Jumper Wires | Many | Connect everything |
| Breadboard | 1 | For prototyping |
| Speaker (3W, 4Ω) | 1 | For audio output |

### Software
- **PlatformIO** (or Arduino IDE)
- **Arduino Core** for ATmega328P
- **Libraries** (automatically installed by PlatformIO):
  - `DFRobotDFPlayerMini` - Controls the MP3 player
  - `SoftwareSerial` - Creates a serial connection for the DFPlayer
  - `LiquidCrystal_I2C` - Controls the LCD display
  - `Wire` - I2C communication for LCD

## 🔌 Wiring Diagram

### Arduino Nano Pin Connections

| Component | Arduino Pin | Notes |
|-----------|-------------|-------|
| Rotary Encoder CLK | Digital Pin 3 | Interrupt pin for rotation |
| Rotary Encoder DT | Digital Pin 4 | Direction detection |
| Rotary Encoder SW | Digital Pin 5 | Button (select/enter) |
| Pause Button | Digital Pin 9 | Play/Pause control |
| Volume Up Button | Digital Pin 8 | Increase volume |
| Volume Down Button | Digital Pin 10 | Decrease volume |
| DFPlayer TX | Digital Pin 11 | Software Serial RX |
| DFPlayer RX | Digital Pin 12 | Software Serial TX |
| LCD SDA | Analog Pin A4 | I2C Data |
| LCD SCL | Analog Pin A5 | I2C Clock |
| DFPlayer VCC | 5V | Power |
| DFPlayer GND | GND | Ground |
| DFPlayer SPK1/SPK2 | Speaker | Audio output |
| All Buttons | GND | One terminal to ground |

### Important Notes
- All buttons use internal pull-up resistors (INPUT_PULLUP)
- LCD I2C address is typically 0x27 (can be changed to 0x3F in code)
- Rotary encoder button is used for selection and long-press for back navigation

## 📁 Setting Up the SD Card

1. **Format your MicroSD card** as FAT32
2. **Create a folder** named `mp3` in the root directory
3. **Name your MP3 files** with 4-digit numbers in order:
   - `0001.mp3` to `0010.mp3` - Category 1, Songs 1-10
   - `0011.mp3` to `0020.mp3` - Category 2, Songs 1-10
   - `0021.mp3` to `0030.mp3` - Category 3, Songs 1-10
   - ... and so on up to `1330.mp3`
4. **Insert the SD card** into the DFPlayer module

## 📝 Configuring Categories and Songs

The project uses a memory-efficient structure to store category and song names. You need to customize the names in `src/main.cpp`:

### Step 1: Define Category Names
```cpp
// Category names (133 entries)
const char cat001[] PROGMEM = "001. Category 001";
const char cat002[] PROGMEM = "002. Category 002";
// ... add all 133 categories
```

### Step 2: Define Song Names for Each Category
```cpp
// Category 1 songs
const char s001_01[] PROGMEM = "01. Song 01";
const char s001_02[] PROGMEM = "02. Song 02";
// ... up to s001_10

// Category 2 songs
const char s002_01[] PROGMEM = "01. Song 01";
// ... etc.
```

### Step 3: Update the Pointer Arrays
```cpp
// Category name pointers
const char* const categoryNames[] PROGMEM = {
  cat001, cat002, cat003, // ... all 133
};

// Song arrays for each category
const char* const songsCat001[] PROGMEM = {
  s001_01, s001_02, // ... all 10 songs
};

// Master array
const char* const* const songsByCategory[] PROGMEM = {
  songsCat001, songsCat002, // ... all 133
};
```

## 🚀 How to Use

### Building and Uploading
1. **Connect your Arduino Nano** to your computer via USB
2. **Open the project** in PlatformIO
3. **Click "Build and Upload"**
4. **Check Serial Monitor** (9600 baud) for "DFPlayer ready"

### Operating the Music Box

#### Main Menu (Category Selection)
- **Turn encoder** to browse through 133 categories
- **Press encoder** to enter a category and see songs

#### Song Selection Menu
- **Turn encoder** to browse songs 1-10, plus "11. Play All"
- **Press encoder** on a song (1-10) to play that single song
- **Press encoder** on option 11 to play all 10 songs in sequence
- **Long press encoder** (1.5 seconds) to return to category menu

#### During Playback
- **Press Pause button** to pause/resume playback
- **Volume Up button** to increase volume (0-30)
- **Volume Down button** to decrease volume
- When "Play All" mode finishes all 10 songs, it returns to song selection

#### Display Behavior
- **Line 1**: Menu title or current status
- **Line 2**: Category/song name or current action
- Display auto-returns to main view after 5 seconds of inactivity

## 💡 How It Works

### Navigation States
1. **NAV_CATEGORY_SELECT**: Browse categories with encoder
2. **NAV_SONG_SELECT**: Browse songs within selected category
3. **NAV_PLAYING**: Currently playing music
4. **NAV_PAUSED**: Music is paused

### Memory Optimization
- All text strings stored in **PROGMEM** (flash memory) to save RAM
- Uses pointer-based structure for efficient memory usage
- Total memory usage: ~34% Flash, ~44% RAM (with placeholder data)

### Track Number Calculation
The code converts category and song numbers to global track numbers:
```
Track = (Category - 1) × 10 + Song
```
For example: Category 5, Song 3 = Track 43

## 🔧 Troubleshooting

### LCD Not Displaying
- Check I2C connections (A4 = SDA, A5 = SCL)
- Verify LCD I2C address (try 0x3F if 0x27 doesn't work)
- Ensure LCD has power (VCC and GND)

### DFPlayer Not Detected
- Check TX/RX connections (crossed: TX→RX, RX→TX)
- Ensure SD card is properly formatted and inserted
- Verify DFPlayer has power (5V and GND)

### Encoder Not Working
- Verify CLK pin is connected to interrupt-capable pin (pin 3)
- Check DT and CLK connections
- Ensure encoder button (SW) is connected to pin 5

### No Sound
- Check speaker connections (SPK1 and SPK2)
- Ensure MP3 files are correctly named (0001.mp3 to 1330.mp3)
- Verify volume is set appropriately (default: 20/30)

### Songs Playing in Wrong Order
- Verify MP3 files are named correctly (0001.mp3 to 1330.mp3)
- Check that files are in the `mp3` folder on the SD card
- Ensure category and song arrays are properly configured

## 📊 Memory Usage

| Resource | Used | Available | Percentage |
|----------|------|-----------|------------|
| Flash | ~10.4 KB | 30.7 KB | 34% |
| RAM | ~0.9 KB | 2.0 KB | 44% |

*Note: Actual usage will increase slightly when all 133 categories with song names are added.*

## 🎯 Possible Enhancements

- Add **SD card storage** for song names instead of hardcoding
- Implement **shuffle mode** for random playback
- Add **repeat mode** options (repeat one, repeat all, repeat category)
- Include **sleep timer** functionality
- Add **favorite/bookmark** feature for quick access
- Implement **search functionality** for categories/songs
- Add **Bluetooth connectivity** for wireless control
- Create a **web interface** for remote management

## 📄 License

This project is open source and free to use for personal and educational purposes.

## 🙏 Credits

- **DFRobot** for the DFPlayer Mini library
- **marcoschwartz** for the LiquidCrystal_I2C library
- **Arduino community** for endless inspiration
- **You** for building this awesome project!

---

**Happy Coding! 🚀**

*If you have any questions or suggestions, feel free to open an issue or contribute to this project.*