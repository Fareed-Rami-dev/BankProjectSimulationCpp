#include "clsDate.h"
#include <iostream>
#include <ctime>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// Private Member Functions
vector<string> clsDate::splitStringIntoWordsAndStoreToVector(string text, string delimeter)
{
    vector<string> strVector;
    size_t pos;
    string sWord;
    while ((pos = text.find(delimeter)) != string::npos)
    {
        sWord = text.substr(0, pos);
        if (sWord != "")
            strVector.push_back(sWord);
        text.erase(0, pos + delimeter.length());
    }
    if (text != "")
        strVector.push_back(text);
    return strVector;
}

string clsDate::trimLeft(string text)
{
    for (int i = 0; i < text.length(); i++)
        if (text.at(i) != ' ')
            return text.substr(i, text.length() - i);
    return "";
}

string clsDate::ReplaceWordInString(string S1, string StringToReplace, string sRepalceTo)
{
    short pos = S1.find(StringToReplace);
    while (pos != string::npos)
    {
        S1 = S1.replace(pos, StringToReplace.length(), sRepalceTo);
        pos = S1.find(StringToReplace);
    }
    return S1;
}

long long clsDate::reverseNumber(int n)
{
    bool isNegative = n < 0;
    long long copy = abs(static_cast<long long>(n));
    long long reversedNumber = 0;
    while (copy > 0)
    {
        reversedNumber = (reversedNumber * 10) + (copy % 10);
        copy /= 10;
    }
    return isNegative ? -reversedNumber : reversedNumber;
}

// Constructors
clsDate::clsDate()
{
    time_t p = time(0);
    tm* local = localtime(&p);
    day = local->tm_mday;
    month = static_cast<monthNumberOfYear>(local->tm_mon + 1);
    year = local->tm_year + 1900;
}

clsDate::clsDate(int day, monthNumberOfYear mon, int year) :
    day(day), month(mon), year(year) {
}

clsDate::clsDate(string dateString, string delimter)
{
    *this = stringToDate(dateString, delimter);
}

clsDate::clsDate(short dayNumberInYear, int year)
{
    *this = determineDateOfYearBasedOnDayCountNumber(dayNumberInYear, year);
}

// Setters and Getters
void clsDate::setDay(int d) { day = d; }
int clsDate::getDay() { return day; }
void clsDate::setMonth(monthNumberOfYear m) { month = m; }
monthNumberOfYear clsDate::getMonth() { return month; }
void clsDate::setYear(int y) { year = y; }
int clsDate::getYear() { return year; }

// Date Validation and Leap Year
bool clsDate::isLeapYear(int year)
{
    return (year % 400 == 0) || ((year % 100 != 0) && (year % 4 == 0));
}

bool clsDate::isLeapYear() { return isLeapYear(year); }

// String Conversion
string clsDate::dateToString(clsDate d, string delimeter)
{
    return to_string(d.day) + delimeter +
        to_string(static_cast<int>(d.month)) + delimeter +
        to_string(d.year);
}

string clsDate::dateToString(string delimeter)
{
    return dateToString(*this, delimeter);
}

// Calendar Display
void clsDate::printYearCalenderHeader(int year)
{
    printf("___________________________________\n");
    printf("\tCalender: %d\n", year);
    printf("___________________________________\n\n\n");
}

void clsDate::printYearCalenderHeader()
{
    printYearCalenderHeader(year);
}

// System Date
clsDate clsDate::getSystemDate()
{
    time_t t = time(0);
    tm* ptr = localtime(&t);
    if (!ptr) throw runtime_error("Error getting local time");
    return clsDate(ptr->tm_mday,
        static_cast<monthNumberOfYear>(ptr->tm_mon + 1),
        ptr->tm_year + 1900);
}

// String to Date Conversion
clsDate clsDate::stringToDate(string stringDate, string delimeter)
{
    clsDate date;
    vector<string> vec = date.splitStringIntoWordsAndStoreToVector(stringDate, delimeter);

    if (vec.size() != 3)
        throw invalid_argument("Invalid Date Format Violation Detected!\n");

    date.day = stoi(vec[0]);
    short monthNum = stoi(vec[1]);
    if (!clsInputValidate::validateNumberInRange<short>(monthNum, 1, 12))
        throw invalid_argument("Invalid Month!\n");

    date.month = static_cast<monthNumberOfYear>(monthNum);
    date.year = stoi(vec[2]);
    return date;
}

