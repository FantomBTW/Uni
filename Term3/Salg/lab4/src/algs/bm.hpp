#include <algorithm>
#include <cstring>
#include <iostream>

void badCharHeuristic(char* str, int size, int badchar[256]){
    int i;
    for (i = 0; i < 256; i++)
        badchar[i] = -1;

    for (i = 0; i < size; i++)
        badchar[(unsigned char)str[i]] = i;
}

void bouyerMeow(char* key, char* txt){
    int keylen = strlen(key);
    int txtlen = strlen(txt);

    if (keylen == 0 || keylen > txtlen) return;

    int badchar[256];

    badCharHeuristic(key, keylen, badchar);

    int s = 0;
    while (s <= (txtlen - keylen)) {
        int j = keylen - 1;
        while (j >= 0 && key[j] == txt[s + j])
            j--;

        if (j < 0) {
            std::cout << "Meowd at " << s << std::endl;

            s += (s + keylen < (unsigned char)txtlen) ? keylen - badchar[txt[s + keylen]] : 1;
        }

        else
            s += std::max(1, j - badchar[(unsigned char)txt[s + j]]);
    }
}

