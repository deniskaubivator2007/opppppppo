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

Date ReadDate(istream& input) {
  Date date;
  char dot = '.';
  input >> date.year >> dot >> date.month >> dot >> date.day;
  return date;
}

string ReadQuotedString(istream& input) {
  string text;
  input >> quoted(text, '"', '\0');
  return text;
}

Income ParseIncome(const string& line) {
  istringstream input(line);
  Income income;
  input >> income.type;
  income.date = ReadDate(input);
  income.source = ReadQuotedString(input);
  input >> income.amount;
  return income;
}

void PrintDate(ostream& output, const Date& date) {
  output << setfill('0') << setw(4) << date.year << '.'
         << setw(2) << date.month << '.' << setw(2) << date.day;
}

void PrintIncome(ostream& output, const Income& income) {
  output << "Type:   " << income.type << '\n';
  output << "Date:   ";
  PrintDate(output, income.date);
  output << '\n';
  output << "Source: " << income.source << '\n';
  output << "Amount: " << income.amount << "\n\n";
}

bool IsBlank(const string& line) {
  return line.find_first_not_of(" \t\r") == string::npos;
}

void ProcessLines(istream& input, ostream& output) {
  string line;
  while (getline(input, line)) {
    if (!IsBlank(line)) {
      PrintIncome(output, ParseIncome(line));
    }
  }
}

int main() {
  ProcessLines(cin, cout);
  return 0;
}
