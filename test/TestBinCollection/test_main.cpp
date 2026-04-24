#include <Arduino.h>
#include <unity.h>


void tearDown(void)
{
    UNITY_END();
}



void Test1and2void(void)
{
 //const char* weekdayNames[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
  // TEST 1. Same Date AS Existing Collection Date, should remain unchanged
  //  time_t  originalCollDateTime  = getTimeDateFromElements(2024,2,23,0);
  //  time_t  theDummyTime  = getTimeDateFromElements(2024,2,22,0);
  //  time_t  colDate = AllBins[0].GetNextValidCollectionDate(originalCollDateTime,2,theDummyTime);

  //  if( originalCollDateTime<=colDate) 
  //   Serial.println("Test 1 - Passed- Time on same day and originalCollDateTime remains unchanged . . ");
  //   else
  //   Serial.print("Test 1 - Next Available Date is "); Serial.println(myHelpers.getFullDateString(colDate));

  //TEST 2. Traverse a period of one year and one day ( this checks out against the same set of dayes and intervals output by co-pilot)

  //  time_t  originalCollDateTime  = getTimeDateFromElements(2023,6,1,0);
  //  time_t  currentTimeDate         = originalCollDateTime + 24*7*3600; //1 Day After Original Collection Date
  //  time_t  endDateTime           = getTimeDateFromElements(2024,6,1,0);
  //  time_t  nextCollDateTime;
   
   
  //  time_t  incrementDaysInTimeSecs  = 24*7*3600;

  //  while( currentTimeDate < endDateTime)
  //  {

  //         nextCollDateTime = AllBins[0].GetNextValidCollectionDate(originalCollDateTime,2,currentTimeDate);
  //         BinContainer bin =AllBins[0];

  //         TimeElements colDate_tm; breakTime(originalCollDateTime,colDate_tm);
  //         TimeElements nextCollDateTime_tm;breakTime(nextCollDateTime,nextCollDateTime_tm);

  //         Serial.print("ColDate:,");
  //         Serial.print(myHelpers.getFullDateString(originalCollDateTime)); Serial.print(",");Serial.print(weekdayNames[colDate_tm.Wday-1]);
  //         Serial.print(", NextColDate,");; Serial.print(",");
  //         Serial.print(myHelpers.getFullDateString(nextCollDateTime) + ",");Serial.print(weekdayNames[nextCollDateTime_tm.Wday-1]);
  //         Serial.println();

  //         originalCollDateTime = nextCollDateTime;
  //         currentTimeDate = originalCollDateTime + 24*7*3600;     

  //  }
   
 



  //time_t  dummyTimeStart = getTimeDateFromElements(2024,1,20,0);

  //TESTING - ISLATERTHAN SUNDAY 

    //Start Date  26/2/2024 and 4/2/2025
    
    //First Date 26/2/2024
    // TimeElements colDate_tm; 
    //   colDate_tm.Year = 2023-1970;
    //   colDate_tm.Day = 1;
    //   colDate_tm.Month = 5;
    //   colDate_tm.Hour=0;colDate_tm.Minute=0;colDate_tm.Second=0;

    //   time_t colDate_t = 0;
    //   colDate_t = makeTime(colDate_tm);
    //   breakTime(colDate_t,colDate_tm);
    //   time_t currentTime_t=0; 
    //   currentTime_t= makeTime(colDate_tm);
  
    //   Serial.println(" ");
    //   for(int d=1; d<9;d++)
    //   {
         
    //      Serial.println( myHelpers.getFullDateString( colDate_t) + "-WD=" + colDate_tm.Wday + " , " +
    //            getWeekday(colDate_t) + 
    //             " : >Sunday ? :  CurrDateTime" +  
    //             isLaterThanSunday(colDate_t,currentTime_t) + " : CDatime=" + myHelpers.getFullDateString( currentTime_t));
             
    //      colDate_t+=(3600*24);
    //      breakTime(colDate_t,colDate_tm);

    //   }

 

}

void test_create_date(void)
{
    TEST_ASSERT_EQUAL(true,true);
}


void setUp()
{
   //setup code
   UNITY_BEGIN();

   UNITY_BEGIN();

   RUN_TEST(test_create_date);
   
   UNITY_END();

}

void loop()
{



}