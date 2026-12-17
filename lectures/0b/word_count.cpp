#include <clocale>
#include <cwchar>
#include <cwctype>
#include <fstream>
#include <iostream>
#include <list>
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
    std::map<std::string, int> counts;
    std::string line;
    int total = 0;
    while (std::getline(input, line)) {
        std::string word;
        std::mbstate_t state = {};
        line += ' ';
        std::size_t i = 0;
        while (i < line.size()) {
            wchar_t ch;
            std::size_t n = std::mbrtowc(&ch, line.data() + i, line.size() - i, &state);
            if (n == 0 || n > line.size() - i) {
                state = {};
                n = 1;
                ch = ' ';
            }
            if (std::iswalnum(ch)) {
                word.append(line, i, n);
            } else if (!word.empty()) {
                ++counts[word];
                ++total;
                word.clear();
            }
            i += n;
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
