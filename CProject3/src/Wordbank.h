/*
 * Wordbank.h
 *
 *  Created on: May 4, 2026
 *      Author: kzehndelle
 */

#ifndef WORD_BANK_H
#define WORD_BANK_H

#include <string>
#include <vector>


class WordBank
{
public:
    // Constructor: immediately tries to load words from the given file path.
    // Throws std::runtime_error if the file cannot be opened or contains no
    // valid five-letter words.
    explicit WordBank(const std::string& filePath);

    // Returns a random word chosen from the loaded word list.
    // Uses <cstdlib> rand() seeded by the caller (main seeds with srand).
    std::string getRandomWord() const;

    // Returns the full list of loaded words (useful for validation)
    const std::vector<std::string>& getWords() const;

    // Returns true if the given word exists in the word bank
    bool contains(const std::string& word) const;

    int wordCount() const;

private:
    std::vector<std::string> m_words;   // All valid 5-letter words from the file

    // Reads the file and populates m_words; called from the constructor
    void loadFromFile(const std::string& filePath);
};

#endif
