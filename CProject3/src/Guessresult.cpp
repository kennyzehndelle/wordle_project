/*
 * Guessresult.cpp
 *
 *  Created on: May 4, 2026
 *      Author: kzehndelle
 */

#include "GuessResult.h"
#include <stdexcept>

GuessResult::GuessResult(const std::string& guess, const std::vector<LetterStatus>& statuses): m_guess(guess), m_statuses(statuses)
{
    if (statuses.size() != 5)
    {
        throw std::invalid_argument("GuessResult requires exactly 5 letter statuses.");
    }
}

std::string GuessResult::getGuess() const
{
    return m_guess;
}

std::vector<LetterStatus> GuessResult::getStatuses() const
{
    return m_statuses;
}

LetterStatus GuessResult::getStatus(int index) const
{
    if (index < 0 || index >= static_cast<int>(m_statuses.size()))
    {
        throw std::out_of_range("Index out of range in GuessResult::getStatus()");
    }
    return m_statuses[index];
}

bool GuessResult::isCorrect() const
{
    // A guess is correct only when all five letters are in the right position
    for (const LetterStatus& s : m_statuses)
    {
        if (s != LetterStatus::CORRECT) return false;
    }
    return true;
}
