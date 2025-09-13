#pragma once
#include <iostream>
#include <vector>
#include <unordered_set>
#include "clsString.h"
#include "clsInputValidate.h"
using namespace std;

long long clsString::reverseNumber(int n)
{
    bool isNegative = false;
    if (n < 0)
        isNegative = true;
    long long copy = std::abs(static_cast<long long>(n));
    long long reversedNumber = 0;
    while (copy > 0)
    {
        reversedNumber = (reversedNumber * 10) + (copy % 10);
        copy /= 10;
    }
    return isNegative ? -1 * reversedNumber : reversedNumber;
}

clsString::clsString()
{
    _value = "";
}

clsString::clsString(string str)
{
    _value = str;
}

void clsString::setString(string str)
{
    _value = str;
}

string clsString::getString()
{
    return _value;
}

string clsString::ToLowerCaseString(string& str)
{
    for (int i = 0; i < str.length(); i++)
    {
        if (clsInputValidate::isUpperAlphabetical(str[i]))
        {
            str[i] = tolower(str[i]);
        }
    }
    return str;
}

void clsString::ToLowerCaseString()
{
    this->_value = ToLowerCaseString(this->_value);
}

void clsString::printLetterFromAtoZ()
{
    for (short i = 65; i <= 90; i++)
    {
        cout << char(i) << endl;
    }
}

void clsString::printFirstLetterOfEachWord(string text)
{
    bool isFirstLetter = true;
    for (int i = 0; i < text.length(); i++)
    {
        if (isFirstLetter && text.at(i) != ' ')
        {
            cout << text.at(i) << endl;
        }
        isFirstLetter = (text.at(i) == ' ' ? true : false);
    }
}

void clsString::printFirstLetterOfEachWord()
{
    printFirstLetterOfEachWord(this->_value);
}

void clsString::upperFirstLetterOfEachWord(string& text)
{
    bool firstLetter = true;
    for (int i = 0; i < text.length(); i++)
    {
        if (firstLetter && text.at(i) != ' ')
        {
            if (clsInputValidate::isLowerAlphabetical(text.at(i)))
            {
                text.at(i) = toupper(text.at(i));
            }
        }
        firstLetter = (text.at(i) == ' ' ? true : false);
    }
}

void clsString::upperFirstLetterOfEachWord()
{
    upperFirstLetterOfEachWord(this->_value);
}

void clsString::LowerFirstLetterOfEachWord(string& text)
{
    bool firstLetter = true;
    for (int i = 0; i < text.length(); i++)
    {
        if (firstLetter && text.at(i) != ' ')
        {
            if (clsInputValidate::isUpperAlphabetical(text.at(i)))
            {
                text.at(i) = tolower(text.at(i));
            }
        }
        firstLetter = (text.at(i) == ' ' ? true : false);
    }
}

void clsString::LowerFirstLetterOfEachWord()
{
    LowerFirstLetterOfEachWord(this->_value);
}

void clsString::upperCaseAllEnglishLettersInAGivenString(string& text)
{
    if (text.empty())
    {
        cout << ("String is empty!\n");
        return;
    }
    for (int i = 0; i < text.length(); i++)
    {
        if (clsInputValidate::isLowerAlphabetical(text.at(i)))
        {
            text.at(i) = toupper(text.at(i));
        }
    }
}

void clsString::upperCaseAllEnglishLettersInAGivenString()
{
    upperCaseAllEnglishLettersInAGivenString(this->_value);
}

string clsString::LowerCaseAllEnglishLettersInAGivenString(std::string& text)
{
    if (text.empty())
    {
        cout << ("String is empty!\n");
        return "";
    }
    for (int i = 0; i < text.length(); i++)
    {
        if (clsInputValidate::isUpperAlphabetical(text.at(i)))
        {
            text.at(i) = tolower(text.at(i));
        }
    }
    return text;
}

string clsString::LowerCaseAllEnglishLettersInAGivenString()
{
    this->_value = LowerCaseAllEnglishLettersInAGivenString(this->_value);
    return string(this->_value);
}

void clsString::invertAnEnglishLetterCase(char& letter)
{
    if (clsInputValidate::isLowerAlphabetical(letter))
    {
        letter = toupper(letter);
    }
    else if (clsInputValidate::isUpperAlphabetical(letter))
    {
        letter = tolower(letter);
    }
}

void clsString::invertEachEnglishLetterCaseInAGivenString(std::string& text)
{
    if (text.empty())
    {
        return;
    }
    for (int i = 0; i < text.length(); i++)
    {
        invertAnEnglishLetterCase(text.at(i));
    }
}

void clsString::invertEachEnglishLetterCaseInAGivenString()
{
    invertEachEnglishLetterCaseInAGivenString(this->_value);
}