// Month Utilities
string clsDate::getMonthOfYearString(short monthNum)
{
    const string months[] = {
        "", "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    return (monthNum >= 1 && monthNum <= 12) ? months[monthNum] : "January";
}

short clsDate::determineNumberOfDaysInaMonthBasedOnYear(int year, monthNumberOfYear month)
{
    const int days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    return (month == monthNumberOfYear::Feb && isLeapYear(year)) ? 29 : days[static_cast<int>(month)];
}

// Date Input
clsDate clsDate::readDateOfYear()
{
    clsDate d;
    d.year = clsInputValidate::readPositiveNumber<int>("Please enter year>0\n");
    d.month = static_cast<monthNumberOfYear>(
        clsInputValidate::readNumberInRange(1, 12, "Please enter month number [1,12]\n"));

    do {
        d.day = clsInputValidate::readNumber<int>("Please enter valid day\n");
        if (d.month == monthNumberOfYear::Feb && !isLeapYear(d.year) && d.day == 29)
            cerr << "Year: " << d.year << " is not a leap year. It does not have Feb 29\n";
    } while (d.day <= 0 || d.day > determineNumberOfDaysInaMonthBasedOnYear(d.year, d.month));

    return d;
}

// Date Comparison
bool clsDate::isDate1EqualsDate2(clsDate d1, clsDate d2)
{
    return d1.year == d2.year && d1.month == d2.month && d1.day == d2.day;
}

bool clsDate::isDate1EqualsDate2(clsDate d2)
{
    return isDate1EqualsDate2(*this, d2);
}

bool clsDate::isLastDayInMonth(clsDate d)
{
    return d.day == determineNumberOfDaysInaMonthBasedOnYear(d.year, d.month);
}

bool clsDate::isLastDayInMonth()
{
    return isLastDayInMonth(*this);
}

bool clsDate::isLastMonthInYear(clsDate d)
{
    return d.month == monthNumberOfYear::Dec;
}

bool clsDate::isLastMonthInYear()
{
    return isLastMonthInYear(*this);
}

// Calendar Printing
void clsDate::printMonthCalenderHeader(monthNumberOfYear month)
{
    cout << "___________" << getMonthOfYearString(static_cast<int>(month)) << "___________" << endl;
    cout << setw(3) << "Sun" << " " << setw(3) << "Mon" << " " << setw(3) << "Tue"
        << " " << setw(3) << "Wed" << " " << setw(3) << "Thu" << " " << setw(3) << "Fri"
        << " " << setw(3) << "Sat" << endl;
}

void clsDate::printMonthCalenderHeader()
{
    printMonthCalenderHeader(month);
}

// Year Calculations
short clsDate::determineNumberOfDaysBasedOnYear(short year)
{
    return isLeapYear(year) ? 366 : 365;
}

short clsDate::determineNumberOfDaysBasedOnYear()
{
    return determineNumberOfDaysBasedOnYear(year);
}

unsigned long long clsDate::determineNumberOfHoursBasedOnYear(short year)
{
    return static_cast<unsigned long long>(determineNumberOfDaysBasedOnYear(year)) * 24;
}

unsigned long long clsDate::determineNumberOfHoursBasedOnYear()
{
    return determineNumberOfHoursBasedOnYear(year);
}

unsigned long long clsDate::determineNumberOfMinutesInaYear(short year)
{
    return determineNumberOfHoursBasedOnYear(year) * 60;
}

unsigned long long clsDate::determineNumberOfMinutesInaYear()
{
    return determineNumberOfMinutesInaYear(year);
}

unsigned long long clsDate::determineNumberOfSecondsBasedOnYear(short year)
{
    return determineNumberOfMinutesInaYear(year) * 60;
}

unsigned long long clsDate::determineNumberOfSecondsBasedOnYear()
{
    return determineNumberOfSecondsBasedOnYear(year);
}

// Month Calculations
unsigned long long clsDate::determineNumberOfHoursInMonthBasedOnYear(int year, monthNumberOfYear month)
{
    return static_cast<unsigned long long>(determineNumberOfDaysInaMonthBasedOnYear(year, month)) * 24;
}

unsigned long long clsDate::determineNumberOfHoursInMonthBasedOnYear()
{
    return determineNumberOfHoursInMonthBasedOnYear(year, month);
}

unsigned long long clsDate::determineNumberOfMinutesInMonthBasedOnYear(int year, monthNumberOfYear month)
{
    return determineNumberOfHoursInMonthBasedOnYear(year, month) * 60;
}

unsigned long long clsDate::determineNumberOfMinutesInMonthBasedOnYear()
{
    return determineNumberOfMinutesInMonthBasedOnYear(year, month);
}

unsigned long long clsDate::determineNumberOfSecondsInMonthBasedOnYear(int year, monthNumberOfYear month)
{
    return determineNumberOfMinutesInMonthBasedOnYear(year, month) * 60;
}

unsigned long long clsDate::determineNumberOfSecondsInMonthBasedOnYear()
{
    return determineNumberOfSecondsInMonthBasedOnYear(year, month);
}

// Date Display
void clsDate::printSpecificDateFormatted(short day, monthNumberOfYear month, int year, string delimeter)
{
    cout << "Date: \t" << day << delimeter << static_cast<int>(month) << delimeter << year << endl;
}

void clsDate::printSpecificDateFormatted(string delimeter)
{
    printSpecificDateFormatted(day, month, year, delimeter);
}

// Day Calculation (Zeller's Congruence)
dayNumberOfWeek clsDate::determineDayBasedOnDate(short day, monthNumberOfYear month, int year)
{
    int a = (14 - static_cast<int>(month)) / 12;
    int y = year - a;
    int m = static_cast<int>(month) + (12 * a) - 2;
    int d = (day + y + (y / 4) - (y / 100) + (y / 400) + (31 * m / 12)) % 7;
    return static_cast<dayNumberOfWeek>(d);
}

dayNumberOfWeek clsDate::determineDayBasedOnDate()
{
    return determineDayBasedOnDate(day, month, year);
}

dayNumberOfWeek clsDate::determineDayBasedOnDate(clsDate date)
{
    return determineDayBasedOnDate(date.day, date.month, date.year);
}

string clsDate::computeDayOrderAndNameBasedOnDate(short day, monthNumberOfYear month, int year)
{
    printSpecificDateFormatted(day, month, year);
    dayNumberOfWeek dayOfWeek = determineDayBasedOnDate(day, month, year);

    const string days[] = { "Sunday", "Monday", "Tuesday", "Wednesday",
                          "Thursday", "Friday", "Saturday" };
    const string abbr[] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };

    cout << "Day Order: " << static_cast<int>(dayOfWeek) << endl;
    cout << "Day Name: " << days[static_cast<int>(dayOfWeek)] << endl;
    return abbr[static_cast<int>(dayOfWeek)];
}

