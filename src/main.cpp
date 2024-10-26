#include <Arduino.h>
#include <TFT_eSPI.h>
#include <SPI.h>    
#include <WiFi.h>       
#include <NTPClient.h>
#include <WiFiUdp.h> 
#include "BinContainer.h"
#include "MyHelpers.h"
#include <TimeLib.h>
#include <time.h>
/////////////////
#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <math.h>


#define LEAP_YEAR(Y)     ( ((1970+(Y))>0) && !((1970+(Y))%4) && ( ((1970+(Y))%100) || !((1970+(Y))%400) ) )

//Display
TFT_eSPI tft = TFT_eSPI();  

//Others
MyHelpers myHelpers;



#define Keys_SSID  "BTHub6-6GWX"
#define Keys_SSID_PASSWORD   "KadLn3rJwX6r"
#define Keys_NTP_SERVER1  "europe.pool.ntp.org"    
#define Keys_NTP_INTERVAL_MILLIS  86400000        
#define Keys_TIMEZONE_OFFSET_SECONDS  0
#define Keys_DST_OFFSET_SECONDS  3600  

//DEFINES
#define DST_SWITCH  GPIO_NUM_19 // Daylight Saving Switch input GPIO Pin.
#define DO_CONFIG   GPIO_NUM_16 // Press before Power On/Reset, clock will go into SoftAP mode and allow config via a web browser.

#define numBins  4  //Number of bins needed


//Time Client
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP,Keys_NTP_SERVER1);


// Main Loop Control
bool firstTime = true;

//Colon Only Appears every half second
bool showColon = true;

//LastKnownDSTSwitch
int  LastKnownDSTSWITCH=LOW;

uint8_t CurrentMonth;
uint8_t CurrentDay;
uint8_t CurrentHour;
uint8_t CurrentMinute;
uint8_t CurrentSecond;


void DSTCHECK()
{
  

      //Display DST Switch position.
      if( digitalRead(DST_SWITCH)==HIGH) 
      {
          timeClient.setTimeOffset(Keys_TIMEZONE_OFFSET_SECONDS ); 
      }
      else
      {
          timeClient.setTimeOffset(Keys_TIMEZONE_OFFSET_SECONDS + Keys_DST_OFFSET_SECONDS);
      }



    bool LastKnownDSTSWITCH = digitalRead(DST_SWITCH);
    Serial.println("DST-SWITCH-CHANGED");

   //Force an update which includes sync with NTPServer.
   timeClient.forceUpdate();
   delay(1000);

  
}



 BinContainer AllBins[4] = { BinContainer(timeClient),BinContainer(timeClient),BinContainer(timeClient),BinContainer(timeClient)};

void displayTimeString( bool colonOn)
{

  // //Get The Day, Minute, Hour and Second Now
  //  bool upDateHour;
  //  bool upDateMinute;
  //  bool updateSecond;
  TimeElements te;
  
  breakTime(timeClient.getEpochTime(),te);

  
   tft.setTextColor(TFT_CYAN);   
   tft.setTextSize(4);

   //If First Time, then assign the current time values to the CurrentTimes.
   if( firstTime )
   {
     breakTime(timeClient.getEpochTime(),te);

     setTime(16,59,30,25,10,54);

     CurrentMonth = te.Month;
     CurrentDay = te.Day;
     CurrentHour = te.Hour;
     CurrentMinute = te.Minute;

     //TODO: Display Day, Hour, Minute Time.
     tft.fillRect(0,160,128,240,TFT_BLACK);  
     tft.drawString(String(te.Hour<10? " " : "") + String(te.Hour),22,160,2);  

   }
   else
   {

    //If Day Change
     if(CurrentDay != te.Day)
     {
       CurrentDay = te.Day;
       //Update Day

       //Redraw Bins
     }

     //Deal with colon
     //Clear Colon

     if(colonOn)
     {
       //DrawColon
     }
     else
     {
       //ClearColon Area
     }


     if(CurrentHour != te.Hour)
     {
      CurrentHour = te.Hour;
      //Update Hour
        tft.fillRect(0,180,128,240,TFT_BLACK);
        tft.setTextColor(TFT_CYAN);   
        tft.setTextSize(4);
        tft.drawString(String(te.Hour<10? " " : "") + String(te.Hour),22,160,2);  
     }


     if(CurrentHour != te.Hour)
     {
        CurrentHour = te.Hour;
        //Update Minute
     }
        
     
   }



}