unsigned clsString::countLowerCaseEnglishLettersInAGivenText(const string& text)
{
    unsigned lowerCaseCounter = 0;
    for (const char& s : text)
    {
        if (clsInputValidate::isLowerAlphabetical(s))
        {
            ++lowerCaseCounter;
        }
    }
    return lowerCaseCounter;
}

unsigned clsString::countLowerCaseEnglishLettersInAGivenText()
{
    return countLowerCaseEnglishLettersInAGivenText(this->_value);
}

unsigned clsString::counterUpperCaseEnglishLettersInAGivenText(const string& text)
{
    unsigned upperCaseCounter = 0;
    for (const char& s : text)
    {
        if (clsInputValidate::isUpperAlphabetical(s))
        {
            ++upperCaseCounter;
        }
    }
    return upperCaseCounter;
}

unsigned clsString::counterUpperCaseEnglishLettersInAGivenText()
{
    return counterUpperCaseEnglishLettersInAGivenText(this->_value);
}

unsigned clsString::countNumberOfEnglishLettersInAGivenString(const string& text)
{
    unsigned EnglishLetterCounter = 0;
    for (const char& s : text)
    {
        if (isalpha(s))
        {
            ++EnglishLetterCounter;
        }
    }
    return EnglishLetterCounter;
}

unsigned clsString::countNumberOfEnglishLettersInAGivenString()
{
    return countNumberOfEnglishLettersInAGivenString(this->_value);
}

unsigned clsString::countLetters(const string& text, whatToCount choice)
{
    unsigned counterBasedOnChoice = 0;
    switch (choice)
    {
    case whatToCount::LowerCaseEnglishLetters:
    {
        counterBasedOnChoice = countLowerCaseEnglishLettersInAGivenText(text);
    }
    break;
    case whatToCount::upperCaseEnglishLetters:
    {
        counterBasedOnChoice = counterUpperCaseEnglishLettersInAGivenText(text);
    }
    break;
    case whatToCount::All: default:
    {
        counterBasedOnChoice = countNumberOfEnglishLettersInAGivenString(text);
    }
    break;
    }
    return counterBasedOnChoice;
}

unsigned clsString::countLetters(whatToCount choice)
{
    return countLetters(this->_value, choice);
}

unsigned clsString::countNumberOfRepititionsOfACharacterInAGivenString(const string& text, const char character)
{
    unsigned characterCounter = 0;
    for (int i = 0; i < text.length(); i++)
    {
        if (text.at(i) == character)
        {
            ++characterCounter;
        }
    }
    return characterCounter;
}

unsigned clsString::countNumberOfRepititionsOfACharacterInAGivenString(const char character)
{
    return countNumberOfRepititionsOfACharacterInAGivenString(this->_value, character);
}

unsigned clsString::countNumberOfAnEnglishLetterRepititionsInAGivenString(const string& text, const char letter, const bool matchCase)
{
    unsigned letterCounter = 0;
    if (!(isalpha(letter)))
    {
        return 0;
    }
    for (const char& s : text)
    {
        if (matchCase)
        {
            if (s == letter)
            {
                ++letterCounter;
            }
        }
        else
        {
            if (tolower(s) == tolower(letter))
            {
                ++letterCounter;
            }
        }
    }
    return letterCounter;
}

unsigned clsString::countNumberOfAnEnglishLetterRepititionsInAGivenString(const char letter, const bool matchCase)
{
    return countNumberOfAnEnglishLetterRepititionsInAGivenString(this->_value, letter, matchCase);
}

unsigned clsString::countNumberOfVowelsInAGivenString(const string& text)
{
    unsigned vowelCount = 0;
    for (const char& s : text)
    {
        if (clsInputValidate::isVowel(s))
            ++vowelCount;
    }
    return vowelCount;
}

unsigned clsString::countNumberOfVowelsInAGivenString()
{
    return countNumberOfVowelsInAGivenString(this->_value);
}

void clsString::printAllLettersAreVowelsInAGivenString(const string& text)
{
    vector<char> vowels;
    for (const char& s : text)
    {
        if (clsInputValidate::isVowel(s))
            vowels.push_back(s);
    }
    unordered_set<char> removeVowelsDuplicates(vowels.begin(), vowels.end());
    for (char a : removeVowelsDuplicates)
    {
        cout << a << endl;
    }
}

void clsString::printAllLettersAreVowelsInAGivenString()
{
    printAllLettersAreVowelsInAGivenString(this->_value);
}

