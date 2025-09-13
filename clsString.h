#pragma once
#include <iostream>
#include <vector>
#include <unordered_set>
#include <string>

using namespace std;

enum whatToCount {
    LowerCaseEnglishLetters = 1,
    upperCaseEnglishLetters = 2,
    All = 3
};

class clsString
{
private:
    string _value;
    long long reverseNumber(int n);

public:
    clsString();
    clsString(string str);

    void setString(string str);
    string getString();

    static string ToLowerCaseString(string& str);
    void ToLowerCaseString();

    static void printLetterFromAtoZ();
    static void printFirstLetterOfEachWord(string text);
    void printFirstLetterOfEachWord();

    static void upperFirstLetterOfEachWord(string& text);
    void upperFirstLetterOfEachWord();

    static void LowerFirstLetterOfEachWord(string& text);
    void LowerFirstLetterOfEachWord();

    static void upperCaseAllEnglishLettersInAGivenString(string& text);
    void upperCaseAllEnglishLettersInAGivenString();

    static string LowerCaseAllEnglishLettersInAGivenString(string& text);
    string LowerCaseAllEnglishLettersInAGivenString();

    static void invertAnEnglishLetterCase(char& letter);
    static void invertEachEnglishLetterCaseInAGivenString(string& text);
    void invertEachEnglishLetterCaseInAGivenString();

    static unsigned countLowerCaseEnglishLettersInAGivenText(const string& text);
    unsigned countLowerCaseEnglishLettersInAGivenText();

    static unsigned counterUpperCaseEnglishLettersInAGivenText(const string& text);
    unsigned counterUpperCaseEnglishLettersInAGivenText();

    static unsigned countNumberOfEnglishLettersInAGivenString(const string& text);
    unsigned countNumberOfEnglishLettersInAGivenString();

    static unsigned countLetters(const string& text, whatToCount choice);
    unsigned countLetters(whatToCount choice);

    static unsigned countNumberOfRepititionsOfACharacterInAGivenString(const string& text, const char character);
    unsigned countNumberOfRepititionsOfACharacterInAGivenString(const char character);

    static unsigned countNumberOfAnEnglishLetterRepititionsInAGivenString(const string& text, const char letter, const bool matchCase);
    unsigned countNumberOfAnEnglishLetterRepititionsInAGivenString(const char letter, const bool matchCase);

    static unsigned countNumberOfVowelsInAGivenString(const string& text);
    unsigned countNumberOfVowelsInAGivenString();

    static void printAllLettersAreVowelsInAGivenString(const string& text);
    void printAllLettersAreVowelsInAGivenString();

    static void printEachWordInString(string str);
    void printEachWordInString();

    static unsigned countNumberOfWordsInString(string text);
    unsigned countNumberOfWordsInString();

    static vector<string> splitStringIntoWordsAndStoreToVector(string text, string delimeter="/");

    static string trimLeft(string text);
    void trimLeft();

    static string trimRight(string text);
    void trimRight();

    static string trimBoth(string text);
    void trimBoth();

    static string joinVectorStringElementsIntoString(const vector<string>& vec, const string delimeter);
    string joinStringArrayElementsIntoString(const string arrOfStrings[], int length, const string delimeter);

    static string ReverseWordsInString(string s1);
    void ReverseWordsInString();

    static string replaceWordsInAGivenString(string text, string replaceFrom, string replaceTo, bool matchCase);
    void replaceWordsInAGivenString(string replaceFrom, string replaceTo, bool matchCase);

    static void removePauncuationFromString(string& s1);
    void removePauncuationFromString();
};
