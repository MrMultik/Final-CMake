#include "SearchServer.h"
#include <sstream>
#include <map>
#include <algorithm>

SearchServer::SearchServer(InvertedIndex& idx) : index(idx) {}

std::vector<std::vector<RelativeIndex>> SearchServer::search(const std::vector<std::string>& queries) {
    std::vector<std::vector<RelativeIndex>> result;

    for (auto& query : queries) {
        std::stringstream ss(query);
        std::string word;

        std::map<size_t, float> scores;

        while (ss >> word) {
            auto entries = index.GetWordCount(word);

            for (auto& e : entries)
                scores[e.doc_id] += e.count;
        }

        float max = 0;
        for (auto& [_, s] : scores)
            if (s > max) max = s;

        std::vector<RelativeIndex> res;

        for (auto& [id, s] : scores) {
            res.push_back({ id, s / max });
        }

        std::sort(res.begin(), res.end(),
            [](auto& a, auto& b) { return a.rank > b.rank; });

        result.push_back(res);
    }

    return result;
}