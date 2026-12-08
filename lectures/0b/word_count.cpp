#include <algorithm>
#include <clocale>
#include <codecvt>
#include <cwctype>
#include <fstream>
#include <iostream>
#include <list>
#include <locale>
#include <map>
#include <string>
#include <utility>

using Word = std::pair<std::string, int>;

bool compare(const Word& left, const Word& right) {
    return left.second > right.second;
}

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "word_count input.txt output.csv\n";
        return 1;
    }
    std::ifstream input(argv[1]);
    if (!input) {
        std::cerr << "Cannot open input\n";
        return 1;
    }

    std::setlocale(LC_CTYPE, "");
    std::wstring_convert<std::codecvt_utf8<wchar_t>> utf8;
    std::map<std::string, int> counts;
    std::string line;
    int total = 0;
    while (std::getline(input, line)) {
        std::wstring word;
        for (wchar_t ch : utf8.from_bytes(line + " ")) {
            if (std::iswalnum(ch)) {
                word += ch;
            } else if (!word.empty()) {
                ++counts[utf8.to_bytes(word)];
                ++total;
                word.clear();
            }
        }
    }

    std::list<Word> words(counts.begin(), counts.end());
    words.sort(compare);
    std::ofstream output(argv[2]);
    if (!output) {
        std::cerr << "Cannot open output\n";
        return 1;
    }
    output << "Word,Count,Percent\n";
    for (const Word& word : words) {
        output << word.first << ',' << word.second << ',' << 100.0 * word.second / total << '\n';
    }
}
