#pragma once
//﻿#ifndef USER_INPUT_UTIL_H
//#define USER_INPUT_UTIL_H

#include <sstream>
#include <limits>

namespace UserInputUtil {
    // INLINE-only (gets an argument from a given line)
    int getInt(std::stringstream& ss, int min = std::numeric_limits<int>::min(), int max = std::numeric_limits<int>::max());
    float getFloat(std::stringstream& ss, float min = -std::numeric_limits<float>::max(), float max = std::numeric_limits<float>::max());
    bool getBool(std::stringstream& ss);
    const char* getWord(std::stringstream& ss, int maxLen);

    // PROMPT-only (prompts the user to enter the argument in a new line)
    int promptInt(const char* prompt, int min = std::numeric_limits<int>::min(), int max = std::numeric_limits<int>::max());
    float promptFloat(const char* prompt, float min = -std::numeric_limits<float>::max(), float max = std::numeric_limits<float>::max());
    bool promptBool(const char* prompt);
    const char* promptText(const char* prompt, int maxLen);
    const char* promptDate(const char* prompt);
    const char* promptTime(const char* prompt);

    void skipLine();
}

//#endif