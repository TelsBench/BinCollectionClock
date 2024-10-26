#include <Arduino.h>
#include <TFT_eSPI.h>
#include "MyHelpers.h"
#include <time.h>
#include <TimeLib.h>
#include <NTPClient.h>

enum BinType { Wheelie =0, HandledBag=1, PaperBag=2, FoodBin=3  };

class BinContainer
{

private:
MyHelpers myHelpers;
uint16_t x;
uint16_t y;
uint16_t width;
uint16_t height;
uint16_t binType;
uint16_t fillColor;
String  caption;
String  dayString;
NTPClient timeClient;
uint8_t collectionFrequencyInWeeks=1;

time_t startCollectionDate;    
const char* weekdayNames[7] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};

public: 
 BinContainer(NTPClient timeClient) : timeClient(timeClient){ this->timeClient = timeClient;};
 void Init( uint16_t x, uint16_t y,uint16_t width, uint16_t height, uint16_t binType, uint16_t color, String caption);

 time_t tmConvert_t(int YYYY, byte MM, byte DD, byte hh, byte mm, byte ss);

 bool leapyear(int year);
 time_t SetCollectionStartFrequency(time_t expectedStart_tm,uint16_t everyNWeeks, time_t  local_tm);
 void SetExplicitCollectionDate(time_t value);
 long GetNextValidCollectionDate(time_t expectedStart_tm,uint16_t everyNWeeks, time_t  local_tm);
 time_t GetCurrentCollectionDate();
 static time_t getThisSunday(time_t localTime_t);
 String getWeekday(time_t posixTime);
 
 void Draw(TFT_eSPI tft);
 void DrawWheelie(TFT_eSPI tft);
 void DrawHandledBag(TFT_eSPI tft);
 void DrawPaperBag(TFT_eSPI tft);
 void DrawFoodBin(TFT_eSPI tft);

 
};