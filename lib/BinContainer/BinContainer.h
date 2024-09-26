#include <Arduino.h>
#include <TFT_eSPI.h>

enum BinType { Wheelie =0, HandledBag=1, PaperBag=2, FoodBin=3  };

class BinContainer
{

private:
uint16_t x;
uint16_t y;
uint16_t width;
uint16_t height;
uint16_t binType;
uint16_t fillColor;
String  caption;
String  dayString;

uint16_t startYear;                //IE 2024
uint16_t startMonth;               //IE 1 ( Jan )
uint16_t StartMonthDay;            //IE 23 ( 23rd of the startMonth )
uint16_t everyNWeeks;              //IE 1 or 2 or 3




public: // These variables contain when this bin started and, the frequency of collection

 BinContainer();

 BinContainer( uint16_t x, uint16_t y,uint16_t width, uint16_t height, uint16_t, uint16_t color, String caption );
 
 void SetCollectionStartFrequency(uint16_t startYear,uint16_t startMonth,uint16_t StartMonthDay,uint16_t everyNWeeks);
 bool IsCollectedThisWeek(uint16_t year, uint16_t month,uint16_t day);

 void Draw(TFT_eSPI tft);
 void DrawWheelie(TFT_eSPI tft);
 void DrawHandledBag(TFT_eSPI tft);
 void DrawPaperBag(TFT_eSPI tft);
 void DrawFoodBin(TFT_eSPI tft);
 String GetDayString();

   
    
};