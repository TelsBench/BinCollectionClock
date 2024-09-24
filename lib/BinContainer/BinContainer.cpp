#include "BinContainer.h"

BinContainer::BinContainer()
{

  Serial.println("DefaultContstructor");

};

BinContainer::BinContainer( uint16_t x, uint16_t y,uint16_t width, uint16_t height, uint16_t binType , uint16_t color, String caption){

    this->x = x;
    this->y = y;
    this->binType = binType;
    this->width = width;
    this->height = height;
    this->fillColor = color;
    this->caption = caption;

    Serial.println("Initialise Contstructor");
    Serial.println(x);
    Serial.print(":");
    Serial.print(",");
    Serial.println(y);
    Serial.print(":");
    Serial.print(",");
    Serial.println("CAPTION");
    Serial.print(":");
    Serial.print(caption);


}

void BinContainer::SetCollectionStartFrequency(uint16_t startYear,uint16_t startMonth,uint16_t StartMonthDay,uint16_t everyNWeeks)
{
   this->startYear     =startYear;                //IE 2024
   this->startMonth    =this->startMonth;         //IE 1 ( Jan )
   this->StartMonthDay =this->StartMonthDay;      //IE 23 ( 23rd of the startMonth )
   this->everyNWeeks   =this->everyNWeeks;        //IE 1 or 2 or 3
}

void BinContainer::Draw(TFT_eSPI tft)
{

     Serial.print(" BIN Type :");  Serial.println(this->binType);
   switch(this->binType)
   {

   

      //Select Bin To Draw
      case 0:DrawWheelie(tft);
      break;
      case 1:DrawHandledBag(tft);
      break;
      case 2:DrawPaperBag(tft);
      break;
      case 3:
      DrawFoodBin(tft);
      break;
       
      default:
      break;

   }
}


void BinContainer::DrawWheelie(TFT_eSPI tft)
{
   
  //Wheelie Bin
   tft.fillRect(x,y,width,height,fillColor);
   uint16_t wheelWidth = 0.15 * width;
   uint16_t wheelHeight = .25 * height;
   //Draw Left Wheel
   uint16_t wheelX1 = x-wheelWidth + -1;
   uint16_t wheelY1 = y+height-wheelHeight;
   tft.fillRect(wheelX1,wheelY1,wheelWidth,wheelHeight,TFT_BLACK);

   //Right Wheel
   wheelX1 = x+width +1;
   wheelY1 = y+height-wheelHeight;
   tft.fillRect(wheelX1,wheelY1,wheelWidth,wheelHeight,TFT_BLACK);

   //Draw Lid
   uint16_t lidY = y + 0.1 * height;
   tft.fillRect(x,lidY,width,3,TFT_DARKGREY);

   //Draw Caption
   uint16_t capX, capY;
   capX = x + ( width/2) ; capY=y+height+10;
   tft.setTextSize(2);
   tft.setTextColor(TFT_RED);
   tft.setTextFont(3);
   tft.drawCentreString(caption,capX,capY,1);

}

bool BinContainer::IsCollectedThisWeek(uint16_t year,uint16_t month , uint16_t uint16_tday)
{

  bool returnValue = false;


   return returnValue;

}
 
 void BinContainer::DrawHandledBag(TFT_eSPI tft)
 {


 }
 void BinContainer::DrawPaperBag(TFT_eSPI tft)
 {


 }
 void BinContainer::DrawFoodBin(TFT_eSPI tft)
 {


 }