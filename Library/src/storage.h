#pragma once
#include <string>
#include <vector>

std::vector<std::string> splitLine(const std::string& line, char delim);
std::string joinLine(const std::vector<std::string>& parts, char delim);
bool fileExists(const std::string& path);
std::vector<std::string> readAllLines(const std::string& path);
void writeAllLines(const std::string& path, const std::vector<std::string>& lines);
