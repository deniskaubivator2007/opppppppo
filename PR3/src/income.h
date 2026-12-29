#ifndef INCOME_H_
#define INCOME_H_

#include <charconv>
#include <cstddef>
#include <utility>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

/// Parses one signed 32-bit decimal integer.
inline int ParseNumber(std::string_view text) {
  if (text.empty() || text.find_first_not_of("0123456789", 1) != text.npos ||
      text.find_first_of("+-0123456789") != 0) {
    throw std::invalid_argument("invalid integer");
  }
  if (text.front() == '+') text.remove_prefix(1);
  int value = 0;
  const auto end = text.data() + text.size();
  auto result = std::from_chars(text.data(), end, value);
  if (result.ec != std::errc{} || result.ptr != end) {
    throw std::invalid_argument("invalid or out-of-range integer");
  }
  return value;
}

/// Gregorian date with validated components.
class Date {
 public:
  static Date Parse(const std::string& text) {
    auto dot = text.find('.', 5);
    if (text.size() < 8 || text[4] != '.' || dot == text.npos) {
      throw std::invalid_argument("expected yyyy.mm.dd");
    }
    return Date(Part(text.substr(0, 4), 4), Part(text.substr(5, dot - 5), 2),
                Part(text.substr(dot + 1), 2));
  }

  std::string Format() const {
    std::ostringstream out;
    out << std::setfill('0') << std::setw(4) << year_ << '.'
        << std::setw(2) << month_ << '.' << std::setw(2) << day_;
    return out.str();
  }

 private:
  static int Part(const std::string& token, std::size_t width) {
    if (token.size() > width || token.find_first_not_of("0123456789") !=
                                    token.npos) {
      throw std::invalid_argument("invalid date component");
    }
    return ParseNumber(token);
  }

  Date(int year, int month, int day) : year_(year), month_(month), day_(day) {
    if (year < 1 || month < 1 || month > 12 || day < 1 || day > LastDay()) {
      throw std::invalid_argument("nonexistent date");
    }
  }

  int LastDay() const {
    constexpr int kDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = year_ % 4 == 0 && (year_ % 100 != 0 || year_ % 400 == 0);
    return kDays[month_ - 1] + (month_ == 2 && leap);
  }

  int year_;
  int month_;
  int day_;
};

/// Income record owned by the caller.
struct Income {
  Date date;
  std::string source;
  int amount;
};

/// Reads exactly one Income record from a line.
class IncomeParser {
 public:
  Income Parse(const std::string& line) const {
    std::istringstream in(line);
    std::string type, date, amount, extra;
    if (!(in >> type >> date) || type != "Income") {
      throw std::invalid_argument("expected Income and date");
    }
    auto source = ReadSource(in);
    if (!(in >> amount) || (in >> extra)) {
      throw std::invalid_argument("expected one amount");
    }
    return {Date::Parse(date), source, ParseNumber(amount)};
  }

 private:
  static std::string ReadSource(std::istream& in) {
    std::string source;
    in >> std::ws;
    if (in.get() != '"' || !std::getline(in, source, '"') || in.eof()) {
      throw std::invalid_argument("expected quoted source");
    }
    if (in.peek() != ' ' && in.peek() != '\t') {
      throw std::invalid_argument("expected space after source");
    }
    return source;
  }
};

/// Writes one normalized record.
inline void PrintIncome(std::ostream& out, const Income& item) {
  out << "Type:   Income\nDate:   " << item.date.Format()
      << "\nSource: " << item.source << "\nAmount: " << item.amount << "\n\n";
}

/// Processes independent lines and reports errors with line numbers.
inline int ProcessLines(std::istream& in, std::ostream& out,
                        std::ostream& errors) {
  std::string line;
  int status = 0;
  std::size_t number = 0;
  while (std::getline(in, line)) {
    ++number;
    if (line.find_first_not_of(" \t\r") == line.npos) continue;
    try {
      PrintIncome(out, IncomeParser().Parse(line));
    } catch (const std::invalid_argument& error) {
      errors << "Line " << number << ": " << error.what() << '\n';
      status = 1;
    }
  }
  return in.bad() || !out ? 2 : status;
}

#endif  // INCOME_H_
