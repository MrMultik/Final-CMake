#include <iostream>
#include "ConverterJSON.h"
#include "InvertedIndex.h"
#include "SearchServer.h"

int main() {
    try {
        ConverterJSON converter;

        auto docs = converter.GetTextDocuments();
        auto requests = converter.GetRequests();

        InvertedIndex index;
        index.UpdateDocumentBase(docs);

        SearchServer server(index);
        auto results = server.search(requests);

        std::cout << "Search completed!\n";

    }
    catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    return 0;
}