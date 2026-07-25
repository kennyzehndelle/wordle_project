/*
 * Wordlegame.h
 *
 *  Created on: May 4, 2026
 *      Author: kzehndelle
 */

#ifndef WORDLE_GAME_H
#define WORDLE_GAME_H

#include "GuessResult.h"
#include "WordBank.h"

#include <map>
#include <string>
#include <vector>

class WordleGame : public WordBank
{
public:
    static const int MAX_GUESSES  = 6;
    static const int WORD_LENGTH  = 5;

    // Constructs the game: loads the word bank then picks a random target.
    explicit WordleGame(const std::string& wordFilePath);

    // Checks one guess.
    // Returns a GuessResult on success.
    // Throws std::invalid_argument with a descriptive message on bad input.
    GuessResult makeGuess(const std::string& rawInput);

    bool isGameOver()  const;   // True if won or no guesses remaining
    bool isGameWon()   const;   // True if the last guess was fully correct
    int  guessesUsed() const;   // Number of guesses submitted so far
    int  guessesLeft() const;   // MAX_GUESSES minus guesses used

    // Returns a read-only view of every GuessResult submitted this session
    const std::vector<GuessResult>& getHistory() const;

    // Returns the per-letter status map (for alphabet display)
    const std::map<char, LetterStatus>& getLetterStatuses() const;

    // Reveals the target word
    std::string getTargetWord() const;

private:
    std::string              m_targetWord;    // The secret word for this session
    std::vector<GuessResult> m_history;       // All GuessResults so far
    bool                     m_gameWon;       // Flips to true on a correct guess

    // Tracks the best-known status for every letter the user has tried.
    std::map<char, LetterStatus> m_letterStatuses;

    // Compares the LetterStatus vector for a guess against m_targetWord.
    std::vector<LetterStatus> evaluateGuess(const std::string& guess) const;

    // Updates m_letterStatuses after a new result
    void updateLetterStatuses(const GuessResult& result);
};

#endif