string clsDate::computeDayOrderAndNameBasedOnDate()
{
    return computeDayOrderAndNameBasedOnDate(day, month, year);
}

// Calendar Printing
void clsDate::printMonthCalender(monthNumberOfYear month, int year)
{
    printMonthCalenderHeader(month);
    short startFrom = static_cast<short>(determineDayBasedOnDate(1, month, year));
    int numOfDays = determineNumberOfDaysInaMonthBasedOnYear(year, month);
    unsigned counter = 1;

    for (short i = 0; i < 6; i++) // 6 weeks max to cover all cases
    {
        for (short j = 0; j < 7; j++)
        {
            if ((i == 0 && j < startFrom) || counter > numOfDays)
                cout << setw(3) << "   " << " ";
            else
                cout << setw(3) << counter++ << " ";
        }
        cout << endl;
        if (counter > numOfDays) break;
    }
    cout << "_____________________________\n";
}

void clsDate::printMonthCalender()
{
    printMonthCalender(month, year);
}

void clsDate::printYearCalendar(int year)
{
    printYearCalenderHeader(year);
    for (short i = 1; i <= 12; i++)
    {
        printMonthCalender(static_cast<monthNumberOfYear>(i), year);
        cout << endl << endl;
    }
}

void clsDate::printYearCalendar()
{
    printYearCalendar(year);
}

// Days Calculation
short clsDate::calculateNumberOfDaysPassedSinceTheBeginningOfTheYear(short day, monthNumberOfYear month, int year)
{
    short counter = 0;
    for (short i = 1; i < static_cast<short>(month); i++)
        counter += determineNumberOfDaysInaMonthBasedOnYear(year, static_cast<monthNumberOfYear>(i));
    return counter + day;
}

