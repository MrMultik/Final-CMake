#pragma once
#include <vector>
#include <string>

class ConverterJSON {
public:
    std::vector<std::string> GetTextDocuments();
    std::vector<std::string> GetRequests();
    int GetResponsesLimit();
};