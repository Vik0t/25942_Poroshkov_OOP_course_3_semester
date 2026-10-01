#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <set>
#include <numeric>
#include <map>


int bin_op(int acc, int num) {
    return (num % 2 == 0) ? acc + num : acc - num;
}

int main() {
    std::string line;

    std::vector<int> numbers1;
    std::vector<int> numbers2;

    std::set<int> numbers1_unique;
    std::set<int> numbers2_unique;

    std::map<int, int> n2_more_than_2;
    std::map<int, int> n1_more_than_3;


    std::ifstream in("s04_v1_42_1.txt");
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        int number;

        while (ss >> number) {
            numbers1.push_back(number);
            numbers1_unique.insert(number);

            if (ss.peek() == ',') { ss.ignore();  }
        }
    }

    in.close();

    std::ifstream in1("s04_v1_42_2.txt");
    while (std::getline(in1, line)) {
        std::stringstream ss(line);
        int number;

        while (ss >> number) {
            numbers2.push_back(number);
            numbers2_unique.insert(number);

            if (ss.peek() == ',') { ss.ignore(); }
        }
    }

    in1.close();


    
    std::cout << "vector 1 size: " << numbers1.size() << "\n";
    std::cout << "vector 2 size: " << numbers2.size() << "\n";



    std::cout << "\nFOr vector 1:\n";

    for (const int& unique : numbers1_unique) {
        int currCnt = 0;

        for (const int& number : numbers1) {
            if (unique == number) { ++currCnt; }
        }

        if (currCnt > 3) {
            n1_more_than_3[unique] = currCnt;
        }

        std::cout << unique << " has "<< currCnt << " occurrences\n";
    }


    std::cout << "\nFOR, vector 2:\n";

    for (const int& unique : numbers2_unique) {
        int currCnt = 0;

        for (const int& number : numbers2) {
            if (unique == number) {
                ++currCnt;
            }
        }

        if (currCnt >= 2) {
            n2_more_than_2[unique] = currCnt;
        }

        std::cout << unique << " has "
                  << currCnt << " occurrences\n";
    }









    std::cout << "\nstd::count, vector 1:\n";

    for (const int& unique : numbers1_unique) {
        int cnt = std::count(numbers1.begin(), numbers1.end(),unique);

        std::cout << unique << " has " << cnt << " occurrences\n";
    }


    std::cout << "\nstd::count, vector 2:\n";

    for (const int& unique : numbers2_unique) {
        int cnt = std::count(numbers2.begin(), numbers2.end(),unique);

        std::cout << unique << " has "<< cnt << " occurrences\n";
    }



    int sum1_acc =  std::accumulate(numbers1.begin(), numbers1.end(), 0);
    int sum2_acc =  std::accumulate(numbers2.begin(), numbers2.end(), 0);

    std::cout << "\nsum vector 1: " << sum1_acc << '\n';
    std::cout << "sum vector 2 " << sum2_acc << '\n';
 


    // явный сдвиг итераторов
 


    if (numbers1.size() >= 10 && numbers2.size() >= 10) {
        std::vector<int>::iterator it = numbers1.begin();
        std::vector<int>::iterator it_10 = it;
        std::advance(it_10, 10);
        int first10_sum1 = std::accumulate( numbers1.begin(), it_10, 0 );
        it = numbers2.begin();
        it_10 = it;
        std::advance(it_10, 10);
        int first10_sum2 = std::accumulate( numbers2.begin(), it_10 + 10, 0);

        std::cout << "\nsum of first 10 elements, vector 1: " << first10_sum1 << '\n';
        std::cout << "sum of first 10 elements, vector 2: " << first10_sum2 << '\n';
    }


  

    int result1 = std::accumulate( numbers1.begin(), numbers1.end(), 0, bin_op );
    int result2 = std::accumulate( numbers2.begin(), numbers2.end(), 0, bin_op );

    std::cout << "\nbin_op vector 1: " << result1 << '\n';
    std::cout << "bin_op vector 2: " << result2 << '\n';


    





    std::cout << "\nduplicates for\n";

    for (const std::pair<int,int>& n2_el : n2_more_than_2) {
        auto it = n1_more_than_3.find(n2_el.first);

        if (it != n1_more_than_3.end()) {
            std::cout  << n2_el.first << ": n1 = " << it->second  << ", n2 = " << n2_el.second  << '\n';
        }
    }

    std::cout << "\nduplicates algorithm \n";

    std::for_each( n2_more_than_2.begin(), n2_more_than_2.end(),
        [&](const std::pair<int,int>& n2_el) {
            std::map<int, int>::iterator it = n1_more_than_3.find(n2_el.first);

            if (it != n1_more_than_3.end()) {
                std::cout  << n2_el.first << ": n1 = " << it->second << ", n2 = " << n2_el.second << '\n';
            }
        }
    );
}