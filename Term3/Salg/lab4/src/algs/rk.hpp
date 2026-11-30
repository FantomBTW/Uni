#include <cstdint>
#include <cstring>
#include <iostream>

void rk(const char* key, const char* text, int q){
    int B = 256; //base of alphabet

    int keylen  = strlen(key);
    int textlen = strlen(text);

    if (keylen == 0 || keylen > textlen) return;

    uint64_t keyHash = 0;

    uint64_t currHash = 0;
    uint64_t head = 1;
//Calculate the head size
    for (int i = 0; i < keylen - 1; i++)
        head = (head*B)%q;

//first Hash
    for (int i = 0; i < keylen; i++) {
        uint64_t k = static_cast<unsigned char>(key[i]);
        uint64_t t = static_cast<unsigned char>(text[i]);

        keyHash = (B * keyHash + k) % q;
        currHash = (B * currHash + t) % q;
    }

    int j;
    for (int i = 0; i <= textlen-keylen ; i++) {
        if (currHash == keyHash) {
            for (j = 0; j < keylen; j++) {
                if (text[i + j] != key[j])
                    break;
            }
            if (j == keylen)
                std::cout << "fished at " << i << std::endl;
        }
        //Calculate next hash
        if (i < textlen - keylen){
            uint64_t out = static_cast<unsigned char>(text[i]);
            uint64_t in = static_cast<unsigned char>(text[i+keylen]);
            currHash = (B * ((currHash + q - (out * head) % q) % q) + in) % q;
            //вычитаем голову и прибавляем хвост
        }
    }
    
    return;
}
