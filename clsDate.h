#pragma once
#pragma warning(disable:4996)
#include <iostream>
#include <ctime>
#include <string>
#include <vector>
#include <iomanip>
#include "clsInputValidate.h"
using namespace std;



enum isPrimeOrNot { prime = 1, notPrime = 2 };
enum equalityStates { before = -1, equal = 0, after = 1 };
enum passOrFail { fail = 0, pass = 1 };
enum operationType { add = 1, subtract = 2, mutiply = 3, divide = 4 };
enum monthNumberOfYear {
    Jan = 1, Feb, Mar, Apr, May, Jun,
    Jul, Aug, Sep, Oct, Nov, Dec
};
enum dayNumberOfWeek {
    sunday = 0, monday, tuesday, wednesday, thursday, friday, saturday
};



struct stTaskDuration {
    int seconds, minutes, hours, days;
};



class clsDate {
private:
    int day;
    monthNumberOfYear month;
    int year;
    stTaskDuration task;

    vector<string> splitStringIntoWordsAndStoreToVector(string text, string delimeter="/");
    string trimLeft(string text);
    static string ReplaceWordInString(string S1, string StringToReplace, string sRepalceTo);
    long long reverseNumber(int n);

public:
    clsDate();
    clsDate(int day, monthNumberOfYear mon, int year);
    clsDate(string dateString, string delimter = "/");
    clsDate(short dayNumberInYear, int year);
    void setDay(int d);
    int getDay();
    void setMonth(monthNumberOfYear m);
    monthNumberOfYear getMonth();
    void setYear(int year);
    int getYear();

    static bool isLeapYear(int year);
    bool isLeapYear();

    static string dateToString(clsDate d, string delimeter);
    string dateToString(string delimeter);

    static void printYearCalenderHeader(int year);
    void printYearCalenderHeader();
    static clsDate getSystemDate();
    static clsDate stringToDate(string stringDate, string delimeter="/");

    static string getMonthOfYearString(short monthNum);
    static short determineNumberOfDaysInaMonthBasedOnYear(int year, monthNumberOfYear month);
    static clsDate readDateOfYear();

    static bool isDate1EqualsDate2(clsDate d1, clsDate d2);
    bool isDate1EqualsDate2(clsDate d2);

    static bool isLastDayInMonth(clsDate d);
    bool isLastDayInMonth();

    static bool isLastMonthInYear(clsDate d);
    bool isLastMonthInYear();

    static void printMonthCalenderHeader(monthNumberOfYear month);
    void printMonthCalenderHeader();

    static short determineNumberOfDaysBasedOnYear(short year);
    short determineNumberOfDaysBasedOnYear();
    static unsigned long long determineNumberOfHoursBasedOnYear(short year);
    unsigned long long determineNumberOfHoursBasedOnYear();
    static unsigned long long determineNumberOfMinutesInaYear(short year);
    unsigned long long determineNumberOfMinutesInaYear();
    static unsigned long long determineNumberOfSecondsBasedOnYear(short year);
    unsigned long long determineNumberOfSecondsBasedOnYear();

    static unsigned long long determineNumberOfHoursInMonthBasedOnYear(int year, monthNumberOfYear month);
    unsigned long long determineNumberOfHoursInMonthBasedOnYear();
    static unsigned long long determineNumberOfMinutesInMonthBasedOnYear(int year, monthNumberOfYear month);
    unsigned long long determineNumberOfMinutesInMonthBasedOnYear();
    static unsigned long long determineNumberOfSecondsInMonthBasedOnYear(int year, monthNumberOfYear month);
    unsigned long long determineNumberOfSecondsInMonthBasedOnYear();

    static void printSpecificDateFormatted(short day, monthNumberOfYear month, int year, string delimeter="/");
    void printSpecificDateFormatted(string delimeter);

    static dayNumberOfWeek determineDayBasedOnDate(short day, monthNumberOfYear month, int year);
    dayNumberOfWeek determineDayBasedOnDate();
    static dayNumberOfWeek determineDayBasedOnDate(clsDate date);
    static string computeDayOrderAndNameBasedOnDate(short day, monthNumberOfYear month, int year);
    string computeDayOrderAndNameBasedOnDate();

    static void printMonthCalender(monthNumberOfYear month, int year);
    void printMonthCalender();

    static void printYearCalendar(int year);
    void printYearCalendar();

    static short calculateNumberOfDaysPassedSinceTheBeginningOfTheYear(short day, monthNumberOfYear month, int year);
    short calculateNumberOfDaysPassedSinceTheBeginningOfTheYear();

    static string generateDateOfYearString(clsDate d, string delimeter);
    string generateDateOfYearString(string delimeter);

    static clsDate determineDateOfYearBasedOnDayCountNumber(short dayCountNum, int year);
    clsDate determineDateOfYearBasedOnDayCountNumber(short dayCountNum);

    static string convertHoursToWeeks(double hours);
    static string convertHoursToDays(double hours);
    static string convertDaysToWeeks(double days);