short clsDate::calculateNumberOfDaysPassedSinceTheBeginningOfTheYear()
{
    return calculateNumberOfDaysPassedSinceTheBeginningOfTheYear(day, month, year);
}

string clsDate::generateDateOfYearString(clsDate d, string delimeter)
{
    return to_string(d.day) + delimeter + to_string(static_cast<int>(d.month)) + delimeter + to_string(d.year);
}

string clsDate::generateDateOfYearString(string delimeter)
{
    return generateDateOfYearString(*this, delimeter);
}

clsDate clsDate::determineDateOfYearBasedOnDayCountNumber(short dayCountNum, int year)
{
    if (dayCountNum < 1 || dayCountNum > 366)
        throw invalid_argument("Year can have 365 or 366 days!");

    short remainingDays = dayCountNum;
    monthNumberOfYear currentMonth = monthNumberOfYear::Jan;

    while (remainingDays > determineNumberOfDaysInaMonthBasedOnYear(year, currentMonth))
    {
        remainingDays -= determineNumberOfDaysInaMonthBasedOnYear(year, currentMonth);
        currentMonth = static_cast<monthNumberOfYear>(static_cast<short>(currentMonth) + 1);
    }

    return clsDate(remainingDays, currentMonth, year);
}

clsDate clsDate::determineDateOfYearBasedOnDayCountNumber(short dayCountNum)
{
    return determineDateOfYearBasedOnDayCountNumber(dayCountNum, year);
}

// Time Conversion Utilities
string clsDate::convertHoursToWeeks(double hours)
{
    return to_string((hours / 24.0) / 7.0) + " Weeks\n";
}

string clsDate::convertHoursToDays(double hours)
{
    return to_string(hours / 24.0) + " Days\n";
}

string clsDate::convertDaysToWeeks(double days)
{
    return to_string(days / 7.0) + " Weeks\n";
}

// Task Duration Functions
stTaskDuration clsDate::readTaskDurationInfo()
{
    stTaskDuration task;
    task.seconds = clsInputValidate::readNonNegativeNumber<int>("Enter number of seconds>=0\n");
    task.minutes = clsInputValidate::readNonNegativeNumber<int>("Enter number of minutes>=0\n");
    task.hours = clsInputValidate::readNonNegativeNumber<int>("Enter number of hours>=0\n");
    task.days = clsInputValidate::readNonNegativeNumber<int>("Enter number of days >=0\n");
    return task;
}

unsigned long long clsDate::computerTotalNumberOfSecondsInTask(const stTaskDuration task)
{
    return task.seconds + task.minutes * 60ULL + task.hours * 3600ULL + task.days * 86400ULL;
}

stTaskDuration clsDate::secondsToTaskDuration(unsigned long long seconds)
{
    stTaskDuration task;
    const unsigned long long secondsPerMinute = 60;
    const unsigned long long secondsPerHour = 3600;
    const unsigned long long secondsPerDay = 86400;

    task.days = seconds / secondsPerDay;
    seconds %= secondsPerDay;
    task.hours = seconds / secondsPerHour;
    seconds %= secondsPerHour;
    task.minutes = seconds / secondsPerMinute;
    task.seconds = seconds % secondsPerMinute;

    return task;
}

string clsDate::GenerateTaskDurationDetails(const stTaskDuration& T)
{
    return to_string(T.days) + ":" + to_string(T.hours) + ":" +
        to_string(T.minutes) + ":" + to_string(T.seconds);
}

// Day and Month Utilities
dayNumberOfWeek clsDate::determineDayBasedOnNumber(short dayNum)
{
    return clsInputValidate::validateNumberInRange<short>(dayNum, 0, 6) ?
        static_cast<dayNumberOfWeek>(dayNum) : dayNumberOfWeek::sunday;
}

string clsDate::GetdayOfWeekResult(short dayNum)
{
    const string days[] = { "Sunday", "Monday", "Tuesday", "Wednesday",
                          "Thursday", "Friday", "Saturday" };
    return days[static_cast<int>(determineDayBasedOnNumber(dayNum))] + "\n";
}

monthNumberOfYear clsDate::determineMonthBasedOnNumber(short monthNum)
{
    return clsInputValidate::validateNumberInRange<short>(monthNum, 1, 12) ?
        static_cast<monthNumberOfYear>(monthNum) : monthNumberOfYear::Jan;
}

