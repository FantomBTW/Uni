#include <cstring>
#include <iostream>

struct Node {
    Node* next[256];
    Node* fail;
    Node* link;
    int pattern;

    Node(){
        for (int i = 0; i < 256; i++)
            next[i] = nullptr;
        fail = nullptr;
        link = nullptr;
        pattern = -1;
    }
};

void ahoCorasick(char* keys[], int keyCount, char* txt){
    int txtlen = strlen(txt);

    Node* root = new Node();
    int count = 1;  // кол-во вершин для очереди

    // бор
    for (int k = 0; k < keyCount; k++) {
        int keylen = strlen(keys[k]);
        if (keylen == 0) continue;

        Node* cur = root;
        for (int i = 0; i < keylen; i++) {
            int c = (unsigned char)keys[k][i];

            if (cur->next[c] == nullptr) {
                cur->next[c] = new Node();
                count++;
            }
            cur = cur->next[c];
        }
        cur->pattern = k;
    }

    Node** q = new Node*[count];
    int head = 0, tail = 0;

    root->fail = root;
    for (int c = 0; c < 256; c++) {
        Node* v = root->next[c];
        if (v == nullptr)
            root->next[c] = root;
        else {
            v->fail = root;
            q[tail++] = v;
        }
    }

    while (head < tail) {
        Node* u = q[head++];

        for (int c = 0; c < 256; c++) {
            Node* v = u->next[c];

            if (v == nullptr)
                u->next[c] = u->fail->next[c];
            else {
                Node* f = u->fail->next[c];
                v->fail = f;
                v->link = (f->pattern != -1) ? f : f->link;
                q[tail++] = v;
            }
        }
    }

    // search
    Node* state = root;
    for (int i = 0; i < txtlen; i++) {
        state = state->next[(unsigned char)txt[i]];

        Node* t = (state->pattern != -1) ? state : state->link;
        while (t != nullptr) {
            int k = t->pattern;
            int keylen = strlen(keys[k]);

            std::cout << "fished at " << i - keylen + 1
                      << " (" << keys[k] << ")" << std::endl;

            t = t->link;
        }
    }

    for (int i = 0; i < tail; i++)
        delete q[i];
    delete[] q;
    delete root;
}
