/*
MIT License

Copyright (c) [2023] [TEL at @TELsBench channel on youtube]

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

#ifndef MyHelpers_h
#define MyHelpers_h

#include <Arduino.h>
#include <time.h>
#include <TimeLib.h>
class MyHelpers
{
    private:
    String weekDays[7]={"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    String months[12]={"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    uint monthDays[13] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

    public:
    
    char * string2char(String command);
    String getDOMSuffix(uint8_t day);
    String getDateInfoString(time_t rawtime, uint8_t dayOfTheWeek);
    String getTimeStampString(time_t rawtime,bool showColon);
    String getDayOfMonthString(time_t rawtime);
    String getDayOfWeekString(time_t rawtime);
    String getFullDateString(time_t rawTime);
    String getMonthDayString(time_t rawtime) ;

};

#endif
