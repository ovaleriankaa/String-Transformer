#include <iostream>
#include <string>
using namespace std;


typedef struct Node {
    string change_from;
    string change_to;
    struct Node* next;
} List, * Listp;


void readList(const Listp beg) {
    Listp a = beg;
    while (a) {
        cout << a->change_from << " -> " << a->change_to << endl;
        a = a->next;
    }
}


void algorithm(const Listp beg, string& main_word) {
    int len, index = 0;
    Listp a = beg, b;
    for (len = 0; main_word[len]; len++);
    bool transformed = true;
    while (transformed) {
        transformed = false;
        index = 0;
        while (index < len) {
            b = a;
            while (b) {
                int change_len;
                for (change_len = 0; b->change_from[change_len]; change_len++);
                if (index + change_len <= len) {
                    bool match = true;
                    for (int j = 0; j < change_len; j++) {
                        if (main_word[index + j] != b->change_from[j]) {
                            match = false;
                            break;
                        }
                    }
                    if (match) {
                        main_word = main_word.substr(0, index) + b->change_to + main_word.substr(index + change_len);
                        for (len = 0; main_word[len]; len++); // Update len after transformation
                        transformed = true;
                        index = -1;
                        cout << "transformed: " << main_word << endl;
                        break;
                    }
                }
                b = b->next;
            }
            index++;
        }
    }
    cout << "Final transformed string: " << main_word << endl;
}


void freeList(Listp& head) {
    while (head) {
        Listp temp = head;
        head = head->next;
        delete temp;
    }
}


int main() {
    char control;
    Listp a = nullptr, b = nullptr, c = nullptr;
    string str_primal;
    cout << "Enter the original string: ";
    getline(cin, str_primal);
    while (true) {
        cout << "Do you want to create a change rule (Y/N)? ";
        cin >> control;
        cin.ignore();
        if (control == 'N') {
            break;
        }
        string change_from, change_to;
        cout << "Enter the word you want to change from: ";
        getline(cin, change_from);
        cout << "Enter the word you want to change to: ";
        getline(cin, change_to);
        // Create the first node if it's the first one
        if (!a) {
            a = new List;
            a->change_from = change_from;
            a->change_to = change_to;
            a->next = nullptr; // Explicitly initialize `next`
            b = a;
        }
        // Create and link subsequent nodes
        else {
            c = new List;
            c->change_from = change_from;
            c->change_to = change_to;
            c->next = nullptr; // Explicitly initialize `next`
            b->next = c;
            b = c;
        }
    }
    cout << "Original string: " << str_primal << endl;
    algorithm(a, str_primal);
    freeList(a); // Free the list
    return 0;
}