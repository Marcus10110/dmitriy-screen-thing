#include <Arduino.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SharpMem.h>

#include <SSD1311.h>
#include "Wire.h"

constexpr uint8_t nice_screen_width = 160; // OLED display width, in pixels
constexpr uint8_t nice_screen_height = 68; // OLED display height, in pixels

constexpr int8_t nice_mosi_pin = 18;
constexpr int8_t nice_clk_pin = 5;
constexpr int8_t nice_cs_pin = 21;

Adafruit_SharpMem nice_display(nice_clk_pin, nice_mosi_pin, nice_cs_pin, nice_screen_width, nice_screen_height);

#define BLACK 0
#define WHITE 1

SSD1311 lcd;
constexpr uint8_t lcd_reset_pin = 14;

void Initial_SSD1311();
void WriteString(uint8_t col, uint8_t row, const char *str);
void Clear();

void setup()
{
  Serial.begin(9600);
  Serial.println("hello world");

  Wire.begin();
  if (Wire.setClock(100000))
  { // Set to 100 kHz
    Serial.println("I2C clock set to 100 kHz successfully");
  }
  else
  {
    Serial.println("Failed to set I2C clock frequency");
  }

  digitalWrite(lcd_reset_pin, HIGH);
  pinMode(lcd_reset_pin, OUTPUT);
  delay(10);
  digitalWrite(lcd_reset_pin, LOW);
  delay(10);
  digitalWrite(lcd_reset_pin, HIGH);
  delay(50);

  // lcd.powerMode(SSD1311_LCD_OFF);
  // lcd.powerMode(SSD1311_LCD_ON);
  // lcd.sendString("Test123", 0, 0);

  // lcd.powerMode(SSD1311_LCD_OFF);
  // lcd.display_shift = true;
  // lcd.cursor_blinking = false;
  // lcd.cursor_direction = SSD1311_DIRECTION_RIGHT;
  // lcd.BDC = true;
  // lcd.BDS = true;
  // lcd.setEntryMode();
  // lcd.powerMode(SSD1311_LCD_ON);
  // lcd.clear();
  // lcd.sendString("test123", 0, 0);
  Initial_SSD1311();

  Serial.println("done with LCD");
  // return;
  // lcd.sendString("hello", 5, 1);

  nice_display.begin();
  nice_display.clearDisplay();
  nice_display.setTextColor(BLACK);
  nice_display.setCursor(0, 0);
  nice_display.print("Hello, world!");
  nice_display.setCursor(0, 16);
  nice_display.setTextSize(3);
  nice_display.print("Nice!");
  nice_display.fillCircle(130, 30, 20, BLACK);
  nice_display.refresh();
  delay(2000);
}

uint8_t offset = 0;

void loop()
{

  const char *msg = "Hello, world!";
  const uint8_t msg_len = strlen(msg);

  Clear();
  WriteString(0 + offset, 0, msg);
  WriteString(5, 1, "Dmitry's Ma\230\210Ha");
  // Машина
  // ш 0b10011000
  // и 0b10001000
  offset++;
  if (offset > (20 - msg_len))
    offset = 0;

  delay(500);
}

void WriteCmd(uint8_t cmd)
{
  Wire.beginTransmission(0x3C); // transmit to device #0x3C (SSD1311)
  Wire.write(SSD1311_CMD_MODE); // command mode
  Wire.write(cmd);              // sends one byte
  Wire.endTransmission();       // stop transmitting
}

void WriteData(uint8_t data)
{
  Wire.beginTransmission(0x3C);  // transmit to device #0x3C (SSD1311)
  Wire.write(SSD1311_DATA_MODE); // data mode
  Wire.write(data);              // sends one byte
  Wire.endTransmission();        // stop transmitting
}

uint8_t ReadData(uint8_t *buffer, uint8_t length)
{
  Wire.requestFrom(0x3C, length); // request 6 bytes from slave device #0x3C

  uint8_t i = 0;
  while (Wire.available()) // slave may send less than requested
  {
    buffer[i] = Wire.read(); // receive a byte as character
    i++;
    if (i >= length)
      break;
  }
  return i; // return number of bytes read
}

void WriteString(uint8_t col, uint8_t row, const char *str)
{
  uint8_t row_offsets[] = {0x00, 0x40};
  uint8_t address = col + row_offsets[row];
  address = address & B01111111; // remove top bit
  WriteCmd(0x80 | address);

  while (*str)
  {
    WriteData(*str);
    str++;
  }
}

void Clear()
{
  WriteCmd(0x01); // Clear display
  WriteCmd(0x02); // Return home
}

void Initial_SSD1311()
{

  delay(10);
  digitalWrite(lcd_reset_pin, LOW);
  delay(10);
  digitalWrite(lcd_reset_pin, HIGH);
  delay(50);

  WriteCmd(0x08); //Display off
  WriteCmd(0x2A); //Function Set
  //RE =1,SD=0,IS = 0
  WriteCmd(0x71);  //Function Selection A
  WriteData(0x00); //Internal VDD Regulator OFF for Low Voltage I/O Application
  WriteCmd(0x72);  //Function Selection B
  WriteData(0x04); //Select Font table
  WriteCmd(0x79);  //OLED characterization ON
  //RE =1,SD=1,IS = 0
  WriteCmd(0x81); //Set Contrast
  WriteCmd(0xFF); //5F originally
  WriteCmd(0xD5); //Set display clock divide Ratio
  WriteCmd(0x70); //105Hz 0x61
  WriteCmd(0xD9); //Set phase Length
  WriteCmd(0x78);
  WriteCmd(0xDA); //Set SEG pin Hardware Config.
  WriteCmd(0x10); //Default value
  WriteCmd(0xDB); //Set VcomH Deselect Level
  WriteCmd(0x40); // originally 40, I'm setting 20 (POR default)
  WriteCmd(0xDC); // Function Selection C
  WriteCmd(0x03); // Internal VSL, GPIO high.
  delay(10);
  WriteCmd(0x78); //OLED characterization OFF
  //RE = 1 ,SD=0,IS = 0
  WriteCmd(0x06); // scan direction, BDC = "1": COM0 -> COM31, BDS = "0": SEG99 -> SEG0,
  WriteCmd(0x08); //Extended Function Set FW=0,B/W=0,NW=0
  //1-line or 2-line display mode
  WriteCmd(0x28); //Function Set //Extended command Set ending
  //RE = 0,SD=0,IS = 0
  WriteCmd(0x01); //clear display
  WriteCmd(0x02); //Return home
  WriteCmd(0x06); //entry mode Set
  WriteCmd(0x0C); //display on
  WriteCmd(0x0C); //display on
  WriteCmd(0x02); //Return home

  WriteCmd(0x02); //Return home

  WriteString(0, 0, "Hello, world!");
}