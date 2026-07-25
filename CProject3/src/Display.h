/*
 * Display.h
 *
 *  Created on: May 4, 2026
 *      Author: kzehndelle
 */

#ifndef DISPLAY_H
#define DISPLAY_H

#include "GuessResult.h"

#include <string>
#include <vector>


class Display
{
public:
    Display() = delete;

    // Prints sentence-style feedback for one guess result
    static void printGuessResult(const GuessResult& result);

    // Prints the win message
    static void printWin(int guessesUsed);

    // Prints the loss message revealing the target word
    static void printLoss(const std::string& targetWord);

    // Prints a validation error
    static void printError(const std::string& message);

    // Asks the player if they want to play again; returns true if yes
    static bool askPlayAgain();

private:
    // Builds a comma-separated string of uppercase letters from selected indices
    static std::string buildLetterList(const std::string& guess, const std::vector<int>& indices);
};

#endif
