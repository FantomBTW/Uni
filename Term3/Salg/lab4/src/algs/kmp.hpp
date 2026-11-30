#include <cstring>
#include <iostream>

void kmp(const char* key, const char* text) {
    int keylen  = strlen(key);
    int textlen = strlen(text);

    if (keylen == 0 || keylen > textlen) return;

    int* prefFn = new int[keylen]();

    // finding pref-function
    for (int i = 1, k = 0; i < keylen; i++) {
        while (k > 0 && key[i] != key[k])
            k = prefFn[k - 1];
        if (key[i] == key[k])
            k++;
        prefFn[i] = k;
    }

    //searching
    for (int i = 0, k = 0; i < textlen; i++) {
        while (k > 0 && text[i] != key[k])
            k = prefFn[k - 1];
        if (text[i] == key[k])
            k++;
        if (k == keylen) {
            std::cout << "kompared at " << i - keylen + 1 << std::endl;
            k = prefFn[k - 1];
        }
    }

    delete[] prefFn;
}
