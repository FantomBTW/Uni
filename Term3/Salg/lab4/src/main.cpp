#include <iostream>
#include "./algs/rk.hpp"

int main(){
    std::cout << "hello strings" << std::endl;

    char* key = "AGAP";
    char* text = "AG APAPAPAPAGAPAP";
    int q = 101;

    rk(key, text, q);
}
