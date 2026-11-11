#include <iostream>
#include <string>
#include <array>
#include <vector>
#include <list>
#include <deque>
#include <sstream>
#include <random>
#include <fstream>
#include <type_traits>
#include "modified_add.hpp"

template <typename T1>
T1 generate_random(T1 min_val, T1 max_val) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dist(min_val, max_val);
    return static_cast<T1>(dist(gen));
}

int main() {
    const size_t m = 10;
    const double n = 200;

    std::array<double, m> arr;
    std::vector<double> vec(m);
    std::list<double> lst;
    std::deque<double> deq;


    std::vector<int> arr_int;
    std::array<int, m> vec_int;
    std::deque<int> lst_int;
    std::list<int> deq_int;


    for (size_t i = 0; i < m; ++i) {
        arr[i] = generate_random<double>(-n, n);
        vec[i] = generate_random<double>(-n, n);
        lst.push_back(generate_random<double>(-n, n));
        deq.push_back(generate_random<double>(-n, n));
    }


    double random_arg = generate_random<double>(-n, n);


    for (size_t i = 0; i < m; ++i) {
        arr_int.push_back(
            modified::add<int>(arr[i], random_arg)
        );

        vec_int[i] =
            modified::add<int>(vec[i], random_arg);
    }


    for (std::list<double>::iterator it = lst.begin(); it != lst.end(); ++it) {
        lst_int.push_back(
            modified::add<int>(*it, random_arg)
        );
    }


    for (const double& value : deq) {
        deq_int.push_back(
            modified::add<int>(value, random_arg)
        );
    }

    std::vector<std::string> words;


    words.push_back(
        "| array | array res | vector | vector res | "
        "list | list res | deque | deque res |"
    );


    words.push_back("| --- | --- | --- | --- | --- | --- | --- | --- |");

    std::list<double>::const_iterator lst_it = lst.begin();
    std::deque<int>::const_iterator lst_int_it = lst_int.begin();
    std::list<int>::const_iterator deq_int_it = deq_int.begin();


    for (size_t i = 0; i < m; ++i) {
        std::stringstream ss;

        ss << "| "
           << arr[i] << " | "
           << arr_int[i] << " | "
           << vec[i] << " | "
           << vec_int[i] << " | "
           << *lst_it << " | "
           << *lst_int_it << " | "
           << deq[i] << " | "
           << *deq_int_it << " |";

        words.push_back(ss.str());

        ++lst_it;
        ++lst_int_it;
        ++deq_int_it;
    }

    std::string filename = "README.md";
    std::ofstream output_file(filename);

    if (!output_file.is_open()) {
        std::cerr << "неа" << filename << '\n';
        return 1;
    }

    for (const std::string& line : words) {
        output_file << line << '\n';
    }

    output_file.close();

    std::cout << "md " << filename << " saved ura\n";

    return 0;
}