// Date Arithmetic - Adding
clsDate clsDate::DateAddDays(short Days, clsDate Date)
{
    short remainingDays = Days + calculateNumberOfDaysPassedSinceTheBeginningOfTheYear(Date.day, Date.month, Date.year);
    Date.month = monthNumberOfYear::Jan;

    while (true)
    {
        short monthDays = determineNumberOfDaysInaMonthBasedOnYear(Date.year, Date.month);
        if (remainingDays > monthDays)
        {
            remainingDays -= monthDays;
            short nextMonth = static_cast<short>(Date.month) + 1;
            if (nextMonth > 12)
            {
                Date.year++;
                Date.month = monthNumberOfYear::Jan;
            }
            else
            {
                Date.month = static_cast<monthNumberOfYear>(nextMonth);
            }
        }
        else
        {
            Date.day = remainingDays;
            break;
        }
    }
    return Date;
}

void clsDate::DateAddDays(short Days)
{
    *this = DateAddDays(Days, *this);
}

// Date Comparison
bool clsDate::isDate1LessThanDate2(clsDate d1, clsDate d2)
{
    if (d1.year != d2.year) return d1.year < d2.year;
    if (d1.month != d2.month) return d1.month < d2.month;
    return d1.day < d2.day;
}

bool clsDate::isDate1LessThanDate2(clsDate d2)
{
    return isDate1LessThanDate2(*this, d2);
}

// Date Increment
clsDate clsDate::increaseDateByOne(clsDate d)
{
    if (isLastDayInMonth(d))
    {
        d.day = 1;
        if (isLastMonthInYear(d))
        {
            d.month = monthNumberOfYear::Jan;
            d.year++;
        }
        else
        {
            d.month = static_cast<monthNumberOfYear>(static_cast<short>(d.month) + 1);
        }
    }
    else
    {
        d.day++;
    }
    return d;
}

void clsDate::increaseDateByOne()
{
    *this = increaseDateByOne(*this);
}

// Increment by various periods
clsDate clsDate::IncreaseDateByXDays(clsDate d, int days)
{
    for (int i = 0; i < days; i++)
        d = increaseDateByOne(d);
    return d;
}

void clsDate::IncreaseDateByXDays(int days)
{
    *this = IncreaseDateByXDays(*this, days);
}

clsDate clsDate::IncreaseDateByOneWeek(clsDate d)
{
    return IncreaseDateByXDays(d, 7);
}

void clsDate::IncreaseDateByOneWeek()
{
    *this = IncreaseDateByOneWeek(*this);
}

clsDate clsDate::IncreaseDateByXWeeks(clsDate d, int weeks)
{
    return IncreaseDateByXDays(d, weeks * 7);
}

void clsDate::IncreaseDateByXWeeks(int weeks)
{
    *this = IncreaseDateByXWeeks(*this, weeks);
}

clsDate clsDate::IncreaseDateByOneMonth(clsDate d)
{
    if (d.month == monthNumberOfYear::Dec)
    {
        d.month = monthNumberOfYear::Jan;
        d.year++;
    }
    else
    {
        d.month = static_cast<monthNumberOfYear>(static_cast<short>(d.month) + 1);
    }

    short daysInNewMonth = determineNumberOfDaysInaMonthBasedOnYear(d.year, d.month);
    if (d.day > daysInNewMonth)
        d.day = daysInNewMonth;

    return d;
}

void clsDate::IncreaseDateByOneMonth()
{
    *this = IncreaseDateByOneMonth(*this);
}

clsDate clsDate::IncreaseDateByXMonths(clsDate d, int months)
{
    for (int i = 0; i < months; i++)
        d = IncreaseDateByOneMonth(d);
    return d;
}

void clsDate::IncreaseDateByXMonths(int months)
{
    *this = IncreaseDateByXMonths(*this, months);
}

clsDate clsDate::IncreaseDateByOneYear(clsDate d)
{
    d.year++;
    short daysInMonth = determineNumberOfDaysInaMonthBasedOnYear(d.year, d.month);
    if (d.day > daysInMonth)
        d.day = daysInMonth;
    return d;
}

void clsDate::IncreaseDateByOneYear()
{
    *this = IncreaseDateByOneYear(*this);
}

