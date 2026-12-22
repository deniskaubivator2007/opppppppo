#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

struct Date {
  int year;
  int month;
  int day;
};

struct Income {
  std::string type;
  Date date;
  std::string source;
  int amount;
};

// Creates an object from a line like: Income 2026.12.22 "Main job" 5000
Income ParseIncome(const std::string& line) {
  std::istringstream input(line);
  Income income;
  char dot = '.';

  // operator>> skips any number of spaces before each value.
  input >> income.type;
  input >> income.date.year >> dot >> income.date.month >> dot >>
      income.date.day;
  // '\0' as the escape symbol keeps backslashes inside the string unchanged.
  input >> std::quoted(income.source, '"', '\0');
  input >> income.amount;

  return income;
}

int main() {
  std::string line;

  // Every non-empty line describes one object.
  while (std::getline(std::cin, line)) {
    if (line.find_first_not_of(" \t\r") == std::string::npos) {
      continue;
    }

    const Income income = ParseIncome(line);

    std::cout << "Type:   " << income.type << '\n';
    std::cout << "Date:   " << std::setfill('0') << std::setw(4)
              << income.date.year << '.' << std::setw(2) << income.date.month
              << '.' << std::setw(2) << income.date.day << '\n';
    std::cout << "Source: " << income.source << '\n';
    std::cout << "Amount: " << income.amount << "\n\n";
  }

  return 0;
}