    static stTaskDuration readTaskDurationInfo();
    static unsigned long long computerTotalNumberOfSecondsInTask(const stTaskDuration task);
    static stTaskDuration secondsToTaskDuration(unsigned long long seconds);
    static string GenerateTaskDurationDetails(const stTaskDuration& T);

    static dayNumberOfWeek determineDayBasedOnNumber(short dayNum);
    static string GetdayOfWeekResult(short dayNum);

    static monthNumberOfYear determineMonthBasedOnNumber(short monthNum);

    static clsDate DateAddDays(short Days, clsDate Date);
    void DateAddDays(short Days);

    static bool isDate1LessThanDate2(clsDate d1, clsDate d2);
    bool isDate1LessThanDate2(clsDate d2);

    static clsDate increaseDateByOne(clsDate d);
    void increaseDateByOne();

    static clsDate IncreaseDateByXDays(clsDate d, int days);
    void IncreaseDateByXDays(int days);
    static clsDate IncreaseDateByOneWeek(clsDate d);
    void IncreaseDateByOneWeek();
    static clsDate IncreaseDateByXWeeks(clsDate d, int weeks);
    void IncreaseDateByXWeeks(int weeks);

    static clsDate IncreaseDateByOneMonth(clsDate d);
    void IncreaseDateByOneMonth();
    static clsDate IncreaseDateByXMonths(clsDate d, int months);
    void IncreaseDateByXMonths(int months);

    static clsDate IncreaseDateByOneYear(clsDate d);
    void IncreaseDateByOneYear();
    static clsDate IncreaseDateByXYears(clsDate d, int years);
    void IncreaseDateByXYears(int years);

    static clsDate IncreaseDateByOneDecade(clsDate d);
    void IncreaseDateByOneDecade();
    static clsDate IncreaseDateByXDecades(clsDate d, int numberOfDecades);
    void IncreaseDateByXDecades(int numberOfDecades);

    static clsDate IncreaseDateByOneCentury(clsDate d);
    void IncreaseDateByOneCentury();
    static clsDate IncreaseDateByOneMillennium(clsDate d);
    void IncreaseDateByOneMillennium();

    static clsDate decreaseDateByOne(clsDate d);
    void decreaseDateByOne();
    static clsDate decreaseDateByXDays(clsDate d, int days);
    void decreaseDateByXDays(int days);
    static clsDate decreaseDateByOneWeek(clsDate d);
    void decreaseDateByOneWeek();
    static clsDate decreaseDateByXWeeks(clsDate d, int weeks);
    void decreaseDateByXWeeks(int weeks);
    static clsDate decreaseDateByOneMonth(clsDate d);
    void decreaseDateByOneMonth();
    static clsDate decreaseDateByXMonths(clsDate d, int months);
    void decreaseDateByXMonths(int months);
    static clsDate decreaseDateByOneYear(clsDate d);
    void decreaseDateByOneYear();
    static clsDate decreaseDateByXYears(clsDate d, int years);
    void decreaseDateByXYears(int years);
    static clsDate decreaseDateByOneDecade(clsDate d);
    void decreaseDateByOneDecade();
    static clsDate decreaseDateByXDecades(clsDate d, int decades);
    void decreaseDateByXDecades(int decades);
    static clsDate decreaseDateByOneCentury(clsDate d);
    void decreaseDateByOneCentury();
    static clsDate decreaseDateByOneMillenium(clsDate d);
    void decreaseDateByOneMillenium();

    static int calculateDifferenceBetweenTwoDates(clsDate d1, clsDate d2, bool includesEndDay=true);
    int calculateDifferenceBetweenTwoDates(clsDate d2, bool includesEndDay=true);
    static int calculateYourAgeInDays(clsDate d1);
    int calculateYourAgeInDays();

    static bool IsEndOfWeek(clsDate d);
    bool IsEndOfWeek();
    static bool isWeekEnd(clsDate d);
    bool isWeekEnd();
    static bool isBusinessDay(clsDate d);
    bool isBusinessDay();

    static short countNumberOfDaysUntilTheEndOfWeek(clsDate d);
    short countNumberOfDaysUntilTheEndOfWeek();
    static short countNumberOfDaysUntilTheEndOfMonth(clsDate d);
    short countNumberOfDaysUntilTheEndOfMonth();
    static short countNumberOfDaysUntilTheEndOfYear(clsDate d);
    short countNumberOfDaysUntilTheEndOfYear();

    static short calculateNumberOfActualVacationDays(clsDate dateFrom, clsDate dateTo);
    static clsDate calculateVacationReturnDate(clsDate startDate, int numOfVacationDays);

    static bool isDate1AfterDate2(clsDate date1, clsDate date2);
    bool isDate1AfterDate2(clsDate date2);

    static equalityStates compareTwoDatesResult(clsDate date1, clsDate date2);
    equalityStates compareTwoDatesResult(clsDate date2);

    static bool isDateValid(clsDate d);
    bool isDateValid();

    static string FormateDate(clsDate Date, string DateFormat);
    string FormateDate(string DateFormat);

    void Print(string delimeter="/");
    static string getSystemDateTimeString();
};