#pragma once

#include <cstddef>
#include <istream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>

template<std::size_t I, class Ch, class Tr, class... Args>
void printTuple(std::basic_ostream<Ch, Tr>& out, const std::tuple<Args...>& values) {
    if constexpr (I < sizeof...(Args)) {
        if constexpr (I > 0) out << ", ";
        out << std::get<I>(values);
        printTuple<I+1>(out, values);
    }
}

template<class Ch, class Tr, class... Args>
std::basic_ostream<Ch, Tr>& operator<<(std::basic_ostream<Ch, Tr>& out,
                                       const std::tuple<Args...>& values) {
    out << '(';
    printTuple<0>(out, values);
    return out << ')';
}

template<class... Args>
class CSVParser {
    using Row = std::tuple<Args...>;
    std::istream& file;
    char separator, newline, quote;
    std::size_t line = 1, column = 1, record = 0;

    [[noreturn]] void error(const std::string& message, std::size_t row, std::size_t col) const {
        throw std::runtime_error("Line " + std::to_string(row) + ", column " +
                                 std::to_string(col) + ": " + message);
    }

    char take() {
        char c = static_cast<char>(file.get());
        if (c == newline || c == '\n') {
            ++line;
            column = 1;
        } else {
            ++column;
        }
        return c;
    }

    bool endOfRow() {
        return file.peek() == newline || (newline == '\n' && file.peek() == '\r');
    }

    std::string field() {
        std::string result;
        bool quoted = file.peek() == quote;
        if (quoted) take();
        while (file.peek() != EOF) {
            if (!quoted && (endOfRow() || file.peek() == separator)) break;
            if (file.peek() != quote) {
                result += take();
                continue;
            }
            if (!quoted) error("Unexpected quote", line, column);
            take();
            if (file.peek() == quote) {
                result += take();
            } else {
                quoted = false;
                if (file.peek() != EOF && file.peek() != separator && !endOfRow()) {
                    error("Text after quote", line, column);
                }
                break;
            }
        }
        if (quoted) error("Missing closing quote", line, column);
        return result;
    }

    template<std::size_t I>
    void readFields(Row& row) {
        std::size_t startLine = line, startColumn = column;
        std::string text = field();
        using Type = std::tuple_element_t<I, Row>;
        if constexpr (std::is_same_v<Type, std::string>) {
            std::get<I>(row) = text;
        } else {
            std::istringstream in(text);
            char extra;
            if (!(in >> std::get<I>(row)) || in >> extra) {
                error("Invalid value", startLine, startColumn);
            }
        }
        if constexpr (I + 1 < sizeof...(Args)) {
            if (file.peek() != separator) error("Missing field", line, column);
            take();
            readFields<I+1>(row);
        } else {
            if (file.peek() == separator) error("Extra field", line, column);
            if (file.peek() != EOF && take() == '\r' && newline == '\n') {
                if (file.peek() != '\n') error("Expected LF", line, column);
                take();
            }
        }
    }

public:
    CSVParser(std::istream& input, int skip = 0, char separator = ',',
              char newline = '\n', char quote = '"')
        : file(input), separator(separator), newline(newline), quote(quote) {
        static_assert(sizeof...(Args) > 0);
        if (skip < 0 || separator == newline || separator == quote || newline == quote) {
            throw std::invalid_argument("Invalid CSV settings");
        }
        for (int i = 0; i < skip && file.peek() != EOF; ++i) {
            while (file.peek() != EOF && take() != newline) {}
        }
    }

    class Iterator {
        CSVParser* parser = nullptr;
        Row current;
        std::size_t position = 0;

    public:
        using value_type = Row;
        using reference = const Row&;
        using pointer = const Row*;
        using difference_type = std::ptrdiff_t;
        using iterator_category = std::input_iterator_tag;

        Iterator() = default;
        explicit Iterator(CSVParser& owner) : parser(&owner) { ++(*this); }
        reference operator*() const { return current; }
        pointer operator->() const { return &current; }

        Iterator& operator++() {
            if (parser->file.peek() == EOF) {
                if (parser->file.bad()) throw std::runtime_error("CSV read error");
                parser = nullptr;
            } else {
                parser->template readFields<0>(current);
                position = ++parser->record;
            }
            return *this;
        }

        Iterator operator++(int) {
            Iterator previous = *this;
            ++(*this);
            return previous;
        }

        bool operator==(const Iterator& other) const {
            return parser == other.parser && (!parser || position == other.position);
        }

        bool operator!=(const Iterator& other) const { return !(*this == other); }
    };

    Iterator begin() { return Iterator(*this); }
    Iterator end() { return Iterator(); }
};
