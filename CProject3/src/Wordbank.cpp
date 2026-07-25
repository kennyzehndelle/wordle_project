/*
 * Wordbank.cpp
 *
 *  Created on: May 4, 2026
 *      Author: kzehndelle
 */

#include "WordBank.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>

WordBank::WordBank(const std::string& filePath)
{
    loadFromFile(filePath);

    if (m_words.empty())
    {
        throw std::runtime_error("WordBank: no valid five-letter words found in \"" + filePath + "\".");
    }
}

void WordBank::loadFromFile(const std::string& filePath)
{
    std::ifstream file(filePath);

    if (!file.is_open())
    {
        throw std::runtime_error(
            "WordBank: could not open word file \"" + filePath + "\".");
    }

    std::string line;
    while (std::getline(file, line))
    {

        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        // Only accept exactly 5-character alphabetic words
        if (line.length() != 5) continue;

        bool allAlpha = true;

        for (char c : line)
        {
            if (!std::isalpha(static_cast<unsigned char>(c)))
            {
                allAlpha = false;
                break;
            }
        }

        if (!allAlpha) continue;

        // Normalize to lowercase before storing
        std::transform(line.begin(), line.end(), line.begin(),
                       [](unsigned char c){ return std::tolower(c); });

        m_words.push_back(line);
    }
}

std::string WordBank::getRandomWord() const
{

    int index = rand() % static_cast<int>(m_words.size());
    return m_words[index];
}

const std::vector<std::string>& WordBank::getWords() const
{
    return m_words;
}

bool WordBank::contains(const std::string& word) const
{
    for (const std::string& w : m_words)
    {
        if (w == word) return true;
    }

    return false;
}

int WordBank::wordCount() const
{
    return static_cast<int>(m_words.size());
}