void clsString::printEachWordInString(std::string str)
{
    string delimeter = " ", sWord = "";
    while (str.find(delimeter) != string::npos)
    {
        int pos = str.find(delimeter);
        sWord = str.substr(0, pos);
        if (sWord != "")
        {
            cout << sWord << endl;
        }
        str.erase(0, pos + delimeter.length());
    }
    if (str != "")
    {
        cout << str << endl;
    }
}

void clsString::printEachWordInString()
{
    printEachWordInString(this->_value);
}

unsigned clsString::countNumberOfWordsInString(std::string text)
{
    unsigned wordCounter = 0;   string delimeter = " ", sWord = "";
    while (text.find(delimeter) != std::string::npos)
    {
        size_t pos = text.find(delimeter);
        sWord = text.substr(0, pos);
        if (sWord != "")
        {
            ++wordCounter;
        }
        text.erase(0, pos + delimeter.length());
    }
    if (text != "")
    {
        ++wordCounter;
    }
    return wordCounter;
}

unsigned clsString::countNumberOfWordsInString()
{
    return countNumberOfWordsInString(this->_value);
}

vector<std::string> clsString::splitStringIntoWordsAndStoreToVector(string text, string delimeter)
{
    vector<string> strVector; size_t pos; string sWord;
    while ((pos = text.find(delimeter)) != std::string::npos)
    {
        sWord = text.substr(0, pos);
        if (sWord != "")
        {
            strVector.push_back(sWord);
        }
        text.erase(0, pos + delimeter.length());
    }
    if (text != "")
    {
        strVector.push_back(text);
    }
    return strVector;
}

string clsString::trimLeft(std::string text)
{
    for (int i = 0; i < text.length(); i++)
    {
        if (text.at(i) != ' ')
        {
            return text.substr(i, text.length() - i);
        }
    }
    return "";
}

void clsString::trimLeft()
{
    this->_value = trimLeft(this->_value);
}

string clsString::trimRight(std::string text)
{
    for (int i = text.length() - 1; i >= 0; i--)
    {
        if (text.at(i) != ' ')
        {
            return text.substr(0, i + 1);
        }
    }
    return "";
}

void clsString::trimRight()
{
    this->_value = trimRight(this->_value);
}

string clsString::trimBoth(std::string text)
{
    return trimRight(trimLeft(text));
}

void clsString::trimBoth()
{
    this->_value = trimLeft(trimRight(this->_value));
}

string clsString::joinVectorStringElementsIntoString(const vector<string>& vec, const string delimeter)
{
    string v;
    for (const string& str : vec)
    {
        v.append(str);
        v.append(delimeter);
    }
    return v.substr(0, v.length() - delimeter.length());
}

string clsString::joinStringArrayElementsIntoString(const string arrOfStrings[], int length, const string delimeter)
{
    if (length <= 0)
        throw std::invalid_argument("Cannot accept non positive matrix size\n");
    string str = "";
    for (int i = 0; i < length; i++)
    {
        str.append(arrOfStrings[i]);
        str.append(delimeter);
    }
    return str.substr(0, (str.length() - delimeter.length()));
}

std::string clsString::ReverseWordsInString(std::string s1)
{
    std::vector<std::string> tempVec = splitStringIntoWordsAndStoreToVector(s1, " ");
    std::string rev;

    for (auto it = tempVec.rbegin(); it != tempVec.rend(); ++it)
    {
        rev.append(*it);
        if (it + 1 != tempVec.rend())
            rev.append(" ");
    }

    return rev;
}

void clsString::ReverseWordsInString()
{
    this->_value = ReverseWordsInString(this->_value);
}

string clsString::replaceWordsInAGivenString(std::string text, string replaceFrom, string replaceTo, bool matchCase)
{
    std::vector<std::string> tempVec = splitStringIntoWordsAndStoreToVector(text, " ");
    for (string& str : tempVec)
    {
        if (matchCase) {
            if (str == replaceFrom)
                str = replaceTo;
        }
        else
        {
            if (LowerCaseAllEnglishLettersInAGivenString(str) == LowerCaseAllEnglishLettersInAGivenString(replaceFrom))
                str = replaceTo;
        }
    }
    const string delimeter = " ";
    string newString = joinVectorStringElementsIntoString(tempVec, delimeter);
    return newString;
}

void clsString::replaceWordsInAGivenString(string replaceFrom, string replaceTo, bool matchCase)
{
    this->_value = replaceWordsInAGivenString(this->_value, replaceFrom, replaceTo, matchCase);
}

void clsString::removePauncuationFromString(string& s1)
{
    for (int i = 0; i < s1.length(); i++)
    {
        if (ispunct(s1.at(i)))
        {
            s1.erase(i, 1);
            i--;
        }
    }
}

void clsString::removePauncuationFromString()
{
    removePauncuationFromString(this->_value);
}