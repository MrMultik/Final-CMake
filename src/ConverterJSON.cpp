#include "ConverterJSON.h"
#include "json/json.hpp"
#include <fstream>
#include <filesystem>
#ifdef _WIN32
#include <windows.h>
#endif

using json = nlohmann::json;

static std::string GetExecutableDir() {
#ifdef _WIN32
    char buf[MAX_PATH];
    DWORD len = GetModuleFileNameA(NULL, buf, MAX_PATH);
    if (len == 0) return {};
    std::filesystem::path p(buf);
    return p.parent_path().string();
#else
    return {};
#endif
}

static std::string FindFileInWorkOrExeDir(const std::string& filename) {
    // 1) try current working directory
    if (std::ifstream(filename).is_open()) return filename;

    // 2) try next to the executable
    auto exe_dir = GetExecutableDir();
    if (!exe_dir.empty()) {
        std::filesystem::path p = std::filesystem::path(exe_dir) / filename;
        if (std::ifstream(p.string()).is_open()) return p.string();
    }

    return {};
}

std::vector<std::string> ConverterJSON::GetTextDocuments() {
    auto config_path = FindFileInWorkOrExeDir("config.json");
    if (config_path.empty()) throw std::runtime_error("config.json not found");

    std::ifstream file(config_path);
    json j;
    file >> j;

    std::vector<std::string> docs;

    std::filesystem::path config_dir = std::filesystem::path(config_path).parent_path();

    for (auto& path : j["files"]) {
        std::string path_str = path.get<std::string>();
        std::ifstream doc(path_str);
        if (!doc.is_open()) {
            // try relative to config file directory
            std::filesystem::path alt = config_dir / path_str;
            doc.open(alt.string());
            if (!doc.is_open()) continue;
        }

        std::string content((std::istreambuf_iterator<char>(doc)),
            std::istreambuf_iterator<char>());
        docs.push_back(content);
    }

    return docs;
}

std::vector<std::string> ConverterJSON::GetRequests() {
    auto requests_path = FindFileInWorkOrExeDir("requests.json");
    if (requests_path.empty()) throw std::runtime_error("requests.json not found");

    std::ifstream file(requests_path);
    json j;
    file >> j;

    std::vector<std::string> result;

    for (auto& r : j["requests"])
        result.push_back(r.get<std::string>());

    return result;
}

int ConverterJSON::GetResponsesLimit() {
    auto config_path = FindFileInWorkOrExeDir("config.json");
    if (config_path.empty()) throw std::runtime_error("config.json not found");

    std::ifstream file(config_path);
    json j;
    file >> j;

    return j["config"]["max_responses"].get<int>();
}