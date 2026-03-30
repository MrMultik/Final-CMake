#include "SearchServer.h"
#include <sstream>
#include <map>
#include <algorithm>
#include <thread>

SearchServer::SearchServer(InvertedIndex& idx) : index(idx) {}

std::vector<std::vector<RelativeIndex>> SearchServer::search(const std::vector<std::string>& queries) {
    std::vector<std::vector<RelativeIndex>> result(queries.size());
    std::vector<std::thread> threads;

    for (size_t i = 0; i < queries.size(); i++) {
        threads.emplace_back([&, i]() {
            std::stringstream ss(queries[i]);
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
                if (max > 0)
                    res.push_back({ id, s / max });
            }

            std::sort(res.begin(), res.end(),
                [](auto& a, auto& b) {
                    return a.rank > b.rank;
                });

            result[i] = res;
            });
    }

    for (auto& t : threads)
        t.join();

    return result;
}