#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

int main() {
    std::vector<std::string> filePaths;

    for (const auto& entry : fs::directory_iterator(".")) {
        if (entry.is_regular_file()) {
            std::string filename = entry.path().filename().string();
            if (filename.rfind("output", 0) == 0 && 
                filename.size() >= 4 && 
                filename.substr(filename.size() - 4) == ".txt") {
                filePaths.push_back(filename);
            }
        }
    }

    if (filePaths.empty()) {
        std::cout << "No matching files found.\n";
        return 0;
    }

    std::vector<std::vector<std::string>> allFileContents;

    for (const auto& path : filePaths) {
        std::ifstream file(path);
        if (!file.is_open()) {
            std::cerr << "Failed to open file: " << path << "\n";
            return 1;
        }

        std::vector<std::string> lines;
        std::string line;
        while (std::getline(file, line)) {
            lines.push_back(line);
        }
        allFileContents.push_back(lines);
    }

    bool allIdentical = true;
    size_t maxLines = 0;
    for (const auto& content : allFileContents) {
        if (content.size() > maxLines)
            maxLines = content.size();
    }

    std::vector<std::string> base = allFileContents[0];
    for (size_t lineNum = 0; lineNum < maxLines; ++lineNum) {
        for (size_t fileIdx = 1; fileIdx < allFileContents.size(); ++fileIdx) {
            const auto& content = allFileContents[fileIdx];

            std::string baseLine = (lineNum < base.size()) ? base[lineNum] : "";
            std::string compareLine = (lineNum < content.size()) ? content[lineNum] : "";

            if (baseLine != compareLine) {
                if (allIdentical) {
                    std::cout << "Differences found:\n";
                }
                allIdentical = false;

                std::cout << "Line " << lineNum + 1 << " differs:\n";
                std::cout << "  " << filePaths[0] << ": " << baseLine << "\n";
                std::cout << "  " << filePaths[fileIdx] << ": " << compareLine << "\n";
            }
        }
    }

    if (allIdentical) {
        std::cout << "All files have identical content.\n";
    } else {
        std::cout << "\nSome lines differ between files.\n";
    }

    return 0;
}

