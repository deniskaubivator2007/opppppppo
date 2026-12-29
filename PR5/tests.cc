#include "src/income.h"

int main() {
  int checks = 0;
  auto check = [&](bool ok) {
    ++checks;
    if (!ok) throw std::runtime_error("failed test " + std::to_string(checks));
  };
  IncomeParser parser;
  auto a = parser.Parse(" Income   2026.2.7\t\"A B\"  +17  ");
  check(a.date.Format() == "2026.02.07" && a.source == "A B" && a.amount == 17);
  check(parser.Parse("Income 2000.02.29 \"\" 0").source.empty());
  check(parser.Parse("Income 2024.2.29 \"C:\\sales\" -250").source == "C:\\sales");
  check(parser.Parse("Income 0001.1.1 \"A\" -2147483648").amount == -2147483648LL);
  check(parser.Parse("Income 9999.12.31 \"A\" 2147483647").amount == 2147483647);
  for (auto date : {"1900.2.29", "2025.2.29", "2026.4.31", "2026.0.1",
                    "2026.13.1", "0000.1.1", "2026.1.0", "2026-01-01",
                    "2026.01-01", "2026..01", "2026.001.01", "2026.1.1.",
                    "2026.01.", "abcd.01.01", "2026.-1.1", "26.01.01"}) {
    try {
      Date::Parse(date);
      check(false);
    } catch (const std::invalid_argument&) {
      check(true);
    }
  }
  for (auto line : {"", "Income", "Other 2024.1.1 \"A\" 1",
                    "Income 2024.1.1 A 1", "Income 2024.1.1 \"A 1",
                    "Income 2024.1.1 \"A\"1", "Income 2024.1.1 \"A\" ",
                    "Income 2024.1.1 \"A\" 1 x", "Income 2024.1.1 \"A\" +",
                    "Income 2024.1.1 \"A\" +-1", "Income 2024.1.1 \"A\" 3.5",
                    "Income 2024.1.1 \"A\" 2147483648",
                    "Income 2024.1.1 \"A\" -2147483649"}) {
    try {
      parser.Parse(line);
      check(false);
    } catch (const std::invalid_argument&) {
      check(true);
    }
  }
  std::istringstream input("\nwrong\nIncome 2026.2.7 \"X\" 7\r\n");
  std::ostringstream out, errors;
  check(ProcessLines(input, out, errors) == 1);
  check(errors.str().find("Line 2:") == 0);
  check(out.str() == "Type:   Income\nDate:   2026.02.07\nSource: X\nAmount: 7\n\n");
  std::istringstream empty(" \t\n");
  check(ProcessLines(empty, out, errors) == 0);
  empty.setstate(std::ios::badbit);
  check(ProcessLines(empty, out, errors) == 2);
  std::istringstream failed;
  failed.setstate(std::ios::failbit);
  check(ProcessLines(failed, out, errors) == 2);
  std::istringstream bad_line("bad");
  errors.setstate(std::ios::badbit);
  check(ProcessLines(bad_line, out, errors) == 2);
  std::cout << checks << " checks passed\n";
}
