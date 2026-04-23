# 🎵 Arduino Music Box Project

A simple and fun Arduino project that lets you create a music box with a rotary switch to select songs and a play/pause button. Perfect for beginners who want to learn about Arduino, sensors, and audio playback!

## 📋 What This Project Does

This music box allows you to:
- **Select from 10 different songs** using a rotary switch (like an old radio dial)
- **Play and pause music** with a push button
- **See the status** with an LED (ON when paused, OFF when playing)
- **Play MP3 files** using a DFPlayer Mini module

## 🛠️ What You'll Need

### Hardware Components
| Component | Quantity | Purpose |
|-----------|----------|---------|
| Arduino Nano (ATmega328P) | 1 | The brain of the project |
| DFPlayer Mini MP3 Module | 1 | Plays MP3 files |
| MicroSD Card (with MP3 files) | 1 | Stores your music |
| 10-Position Rotary Switch | 1 | Selects which song to play |
| Push Button | 1 | Play/Pause control |
| LED | 1 | Shows play/pause status |
| Resistor (220Ω) | 1 | For the LED |
| Jumper Wires | Many | Connect everything |
| Breadboard | 1 | For prototyping |
| Speaker (3W, 4Ω) | 1 | For audio output |

### Software
- **PlatformIO** (or Arduino IDE)
- **Arduino Core** for ATmega328P
- **Libraries** (automatically installed by PlatformIO):
  - `DFRobotDFPlayerMini` - Controls the MP3 player
  - `SoftwareSerial` - Creates a serial connection for the DFPlayer

## 🔌 Wiring Diagram

### Arduino Nano Pin Connections

| Component | Arduino Pin | Notes |
|-----------|-------------|-------|
| Rotary Switch (10 positions) | Digital Pins 2-11 | Each position connects to a different pin |
| Push Button | Analog Pin A0 | For play/pause control |
| LED (+ resistor) | Analog Pin A1 | Status indicator |
| DFPlayer TX | Digital Pin 10 | Software Serial RX |
| DFPlayer RX | Digital Pin 9 | Software Serial TX |
| DFPlayer VCC | 5V | Power |
| DFPlayer GND | GND | Ground |
| DFPlayer SPK1/SPK2 | Speaker | Audio output |

### Rotary Switch Wiring
- Common terminal → GND
- Each of the 10 positions → Arduino pins 2, 3, 4, 5, 6, 7, 8, 9, 10, 11

### Push Button Wiring
- One terminal → A0 pin
- Other terminal → GND
- (Internal pull-up resistor is used)

### LED Wiring
- Long leg (anode) → A1 pin through 220Ω resistor
- Short leg (cathode) → GND

## 📁 Setting Up the SD Card

1. **Format your MicroSD card** as FAT32
2. **Create a folder** named `mp3` in the root directory
3. **Name your MP3 files** with 4-digit numbers:
   - `0001.mp3` - Song 1 (rotary switch position 1)
   - `0002.mp3` - Song 2 (rotary switch position 2)
   - ... up to `0010.mp3` - Song 10
4. **Insert the SD card** into the DFPlayer module

## 🚀 How to Use

### Building and Uploading
1. **Connect your Arduino Nano** to your computer via USB
2. **Open the project** in PlatformIO (or Arduino IDE)
3. **Click "Build and Upload"** (or the upload button)
4. **Wait for completion** - you should see "DFPlayer ready" in the serial monitor

### Operating the Music Box
1. **Turn the rotary switch** to select a song (positions 1-10)
2. **The song will start playing automatically**
3. **Press the button** to pause the music (LED turns ON)
4. **Press the button again** to resume (LED turns OFF)
5. **Turn the rotary switch** to a different position to play another song

## 💡 How It Works

### Code Explanation (Simplified)

```cpp
// The code checks 10 switches connected to pins 2-11
// When you turn the rotary switch, it connects one pin to ground
// The code detects which pin is LOW and plays the corresponding track

// The button on A0 toggles between play and pause
// An LED on A1 shows the status (ON = paused, OFF = playing)
```

### Key Features
- **Active LOW switches**: When a switch is pressed/selected, it connects to GND (reads as LOW)
- **Debouncing**: The code handles button presses cleanly
- **Auto-stop**: When you select a new track, the previous one stops automatically
- **Serial monitoring**: Debug messages are sent to the serial monitor

## 🔧 Troubleshooting

### DFPlayer Not Detected
- Check all wiring connections
- Ensure the SD card is properly formatted and inserted
- Verify the DFPlayer has power (5V and GND)
- Try a different DFPlayer module

### No Sound
- Check speaker connections (SPK1 and SPK2)
- Ensure MP3 files are correctly named and in the `mp3` folder
- Verify volume is set (code sets it to 25 out of 30)
- Check if the speaker is working

### Rotary Switch Not Working
- Verify all 10 positions are connected to the correct Arduino pins
- Check that the common terminal is connected to GND
- Test each position with a multimeter

### Button Not Working
- Check wiring (should be between A0 and GND)
- Ensure the internal pull-up resistor is enabled (it is in the code)

## 📝 Notes for Beginners

### What is a Rotary Switch?
A rotary switch is like a dial that can connect to different positions. In this project, we use a 10-position switch where each position corresponds to a different song.

### What is a DFPlayer Mini?
The DFPlayer Mini is a small, cheap MP3 player module that can play files from an SD card. It communicates with the Arduino using serial communication.

### Why SoftwareSerial?
The Arduino Nano has one hardware serial port (used for USB communication). We use `SoftwareSerial` to create a second serial port for talking to the DFPlayer without interfering with the USB connection.

### Pull-up Resistors
The code uses `INPUT_PULLUP` which enables internal resistors that keep the pins HIGH when not connected. When a switch is pressed, it connects the pin to GND, making it read LOW.

## 🎯 Possible Enhancements

Once you've mastered this project, try these modifications:
- Add more songs by using a different switch or encoder
- Add volume control with a potentiometer
- Display the current song on an LCD screen
- Add RGB LEDs for visual effects
- Create a playlist feature
- Add next/previous track buttons

## 📄 License

This project is open source and free to use for personal and educational purposes.

## 🙏 Credits

- **DFRobot** for the DFPlayer Mini library
- **Arduino community** for endless inspiration
- **You** for building this awesome project!

---

**Happy Coding! 🚀**

*If you have any questions or suggestions, feel free to open an issue or contribute to this project.*