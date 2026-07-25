/*
 * Guessresult.h
 *
 *  Created on: May 4, 2026
 *      Author: kzehndelle
 */

#ifndef GUESS_RESULT_H
#define GUESS_RESULT_H

#include <string>
#include <vector>

enum class LetterStatus
{
    CORRECT,
    PRESENT,
    ABSENT
};

class GuessResult
{
public:
    // Constructor: takes the guessed word and the computed status vector
    GuessResult(const std::string& guess, const std::vector<LetterStatus>& statuses);

    // Accessors
    std::string          getGuess()    const;
    std::vector<LetterStatus> getStatuses() const;
    LetterStatus         getStatus(int index) const;

    // Returns true when every letter is CORRECT (i.e. the word was guessed)
    bool isCorrect() const;

private:
    std::string               m_guess;     // The five-letter word the user guessed
    std::vector<LetterStatus> m_statuses;  // One status per letter (always 5)
};

#endif
