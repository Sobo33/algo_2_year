#pragma once
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

inline void endOfRecord(std::istringstream& row) {
    if (!row) throw std::runtime_error("Invalid file record");
    row >> std::ws;
    if (!row.eof()) throw std::runtime_error("Unexpected data in file");
}

inline std::string nextLine(std::ifstream& file) {
    std::string line;
    if (!std::getline(file, line)) throw std::runtime_error("Incomplete file");
    return line;
}

inline void saveText(const std::string& name, const std::string& text) {
    namespace fs = std::filesystem;
    fs::path folder;
    std::error_code error;
    for (int i = 0; ; ++i) {
        folder = name + ".saving" + std::to_string(i);
        if (fs::create_directory(folder, error)) break;
        if (error) throw std::runtime_error("Cannot create a temporary file here");
    }
    fs::path temp = folder / "data";
    std::ofstream output(temp);
    output << text;
    output.close();
    bool written = static_cast<bool>(output);
    if (written) fs::rename(temp, fs::path(name), error);
    bool saved = written && !error;
    fs::remove(temp, error);
    fs::remove(folder, error);
    if (!saved) throw std::runtime_error("Cannot save to this file");
}
