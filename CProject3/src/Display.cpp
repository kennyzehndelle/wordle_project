/*
 * Display.cpp
 *
 *  Created on: May 4, 2026
 *      Author: kzehndelle
 */

#include "Display.h"

#include <cctype>
#include <iostream>
#include <string>
#include <vector>


// Builds a comma-separated list of uppercase letters, e.g. "S, T, O"
std::string Display::buildLetterList(const std::string& guess, const std::vector<int>& indices)
{
    std::string result;
    for (int i = 0; i < static_cast<int>(indices.size()); ++i)
    {
        if (i > 0) result += ", ";
        result += static_cast<char>(std::toupper(
            static_cast<unsigned char>(guess[indices[i]])));
    }

    return result;
}

void Display::printGuessResult(const GuessResult& result)
{
    const std::string& guess = result.getGuess();

    // Sort each letter index into the three buckets
    std::vector<int> correct, present, absent;
    for (int i = 0; i < 5; ++i)
    {
        switch (result.getStatus(i))
        {
            case LetterStatus::CORRECT: correct.push_back(i); break;
            case LetterStatus::PRESENT: present.push_back(i); break;
            case LetterStatus::ABSENT:  absent.push_back(i);  break;
        }
    }

    // shows "is" vs "are" depending on count
    auto verb = [](int count) -> std::string
    {
        return count == 1 ? "is" : "are";
    };

    //Correct position sentence
    if (!correct.empty())
    {
        std::string letters = buildLetterList(guess, correct);
        std::cout << letters << " " << verb(correct.size())
                  << " in the right position.\n";
    }

    //Present (wrong position) sentence
    if (!present.empty())
    {
        std::string letters = buildLetterList(guess, present);
        std::cout << letters << " " << verb(present.size())
                  << " in the word but in the wrong position.\n";
    }

    //Absent sentence
    if (!absent.empty())
    {
        std::string letters = buildLetterList(guess, absent);
        std::cout << letters << " " << verb(absent.size())
                  << " not in the word.\n";
    }

    std::cout << "\n";
}

void Display::printWin(int guessesUsed)
{
    std::cout << "You got it in " << guessesUsed
              << (guessesUsed == 1 ? " try!\n" : " tries!\n");
}

void Display::printLoss(const std::string& targetWord)
{
    std::cout << "Out of guesses! The word was: ";
    for (char c : targetWord)
    {
        std::cout << static_cast<char>(std::toupper(c));
    }
    std::cout << "\n";
}

void Display::printError(const std::string& message)
{
    std::cout << message << "\n";
}

bool Display::askPlayAgain()
{
    std::cout << "Play again? (y/n): ";
    std::string input;
    while (std::getline(std::cin, input))
    {
        if (!input.empty())
        {
            char choice = static_cast<char>(std::tolower(static_cast<unsigned char>(input[0])));
            if (choice == 'y') return true;
            if (choice == 'n') return false;
        }
        std::cout << "Please enter y or n: ";
    }

    return false;
}