clsDate clsDate::IncreaseDateByXYears(clsDate d, int years)
{
    d.year += years;
    short daysInMonth = determineNumberOfDaysInaMonthBasedOnYear(d.year, d.month);
    if (d.day > daysInMonth)
        d.day = daysInMonth;
    return d;
}

void clsDate::IncreaseDateByXYears(int years)
{
    *this = IncreaseDateByXYears(*this, years);
}

clsDate clsDate::IncreaseDateByOneDecade(clsDate d)
{
    return IncreaseDateByXYears(d, 10);
}

void clsDate::IncreaseDateByOneDecade()
{
    *this = IncreaseDateByOneDecade(*this);
}

clsDate clsDate::IncreaseDateByXDecades(clsDate d, int numberOfDecades)
{
    return IncreaseDateByXYears(d, 10 * numberOfDecades);
}

void clsDate::IncreaseDateByXDecades(int numberOfDecades)
{
    *this = IncreaseDateByXDecades(*this, numberOfDecades);
}

clsDate clsDate::IncreaseDateByOneCentury(clsDate d)
{
    return IncreaseDateByXYears(d, 100);
}

void clsDate::IncreaseDateByOneCentury()
{
    *this = IncreaseDateByOneCentury(*this);
}

clsDate clsDate::IncreaseDateByOneMillennium(clsDate d)
{
    return IncreaseDateByXYears(d, 1000);
}

void clsDate::IncreaseDateByOneMillennium()
{
    *this = IncreaseDateByOneMillennium(*this);
}

// Date Decrement
clsDate clsDate::decreaseDateByOne(clsDate d)
{
    if (d.day == 1)
    {
        if (d.month == monthNumberOfYear::Jan)
        {
            d.day = 31;
            d.month = monthNumberOfYear::Dec;
            d.year--;
        }
        else if (d.month == monthNumberOfYear::Mar)
        {
            d.month = monthNumberOfYear::Feb;
            d.day = isLeapYear(d.year) ? 29 : 28;
        }
        else
        {
            d.month = static_cast<monthNumberOfYear>(static_cast<short>(d.month) - 1);
            d.day = determineNumberOfDaysInaMonthBasedOnYear(d.year, d.month);
        }
    }
    else
    {
        d.day--;
    }
    return d;
}

void clsDate::decreaseDateByOne()
{
    *this = decreaseDateByOne(*this);
}

// Decrement by various periods
clsDate clsDate::decreaseDateByXDays(clsDate d, int days)
{
    for (int i = 0; i < days; i++)
        d = decreaseDateByOne(d);
    return d;
}

void clsDate::decreaseDateByXDays(int days)
{
    *this = decreaseDateByXDays(*this, days);
}

clsDate clsDate::decreaseDateByOneWeek(clsDate d)
{
    return decreaseDateByXDays(d, 7);
}

void clsDate::decreaseDateByOneWeek()
{
    *this = decreaseDateByOneWeek(*this);
}

clsDate clsDate::decreaseDateByXWeeks(clsDate d, int weeks)
{
    return decreaseDateByXDays(d, weeks * 7);
}

void clsDate::decreaseDateByXWeeks(int weeks)
{
    *this = decreaseDateByXWeeks(*this, weeks);
}

clsDate clsDate::decreaseDateByOneMonth(clsDate d)
{
    if (d.month == monthNumberOfYear::Jan)
    {
        d.month = monthNumberOfYear::Dec;
        d.year--;
    }
    else
    {
        d.month = static_cast<monthNumberOfYear>(static_cast<short>(d.month) - 1);
    }

    short daysInMonth = determineNumberOfDaysInaMonthBasedOnYear(d.year, d.month);
    if (d.day > daysInMonth)
        d.day = daysInMonth;

    return d;
}

void clsDate::decreaseDateByOneMonth()
{
    *this = decreaseDateByOneMonth(*this);
}

clsDate clsDate::decreaseDateByXMonths(clsDate d, int months)
{
    for (int i = 0; i < months; i++)
        d = decreaseDateByOneMonth(d);
    return d;
}

void clsDate::decreaseDateByXMonths(int months)
{
    *this = decreaseDateByXMonths(*this, months);
}

clsDate clsDate::decreaseDateByOneYear(clsDate d)
{
    d.year--;
    short daysInMonth = determineNumberOfDaysInaMonthBasedOnYear(d.year, d.month);
    if (d.day > daysInMonth)
        d.day = daysInMonth;
    return d;
}