// void updateScreen(unsigned long epochTime, uint8_t day, bool showColon)
// {

//    timeClient.update();

//    //Get The Day, Minute, Hour and Second Now
//    bool upDateHour;
//    bool upDateMinute;
//    bool updateSecond;
   
//    //If First Time, then assign the current time values to the CurrentTimes.
//    if( firstTime )
//    {
//      CurrentDay = timeClient.getDay();
//      CurrentHour = timeClient.getHours();
//      CurrentMinute = timeClient.getMinutes();
//    }
 

//     String currentTime = myHelpers.getTimeStampString(epochTime,showColon);
//     String  currentDateInfo = myHelpers.getDateInfoString(epochTime,day);
//     displayTimeString(myHelpers.string2char(currentTime));

// }


bool GetConnected(){
  Serial.println("* GETTING CONNECTED *");
  const int GETTING_CONNECTED_MAX_TRIES=30;
  int CONNECT_TRY_COUNT =0;
  bool isConnected = false;
  String hostname = "BINChecker";
  WiFi.setHostname(hostname.c_str());
  WiFi.begin(Keys_SSID, Keys_SSID_PASSWORD);  

  tft.fillScreen(TFT_BLACK);

  while(CONNECT_TRY_COUNT++<GETTING_CONNECTED_MAX_TRIES)
  {
   Serial.print(" TRYING "); Serial.println(CONNECT_TRY_COUNT);
   int count=0;
   tft.setTextColor(TFT_GREEN);
   tft.drawString("Connecting . . . .",10,180,2);
   delay(1000 ); 
   if( WiFi.status() == WL_CONNECTED) 
   { 
      tft.drawCentreString("You are Connected...",10,200,2);
      delay (1000 ); 
      isConnected = true;
      break;
   }
  }

  //TIme Settings
   timeClient.setTimeOffset(Keys_TIMEZONE_OFFSET_SECONDS); 

  return isConnected; 
}

String getFullDateString(time_t rawTime)
{
  TimeElements te;
  breakTime(rawTime,te);
  return   String(te.Day) + String("/") + String(te.Month) + String("/") + String(te.Year+1970); 
}

 time_t getTimeDateFromElements( uint16_t FourDigitYear, uint8_t month, uint8_t day, uint16_t daysOffset)
 {
      TimeElements colDay_tm;
      colDay_tm.Year=(uint8_t)(FourDigitYear-1970);
      colDay_tm.Month=month;
      colDay_tm.Day=day; //TUE
      colDay_tm.Hour=0;
      colDay_tm.Minute=0;
      colDay_tm.Second=0;   

      //Add or subtract days to the calculated time_t and return it.
      time_t theTime = makeTime(colDay_tm) + (daysOffset * 3600 * 24);
      return theTime;
 }

void DrawBins()
{

  tft.fillRect(0,0,360,145,TFT_LIGHTGREY);
  for( int i = 0; i< numBins;i++)
  {
       AllBins[i].Draw(tft);
  }  

}

