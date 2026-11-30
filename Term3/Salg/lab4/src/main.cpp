#include <iostream>
#include "./algs/rk.hpp"
#include "./algs/kmp.hpp"
#include "./algs/bm.hpp"
#include "./algs/corasik.hpp"

int main(){
    std::cout << "hello strings" << std::endl;

    char* key = "AGAP";
    char* keys[] = {(char*)"AGAP", (char*)"PAP"};

    char* text = "AG APAPAPAPAGAPAP";
    int q = 101;

    std::cout << "benchmarks:" << std::endl;
    std::cout << "\n";
    std::cout << "rabinkarp" << std::endl;
    rk(key, text, q);
    std::cout << "\n";

    std::cout << "kmp" << std::endl;
    kmp(key, text);
    std::cout << "\n";

    std::cout << "test Mew" << std::endl;
    bouyerMeow(key, text);
    std::cout << "\n";

    std::cout << "test Mew" << std::endl;
    bouyerMeow(key, text);
    std::cout << "\n";

    std::cout << "test fish" << std::endl;
    ahoCorasick(keys, 2, text);
    std::cout << "\n";
}