void clsDate::decreaseDateByOneYear()
{
    *this = decreaseDateByOneYear(*this);
}

clsDate clsDate::decreaseDateByXYears(clsDate d, int years)
{
    d.year -= years;
    short daysInMonth = determineNumberOfDaysInaMonthBasedOnYear(d.year, d.month);
    if (d.day > daysInMonth)
        d.day = daysInMonth;
    return d;
}

void clsDate::decreaseDateByXYears(int years)
{
    *this = decreaseDateByXYears(*this, years);
}

clsDate clsDate::decreaseDateByOneDecade(clsDate d)
{
    return decreaseDateByXYears(d, 10);
}

void clsDate::decreaseDateByOneDecade()
{
    *this = decreaseDateByOneDecade(*this);
}

clsDate clsDate::decreaseDateByXDecades(clsDate d, int decades)
{
    return decreaseDateByXYears(d, 10 * decades);
}

void clsDate::decreaseDateByXDecades(int decades)
{
    *this = decreaseDateByXDecades(*this, decades);
}

clsDate clsDate::decreaseDateByOneCentury(clsDate d)
{
    return decreaseDateByXYears(d, 100);
}

void clsDate::decreaseDateByOneCentury()
{
    *this = decreaseDateByOneCentury(*this);
}

clsDate clsDate::decreaseDateByOneMillenium(clsDate d)
{
    return decreaseDateByXYears(d, 1000);
}

void clsDate::decreaseDateByOneMillenium()
{
    *this = decreaseDateByOneMillenium(*this);
}

// Date Difference Calculation
int clsDate::calculateDifferenceBetweenTwoDates(clsDate d1, clsDate d2, bool includesEndDay)
{
    bool isSwap = false;
    if (isDate1LessThanDate2(d2, d1))
    {
        swap(d1, d2);
        isSwap = true;
    }

    int days = 0;
    while (isDate1LessThanDate2(d1, d2))
    {
        days++;
        d1 = increaseDateByOne(d1);
    }

    if (includesEndDay) days++;

    return isSwap ? -days : days;
}

int clsDate::calculateDifferenceBetweenTwoDates(clsDate d2, bool includesEndDay)
{
    return calculateDifferenceBetweenTwoDates(*this, d2, includesEndDay);
}

int clsDate::calculateYourAgeInDays(clsDate d1)
{
    return calculateDifferenceBetweenTwoDates(d1, getSystemDate(), true);
}

int clsDate::calculateYourAgeInDays()
{
    return calculateYourAgeInDays(*this);
}

// Week and Business Day Calculations
bool clsDate::IsEndOfWeek(clsDate d)
{
    return determineDayBasedOnDate(d) == dayNumberOfWeek::saturday;
}

bool clsDate::IsEndOfWeek()
{
    return IsEndOfWeek(*this);
}

bool clsDate::isWeekEnd(clsDate d)
{
    dayNumberOfWeek day = determineDayBasedOnDate(d);
    return day == dayNumberOfWeek::friday || day == dayNumberOfWeek::saturday;
}

bool clsDate::isWeekEnd()
{
    return isWeekEnd(*this);
}

bool clsDate::isBusinessDay(clsDate d)
{
    return !isWeekEnd(d);
}

bool clsDate::isBusinessDay()
{
    return isBusinessDay(*this);
}

// Days Until Calculations
short clsDate::countNumberOfDaysUntilTheEndOfWeek(clsDate d)
{
    short counter = 0;
    while (determineDayBasedOnDate(d) != dayNumberOfWeek::saturday)
    {
        counter++;
        d = increaseDateByOne(d);
    }
    return counter;
}

short clsDate::countNumberOfDaysUntilTheEndOfWeek()
{
    return countNumberOfDaysUntilTheEndOfWeek(*this);
}

short clsDate::countNumberOfDaysUntilTheEndOfMonth(clsDate d)
{
    short counter = 0;
    short totalDays = determineNumberOfDaysInaMonthBasedOnYear(d.year, d.month);
    while (d.day < totalDays)
    {
        counter++;
        d = increaseDateByOne(d);
    }
    return counter;
}

short clsDate::countNumberOfDaysUntilTheEndOfMonth()
{
    return countNumberOfDaysUntilTheEndOfMonth(*this);
}

