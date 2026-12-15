#pragma once
#include <string>
#include <vector>

std::vector<std::string> loadDepartments();
void saveDepartments(const std::vector<std::string>& departments);
void addDepartment();
void removeDepartment();
void listDepartments();
