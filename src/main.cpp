/*
MIT License

Copyright (c) [2024] [TEL at @TELsBench channel on youtube]

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <SPI.h>    
#include <WiFi.h>       
#include <NTPClient.h>
#include <WiFiUdp.h> 
#include "BinContainer.h"
#include "MyHelpers.h"
#include <time.h>
#include <TimeLib.h>

#define LEAP_YEAR(Y)( ((1970+(Y))>0) && !((1970+(Y))%4) && ( ((1970+(Y))%100) || !((1970+(Y))%400) ) )

//Display
TFT_eSPI tft = TFT_eSPI();  

//Others
MyHelpers myHelpers;

//DEFINES - Network and NTP Server
#define Keys_SSID  "BTHub6-6GWX"
#define Keys_SSID_PASSWORD   "KadLn3rJwX6r"
#define Keys_NTP_SERVER1  "europe.pool.ntp.org"    
#define Keys_NTP_INTERVAL_MILLIS  86400000        
#define Keys_TIMEZONE_OFFSET_SECONDS  0
#define Keys_DST_OFFSET_SECONDS  3600  

//DEFINES - OTHER
#define DST_SWITCH  GPIO_NUM_19 // Daylight Saving Switch input GPIO Pin.
#define numBins  4  //Number of bins needed MAX for this version of software.

//Time Client
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP,Keys_NTP_SERVER1);

//Prototypes
void DrawBins();

// Main Loop Control
bool firstTime = true;
bool colonOn;

//Colon toggles every 500mS
bool showColon = true;

//LastKnownDSTSwitch
int  LastKnownDSTSWITCH=LOW;

uint8_t CurrentMonth;
uint8_t CurrentDay;
uint8_t CurrentWeekDay;
uint8_t CurrentHour;
uint8_t CurrentMinute;
uint8_t CurrentSecond;
uint8_t CurrentYear;

//Allocate Number of bins - Four would normally be enough.
BinContainer AllBins[4] = { BinContainer(timeClient),BinContainer(timeClient),BinContainer(timeClient),BinContainer(timeClient)};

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

    LastKnownDSTSWITCH = digitalRead(DST_SWITCH);
    Serial.println("DST-SWITCH-CHANGED");

   //Force an update which includes sync with NTPServer.
   timeClient.forceUpdate();
   delay(1000);
}

void displayHour(int8_t hour)
{
  tft.setTextSize(4);
  tft.fillRect(0,160,80,80,TFT_BLACK); 
  //tft.drawRect(0,160,80,80,TFT_RED);
  if(hour/10==0) 
  {
    tft.setTextColor(TFT_DARKCYAN);
  }   
  else
  {
    tft.setTextColor(TFT_CYAN);
  }

  tft.drawString(String(hour / 10),11,160,2); 
  tft.setTextColor(TFT_CYAN);
  tft.drawString(  String(hour%10),47,160,2);
}

void displayColon(bool showColon)
{
    //Colon
    tft.setTextSize(4);
    tft.fillRect(83,160,20,80,TFT_BLACK);  
    if(showColon)
    tft.drawString(":",89,160,2); 
    showColon=!showColon;
}

void displayMinute(int8_t minute)
{
    tft.setTextSize(4);
    tft.fillRect(107,160,80,80,TFT_BLACK);   
    tft.drawString(String(minute<10? "0" : "") + String(minute),109,160,2);
}

void displayWeekDayYear(uint8_t weekDay,uint8_t monthDay, uint8_t year)
{
    tft.fillRect(190,160,127,80,TFT_BLACK); 
    tft.setTextSize(2);
    tft.drawString(myHelpers.getWeekDayString(weekDay) + "-" + String(monthDay),205,160,2);
    tft.drawString(String(year+1970),205,190,2);
}

void displayTimeString( bool colonOn)
{
  TimeElements te;
  timeClient.update();
  breakTime(timeClient.getEpochTime(),te);

  if(te.Hour==0 && te.Minute==0 && te.Second>=0 && te.Second<=5 )
  {
    DrawBins();
  } 

  //If First Time, then assign the current time values to the CurrentTimes.
  if( firstTime )
  {
    timeClient.update();
    breakTime(timeClient.getEpochTime(),te);

    CurrentMonth = te.Month;
    CurrentDay = te.Day;
    CurrentWeekDay = te.Wday;
    CurrentHour = te.Hour;
    CurrentMinute = te.Minute;
    CurrentYear= te.Year;
    
    //Clear Bottom Section of screen
    tft.fillRect(0,160,320,240,TFT_BLACK); 
    displayHour(te.Hour);
    displayColon(showColon);
    displayMinute(te.Minute);
    displayWeekDayYear(te.Wday,te.Day,te.Year);
    DrawBins();
  }
  else
  {
 
    // Serial.println( " Year = " + String(te.Year+1970) + 
    //                 " Month=" + String(te.Month) + 
    //                 " Day=" + String(te.Day) + 
    //                 " Time=" + String(te.Hour) + 
    //                 " : " + String(te.Minute) + 
    //                 ":" + String(te.Second )
    //               );
    if(te.Hour==0 && te.Minute==0 && te.Second>=0 && te.Second<=5 )
    {
       DrawBins();
    } 

    breakTime(timeClient.getEpochTime(),te);

    //HOUR
    if(CurrentHour != te.Hour)
    {
      CurrentHour = te.Hour;
      displayHour(te.Hour);
    }

    //Colon
    displayColon(showColon);
    showColon=!showColon;
    
    //TODO: REMOVE delay(DELAY);
    if( CurrentMinute!=te.Minute)
    {
      displayMinute(te.Minute);
      CurrentMinute=te.Minute;
    }     

    if( CurrentDay!=te.Day)
    {     
      displayWeekDayYear(te.Wday,te.Day,te.Year);
      CurrentDay=te.Day;
      DrawBins();
    }
  } 
}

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
      tft.drawString("You are Connected...",10,200,2);
      delay (1000 ); 
      isConnected = true;
      break;
   }
  }

  //TIme Settings
   timeClient.setTimeOffset(Keys_TIMEZONE_OFFSET_SECONDS); 

  return isConnected; 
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
  //pinMode(DO_CONFIG,INPUT_PULLUP);
  pinMode(DST_SWITCH,INPUT_PULLUP); 
  
  //TFT Init
  tft.init();
  tft.setRotation(1);
  tft.setTextSize(1);
  
  //Get Connected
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

  //Define Bins
  TimeElements exp_tm;  
  time_t exp_t; 
  exp_tm.Year = 2024-1970;exp_tm.Month=11;exp_tm.Day=2;exp_tm.Hour=0;exp_tm.Minute=0;exp_tm.Second=0;
  exp_t = makeTime(exp_tm);
  AllBins[3] =  BinContainer(timeClient);
  AllBins[3].Init(30,10,40,60,0,TFT_BLACK,"House");
  AllBins[3].SetCollectionStartFrequency(exp_t,2,timeClient.getEpochTime());

  exp_tm.Year = 2024-1970;exp_tm.Month=11;exp_tm.Day=3;exp_tm.Hour=0;exp_tm.Minute=0;exp_tm.Second=0;
  exp_t = makeTime(exp_tm);
  AllBins[0] =  BinContainer(timeClient);
  AllBins[0].Init(100,10,40,60, 0,TFT_GREEN,"Gardn");
  AllBins[0].SetCollectionStartFrequency(exp_t,2, timeClient.getEpochTime());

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

void loop() 
{
   //DSTCHECK on Startup or when Position Changes of DST Swtich.
  if( firstTime || (LastKnownDSTSWITCH != digitalRead(DST_SWITCH)))   DSTCHECK(); 
  delay(500);
  displayTimeString(colonOn); 
  firstTime=false;  
}