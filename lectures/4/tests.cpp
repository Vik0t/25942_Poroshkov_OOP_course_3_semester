#include "csv.hpp"
#include <cassert>

int main() {
    std::istringstream file("id,text\r\n1,\"a,b\"\r\n2,\"a\"\"b\nc\"\n3,");
    CSVParser<int, std::string> parser(file, 1);
    CSVParser<int, std::string>::Iterator it = parser.begin();
    assert(*it++ == std::make_tuple(1, "a,b"));
    assert(*it++ == std::make_tuple(2, "a\"b\nc"));
    assert(*it++ == std::make_tuple(3, ""));
    assert(it == parser.end());

    std::istringstream data("1;'x;y';2.5|2;abc;3|");
    CSVParser<int, std::string, double> custom(data, 0, ';', '|', '\'');
    std::ostringstream result;
    for (const std::tuple<int, std::string, double>& row : custom) result << row;
    assert(result.str() == "(1, x;y, 2.5)(2, abc, 3)");

    for (const char* tail : {"bad,a", "2", "2,a,b", "2,\"a", "2,\"x\"y"}) {
        std::istringstream bad(std::string("1,ok\n") + tail);
        CSVParser<int, std::string> rows(bad);
        it = rows.begin();
        assert(std::get<0>(*it) == 1);
        try {
            ++it;
            assert(false);
        } catch (const std::runtime_error& e) {
            assert(std::string(e.what()).find("Line 2, column ") == 0);
        }
    }
}