short clsDate::countNumberOfDaysUntilTheEndOfYear(clsDate d)
{
    return determineNumberOfDaysBasedOnYear(d.year) - calculateNumberOfDaysPassedSinceTheBeginningOfTheYear(d.day, d.month, d.year);
}

short clsDate::countNumberOfDaysUntilTheEndOfYear()
{
    return countNumberOfDaysUntilTheEndOfYear(*this);
}

// Vacation Calculations
short clsDate::calculateNumberOfActualVacationDays(clsDate dateFrom, clsDate dateTo)
{
    if (!isDate1LessThanDate2(dateFrom, dateTo))
        throw invalid_argument("Vacation Start Date is Invalid according to the given End Date\n");

    string fromDay = computeDayOrderAndNameBasedOnDate(dateFrom.day, dateFrom.month, dateFrom.year);
    string toDay = computeDayOrderAndNameBasedOnDate(dateTo.day, dateTo.month, dateTo.year);

    printf("Vacation Starts: %s, %d/%d/%d\n", fromDay.c_str(), dateFrom.day, static_cast<int>(dateFrom.month), dateFrom.year);
    printf("Vacation Ends: %s , %d/%d/%d\n", toDay.c_str(), dateTo.day, static_cast<int>(dateTo.month), dateTo.year);

    short counter = 0;
    while (isDate1LessThanDate2(dateFrom, dateTo))
    {
        if (!isWeekEnd(dateFrom))
            counter++;
        dateFrom = increaseDateByOne(dateFrom);
    }
    return counter;
}

clsDate clsDate::calculateVacationReturnDate(clsDate startDate, int numOfVacationDays)
{
    if (numOfVacationDays < 0)
        throw invalid_argument("Number of Vacation Days is Invalid!\n");

    while (numOfVacationDays > 0)
    {
        if (!isWeekEnd(startDate))
            numOfVacationDays--;
        startDate = increaseDateByOne(startDate);
    }
    return startDate;
}

// Date Comparison
bool clsDate::isDate1AfterDate2(clsDate date1, clsDate date2)
{
    return !isDate1LessThanDate2(date1, date2) && !isDate1EqualsDate2(date1, date2);
}

bool clsDate::isDate1AfterDate2(clsDate date2)
{
    return isDate1AfterDate2(*this, date2);
}

equalityStates clsDate::compareTwoDatesResult(clsDate date1, clsDate date2)
{
    if (isDate1EqualsDate2(date1, date2)) return equalityStates::equal;
    return isDate1LessThanDate2(date1, date2) ? equalityStates::before : equalityStates::after;
}

equalityStates clsDate::compareTwoDatesResult(clsDate date2)
{
    return compareTwoDatesResult(*this, date2);
}

// Date Validation
bool clsDate::isDateValid(clsDate d)
{
    return d.day > 0 &&
        d.day <= determineNumberOfDaysInaMonthBasedOnYear(d.year, d.month) &&
        clsInputValidate::validateNumberInRange<short>(static_cast<short>(d.month), 1, 12);
}

bool clsDate::isDateValid()
{
    return isDateValid(*this);
}

// Date Formatting
string clsDate::FormateDate(clsDate Date, string DateFormat)
{
    string result = DateFormat;
    result = ReplaceWordInString(result, "dd", to_string(Date.day));
    result = ReplaceWordInString(result, "mm", to_string(static_cast<int>(Date.month)));
    result = ReplaceWordInString(result, "yyyy", to_string(Date.year));
    return result;
}

string clsDate::FormateDate(string DateFormat)
{
    return FormateDate(*this, DateFormat);
}

// Output
void clsDate::Print(string delimeter)
{
    cout << day << delimeter << static_cast<int>(month) << delimeter << year << endl;
}
string clsDate::getSystemDateTimeString()
{
    time_t t= time(0);
    tm* now = localtime(&t);
    short day, month, year, hour, minute, second;
    year = now->tm_year + 1900;
    month = now->tm_mon + 1;
    day = now->tm_mday;
    hour = now->tm_hour;
    minute = now->tm_min;
    second = now->tm_sec;
    return (to_string(day) + "/" + to_string(month) + "/"
        + to_string(year) + " - " + to_string(hour) + ":"
        + to_string(minute) + ":" + to_string(second));
}