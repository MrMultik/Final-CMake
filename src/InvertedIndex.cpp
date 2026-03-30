#include "InvertedIndex.h"
#include <sstream>

void InvertedIndex::UpdateDocumentBase(const std::vector<std::string>& docs) {
    freq_dictionary.clear();

    for (size_t i = 0; i < docs.size(); i++) {
        std::stringstream ss(docs[i]);
        std::string word;

        std::map<std::string, size_t> word_count;

        while (ss >> word) {
            word_count[word]++;
        }

        for (auto& [word, count] : word_count) {
            freq_dictionary[word].push_back({ i, count });
        }
    }
}

std::vector<Entry> InvertedIndex::GetWordCount(const std::string& word) {
    if (freq_dictionary.count(word))
        return freq_dictionary[word];

    return {};
}