# PR5 — API

## inline int ParseNumber(std::string_view text)

Parses one signed 32-bit decimal integer.

## class Date

Gregorian date with validated components.

## struct Income

Income record owned by the caller.

## class IncomeParser

Reads exactly one Income record from a line.

## inline void PrintIncome(std::ostream& out, const Income& item)

Writes one normalized record.

## inline int ProcessLines(std::istream& in, std::ostream& out,

Processes independent lines and reports errors with line numbers.
