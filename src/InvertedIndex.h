#pragma once
#include <vector>
#include <string>
#include <map>

struct Entry {
    size_t doc_id;
    size_t count;
};

class InvertedIndex {
public:
    void UpdateDocumentBase(const std::vector<std::string>& docs);
    std::vector<Entry> GetWordCount(const std::string& word);

private:
    std::map<std::string, std::vector<Entry>> freq_dictionary;
};