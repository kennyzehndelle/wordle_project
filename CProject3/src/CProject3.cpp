//============================================================================
// Name        : CProject3.cpp
// Author      : kz
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C++, Ansi-style
//============================================================================

#include "Display.h"
#include "WordleGame.h"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <stdexcept>
#include <string>


const std::string WORD_FILE = "words.txt";

bool runGame()
{
    WordleGame game(WORD_FILE);

    std::cout << "Guess the 5-letter word. You have "
              << WordleGame::MAX_GUESSES << " tries.\n\n";

    while (!game.isGameOver())
    {
        std::cout << "Guess " << (game.guessesUsed() + 1)
                  << ": ";

        std::string input;
        if (!std::getline(std::cin, input)) break;

        try
        {
            GuessResult result = game.makeGuess(input);
            Display::printGuessResult(result);
        }

        catch (const std::invalid_argument& e)
        {
            Display::printError(e.what());
        }
    }

    if (game.isGameWon())
    {
        Display::printWin(game.guessesUsed());
    }

    else

    {
        Display::printLoss(game.getTargetWord());
    }

    return game.isGameWon();
}

int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    // Validate word file on startup
    try
    {
        WordBank testBank(WORD_FILE);
    }

    catch (const std::runtime_error& e)
    {
        std::cerr << "Error: " << e.what() << "\n";
        std::cerr << "Make sure \"" << WORD_FILE
                  << "\" is in the same directory as the executable.\n";
        return 1;
    }

    bool keepPlaying = true;
    while (keepPlaying)
    {
        try
        {
            runGame();
        }

        catch (const std::exception& e)
        {
            std::cerr << "Unexpected error: " << e.what() << "\n";
            return 1;
        }
        std::cout << "\n";
        keepPlaying = Display::askPlayAgain();
    }

    std::cout << "Goodbye!\n";
    return 0;
}
