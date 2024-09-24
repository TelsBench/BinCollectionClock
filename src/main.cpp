#include <Arduino.h>
#include <TFT_eSPI.h>
#include <SPI.h>
#include "BinContainer.h"




TFT_eSPI tft = TFT_eSPI();  

//DEFINES
#define GREEN 0xFF90
#define TFT_GREY 0xb0b3be
#define numBins  3




void setup(void) {
  tft.init();
  tft.setRotation(3);
  Serial.begin(115200); // For debug
  tft.fillScreen(TFT_LIGHTGREY);

  
}


void loop() {

   enum BinType binType;


  BinContainer AllBins[numBins];
  AllBins[0] =  BinContainer(30,10,40,60,  0 ,TFT_BLACK,"House");
  AllBins[1] =  BinContainer(100,10,40,60, 0,TFT_GREEN,"Gardn");
  AllBins[2] =  BinContainer(170,10,40,60, 0,TFT_RED,"Recyc");


  for( int i = 0; i< 3;i++)
  {

       AllBins[i].Draw(tft);

  }  

  //  BinContainer binContainer4(240,10,40,60, 3,TFT_YELLOW,"Food");

  //  binContainer.DrawWheelie(tft);
  //  binContainer2.DrawWheelie(tft);
  //  binContainer3.DrawWheelie(tft);
  //  binContainer4.DrawWheelie(tft);









  while(1){};
}