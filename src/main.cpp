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

//Time Client
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP,Keys_NTP_SERVER1);
  

//DEFINES
#define DST_SWITCH  GPIO_NUM_19 // Daylight Saving Switch input GPIO Pin.
#define DO_CONFIG   GPIO_NUM_15 // Press before Power On/Reset, clock will go into SoftAP mode and allow config via a web browser.

#define numBins  4  //Number of bins needed

 BinContainer AllBins[numBins];

void displayTimeString( char* timeStr )
{
  tft.fillRect(0,180,360,240,TFT_BLACK);
  tft.setTextColor(TFT_CYAN);   
  tft.setTextSize(6);
  tft.drawString(timeStr,22,160);  
}

void updateScreen(unsigned long epochTime, uint8_t day, bool showColon)
{

   timeClient.update();
    String currentTime = myHelpers.getTimeStampString(epochTime,showColon);
    String  currentDateInfo = myHelpers.getDateInfoString(epochTime,day);
    displayTimeString(myHelpers.string2char(currentTime));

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

String getTimeStampString(time_t rawtime,bool showColon=true) {
    struct tm * ti;
    ti = localtime (&rawtime);
    uint8_t hours     = ti->tm_hour;
    String  hoursStr  = hours < 10 ? "0" + String(hours) : String(hours);
    uint8_t minutes   = ti->tm_min;
    String  minuteStr = minutes < 10 ? "0" + String(minutes) : String(minutes);
    return  hoursStr + (showColon ? ":" : " " ) + minuteStr;
}

bool leapyear(int year)
{
   if (year % 4 == 0 && year % 100 != 0 || year % 400 == 0)
      return true;  // yep, it's a leap year
   else
      return false;
}

void printI00(int val, char delim)
{
if (val < 10) Serial.print('0');
Serial.print(val);
if (delim > 0) Serial.print(delim);
return;
}

void setup(void) 
{


   //External 10K pullup resistors may be required
   pinMode(DO_CONFIG,INPUT_PULLUP);
   pinMode(DST_SWITCH,INPUT_PULLUP); 
   Serial.begin(115200);
   
   tft.init();
   tft.setRotation(1);
   tft.setTextSize(1);


  //TESTS
  uint monthDays[13] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

  uint testDay;

  for( int y = 2023; y<2025;y++)
  {
       //Leap Adjustment
       if(leapyear(y)) 
         monthDays[2]=29; 
       else
         monthDays[2]=28; 
       Serial.print("FEB DAYS ="); Serial.println( monthDays[2]);

     for( int m=1;m<13;m++)
     {


        for( int d=1; d<=monthDays[m];d++)
        {



          BinContainer bin =  BinContainer(30,10,40,60,  0 ,TFT_BLACK,"House");        
          bin.SetCollectionStartFrequency(y,m,d,2);        
          tmElements_t tm;
          tm.Year = y-1970;
          tm.Month = m;
          tm.Day = d;
          tm.Hour = 0;
          tm.Minute =0;
          tm.Second =0;
          time_t t;

          t = makeTime(tm);

          Serial.print(dayStr(weekday(t))); Serial.print(",");
          //Serial.print(  String(" (") + String(weekday(t)) + String(") "));
          Serial.print( String(day(t)) +"," );// + myHelpers.getDOMSuffix(d) );
          Serial.print( monthShortStr(month(t)));Serial.print(",");
          Serial.print(year(t));
          Serial.println("");
          // printI00(hour(t), ':');
          // printI00(minute(t), ':');
          // printI00(second(t), ' ');
          // Serial.print("weekday=");
          //Serial.println(String((weekday(t)))); 

       

        }
      }

    }


  // BinContainer bin =  BinContainer(30,10,40,60,  0 ,TFT_BLACK,"House");
  // bin.SetCollectionStartFrequency(2024,10,1,2);





   //TESTS END
   while(1){}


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
   






 //Setup Bins
  AllBins[0] =  BinContainer(30,10,40,60,  0 ,TFT_BLACK,"House");
  AllBins[0].SetCollectionStartFrequency(2024,10,1,2);

  AllBins[1] =  BinContainer(100,10,40,60, 0,TFT_GREEN,"Gardn");
  AllBins[1].SetCollectionStartFrequency(2024,10,2,2);

  AllBins[2] =  BinContainer(170,10,40,60, 0,TFT_RED,"Recyc");
  AllBins[2].SetCollectionStartFrequency(2024,9,3,2);

  AllBins[3] =  BinContainer(240,10,40,60, 0,TFT_BLACK,"Food");
  AllBins[3].SetCollectionStartFrequency(2024,9,4,1);

  tft.fillRect(0,0,360,145,TFT_LIGHTGREY);
  for( int i = 0; i< numBins;i++)
  {

       AllBins[i].Draw(tft);

  }  

}

bool colonOn;
void loop() {

 
 //Clear Time Section of screen

 displayTimeString( myHelpers.string2char(myHelpers.getTimeStampString(timeClient.getEpochTime(),colonOn))); 

    
 delay(1000);

 colonOn=!colonOn;

  
}