void setup(void) 
{

Serial.begin(115200);


  //DSTCHECK on Startup or when Position Changes of DST Swtich.
   int currentDSTSwitchState =  digitalRead(DST_SWITCH);   

   //Display DST Switch position.
   if( digitalRead(DST_SWITCH)==HIGH) 
   {
      timeClient.setTimeOffset(Keys_DST_OFFSET_SECONDS); 
   }
   else
   {
      timeClient.setTimeOffset(Keys_TIMEZONE_OFFSET_SECONDS + Keys_DST_OFFSET_SECONDS); 
   }
   LastKnownDSTSWITCH = currentDSTSwitchState;


   //External 10K pullup resistors may be required
   pinMode(DO_CONFIG,INPUT_PULLUP);
   pinMode(DST_SWITCH,INPUT_PULLUP); 
   
   
   tft.init();
   tft.setRotation(1);
   tft.setTextSize(1);


   if( !GetConnected()) 
   {
     Serial.println("ERROR  : Unable to get connected");
   }
   else
   {
     Serial.println("SUCCESS : CONNECTED");
      timeClient.begin(); 
      timeClient.forceUpdate();
   }
  
 
     
  TimeElements exp_tm;  
  time_t exp_t; 
  exp_tm.Year = 2024-1970;exp_tm.Month=10;exp_tm.Day=24;exp_tm.Hour=0;exp_tm.Minute=0;exp_tm.Second=0;
  exp_t = makeTime(exp_tm);
  AllBins[3] =  BinContainer(timeClient);
  AllBins[3].Init(30,10,40,60,0,TFT_BLACK,"House");
  AllBins[3].SetCollectionStartFrequency(exp_t,2,timeClient.getEpochTime());
  
  exp_tm.Year = 2024-1970;exp_tm.Month=10;exp_tm.Day=24;exp_tm.Hour=0;exp_tm.Minute=0;exp_tm.Second=0;
  exp_t = makeTime(exp_tm);
  AllBins[0] =  BinContainer(timeClient);
  AllBins[0].Init(100,10,40,60, 0,TFT_GREEN,"Gardn");
  AllBins[0].SetCollectionStartFrequency(exp_t,2, timeClient.getEpochTime());

//** THESE TWO NEED SORTING _ GETTING DINNER NOW */
  exp_tm.Year = 2024-1970;exp_tm.Month=11;exp_tm.Day=7;exp_tm.Hour=0;exp_tm.Minute=0;exp_tm.Second=0;
  exp_t = makeTime(exp_tm); 

  AllBins[1] =  BinContainer(timeClient);
  AllBins[1].Init(170,10,40,60, 0,TFT_RED,"Recyc");
  AllBins[1].SetCollectionStartFrequency(exp_t,2, timeClient.getEpochTime());

  exp_tm.Year = 2024-1970;exp_tm.Month=11;exp_tm.Day=7;exp_tm.Hour=0;exp_tm.Minute=0;exp_tm.Second=0;
  exp_t = makeTime(exp_tm); 

  AllBins[2] =  BinContainer(timeClient);
  AllBins[2].Init(240,10,40,60, 0,TFT_BLACK,"Food");
  AllBins[2].SetCollectionStartFrequency(exp_t,1, timeClient.getEpochTime());





}



bool colonOn;
int displayBinsCounter =0;
void loop() 
{

   //DSTCHECK on Startup or when Position Changes of DST Swtich.
  if( firstTime || (LastKnownDSTSWITCH != digitalRead(DST_SWITCH))) 
  { 
    DSTCHECK(); 
  }


 //Clear Time Section of screen

 displayTimeString(colonOn); 

 
 //Draw the bins on first iteration or every 'n' seconds
 if(firstTime || displayBinsCounter++>2)
 {
    DrawBins();
    displayBinsCounter=0;
 }

  tft.resetViewport();
  for(int x=0; x<24;x++)
  {
    for( int mins=0;mins<60;mins++)
    {

      tft.setTextSize(4);
      delay(30);
      tft.fillRect(0,160,82,240,TFT_BLACK); 
      if(x/10==0) 
      {
        tft.setTextColor(TFT_DARKCYAN);
      }   
      else
      {
        tft.setTextColor(TFT_CYAN);
      }
       
      tft.drawString(String(x / 10),11,160,2); 
      tft.setTextColor(TFT_CYAN);
      tft.drawString(  String(x%10),47,160,2); 

      //Colon
      tft.fillRect(83,160,110,240,TFT_BLACK);  
      tft.drawString(showColon? ":" : " ",84,160,2); 
      showColon=!showColon;
      
      //Mins
      tft.fillRect(111,160,169,240,TFT_BLACK);  
      tft.drawString(String(mins<10? "0" : "") + String(mins),102,160,2);

      //Day
      tft.fillRect(170,160,320,240,TFT_BLACK);  
      tft.setTextSize(2);
      tft.drawString(String("Wed-") + String("29"),195,160,2);

      //year
      tft.drawString(String(2024),195,190,2);

    } 

  }
    
 delay(1000);

 colonOn=!colonOn;

 //No longer first time after first iteration of the loop
 firstTime=false;  

}