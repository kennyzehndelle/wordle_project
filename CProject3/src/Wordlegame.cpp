/*
 * Wordlegame.cpp
 *
 *  Created on: May 4, 2026
 *      Author: kzehndelle
 */
#include "WordleGame.h"

#include <algorithm>
#include <map>
#include <stdexcept>


WordleGame::WordleGame(const std::string& wordFilePath)
    : WordBank(wordFilePath),   // Base class loads the word list
      m_gameWon(false)
{
    m_targetWord = getRandomWord();   // Pick one secret word for this session
}



GuessResult WordleGame::makeGuess(const std::string& rawInput)
{
    // Checks length
    if (rawInput.length() != static_cast<size_t>(WORD_LENGTH))
    {
        throw std::invalid_argument(
            "Guess must be exactly " + std::to_string(WORD_LENGTH) +
            " letters. You entered " + std::to_string(rawInput.length()) + ".");
    }

    // Checks for only letters
    for (char c : rawInput)
    {
        if (!std::isalpha(static_cast<unsigned char>(c)))
        {
            throw std::invalid_argument(
                "Guess must contain only letters (no numbers or symbols).");
        }
    }

    // Normalize to lowercase
    std::string guess = rawInput;
    std::transform(guess.begin(), guess.end(), guess.begin(),
                   [](unsigned char c){ return std::tolower(c); });

    // Evaluate and record
    std::vector<LetterStatus> statuses = evaluateGuess(guess);
    GuessResult result(guess, statuses);

    m_history.push_back(result);

    if (result.isCorrect())
    {
        m_gameWon = true;
    }

    updateLetterStatuses(result);

    return result;
}


std::vector<LetterStatus> WordleGame::evaluateGuess(const std::string& guess) const
{
    // Initialize all statuses to ABSENT
    std::vector<LetterStatus> statuses(WORD_LENGTH, LetterStatus::ABSENT);

    // Handles duplicate letters.
    std::map<char, int> targetFreq;

    // Marks CORRECT letters and count remaining target letters
    for (int i = 0; i < WORD_LENGTH; ++i)
    {
        if (guess[i] == m_targetWord[i])
        {
            statuses[i] = LetterStatus::CORRECT;
        }

        else
        {
            // Only count target letters that were NOT matched in this position
            targetFreq[m_targetWord[i]]++;
        }
    }

    // Marks PRESENT letters using remaining frequency budget
    for (int i = 0; i < WORD_LENGTH; ++i)
    {
        if (statuses[i] == LetterStatus::CORRECT) continue;

        char c = guess[i];
        if (targetFreq.count(c) && targetFreq[c] > 0)
        {
            statuses[i] = LetterStatus::PRESENT;
            targetFreq[c]--;
        }
        // Otherwise stays ABSENT
    }

    return statuses;
}

void WordleGame::updateLetterStatuses(const GuessResult& result)
{
    // Priority: CORRECT beats PRESENT beats ABSENT.
    for (int i = 0; i < WORD_LENGTH; ++i)
    {
        char c = result.getGuess()[i];
        LetterStatus newStatus = result.getStatus(i);

        if (m_letterStatuses.find(c) == m_letterStatuses.end())
        {
            // First time seeing this letter
            m_letterStatuses[c] = newStatus;
        }

        else
        {
            LetterStatus current = m_letterStatuses[c];
            if (current == LetterStatus::ABSENT && newStatus != LetterStatus::ABSENT)
            {
                m_letterStatuses[c] = newStatus;
            }

            else if (current == LetterStatus::PRESENT && newStatus == LetterStatus::CORRECT)
            {
                m_letterStatuses[c] = LetterStatus::CORRECT;
            }
            // If current is already CORRECT, leave it
        }
    }
}

bool WordleGame::isGameOver() const
{
    return m_gameWon || (static_cast<int>(m_history.size()) >= MAX_GUESSES);
}

bool WordleGame::isGameWon() const
{
    return m_gameWon;
}

int WordleGame::guessesUsed() const
{
    return static_cast<int>(m_history.size());
}

int WordleGame::guessesLeft() const
{
    return MAX_GUESSES - guessesUsed();
}

const std::vector<GuessResult>& WordleGame::getHistory() const
{
    return m_history;
}

const std::map<char, LetterStatus>& WordleGame::getLetterStatuses() const
{
    return m_letterStatuses;
}

std::string WordleGame::getTargetWord() const
{
    return m_targetWord;
}
