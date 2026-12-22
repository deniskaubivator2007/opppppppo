#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

struct Date {
  int year;
  int month;
  int day;
};

struct Income {
  string type;
  Date date;
  string source;
  int amount;
};

Income ParseIncome(const string& line) {
  istringstream input(line);
  Income income;
  char dot = '.';

  input >> income.type;
  input >> income.date.year >> dot >> income.date.month >> dot >>
      income.date.day;
  input >> quoted(income.source, '"', '\0');
  input >> income.amount;

  return income;
}

int main() {
  string line;

  while (getline(cin, line)) {
    if (line.find_first_not_of(" \t\r") == string::npos) {
      continue;
    }

    const Income income = ParseIncome(line);

    cout << "Type:   " << income.type << '\n';
    cout << "Date:   " << setfill('0') << setw(4)
              << income.date.year << '.' << setw(2) << income.date.month
              << '.' << setw(2) << income.date.day << '\n';
    cout << "Source: " << income.source << '\n';
    cout << "Amount: " << income.amount << "\n\n";
  }

  return 0;
}
