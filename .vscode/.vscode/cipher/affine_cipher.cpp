#include<iostream>
#include<vector>
using namespace std;

vector<char> plaintext_table;
vector<char> ciphertext_table;

// using Euclide's Algorithm
int gcd(int a, int b) {
    int q, r1, r2, r;
    r1 = a; r2 = b;
    while(r2>0){
        q = r1/r2;
        r = r1 - q*r2;
        r1 = r2; 
        r2 = r;
    }
    return r1;
}
// using extented Euclide's Algorithm
int extented_euclean(int b, int n) {
    if(gcd(n,b) != 1) return -1;  // invalid key
    int q, r1, r2, r, t1, t2, t;
    r1 = n; r2 = b; t1 = 0; t2 = 1;
    while(r2>0){
        q = r1/r2;
        r = r1 - q*r2;
        r1 = r2; 
        r2 = r;

        t = t1 - q*t2;
        t1 = t2;
        t2 = t;
    }
    if(r1==1) return ((t1 % n) + n) % n;
}

int multiplicative_inverse(int b, int n){
    return extented_euclean(b,n);
}

int getValuePlaintext(char p) {
    for(int i = 0; i<26;i++) {
        if(plaintext_table[i] == p) {
            return i;
        }
    }
    return -1;
}

int getValueCiphertext(char c){
    for(int i = 0; i < 26;i++) {
        if(ciphertext_table[i] == c) {
            return i;
        }
    }
    return -1;
}

string encryption(string plaintext, int key1, int key2){
    // condition for key1 in Z26
    if(gcd(key1,26)!=1) return "Invalid key!";
    string ciphertext;
    for(int i=0; i< plaintext.length(); i++) {
        int value = getValuePlaintext(plaintext[i]);
        if(value == -1) continue; // skip invalid char
        int id = (value * key1 + key2) % 26;
        ciphertext += ciphertext_table[id];
    }
    return ciphertext;
}

string decryption(string ciphertext, int key1, int key2){
    string plaintext;
    // multiplicative inverse of key1
    int inverse_key_1 = multiplicative_inverse(key1,26); 
    if (inverse_key_1 == -1) return "Invalid key!";
    
    for(int i=0; i < ciphertext.length(); i++) {
        int value = getValueCiphertext(ciphertext[i]);
        if(value == -1) continue; // skip invalid char
        int id = (((value - key2)*inverse_key_1) % 26 + 26)%26;
        plaintext += plaintext_table[id];
    }

    return plaintext;
}
int main(){
    // plaintext table
    for(char c = 'a'; c <='z'; c++) {
     plaintext_table.push_back(c);
    }
    // ciphertext table
    for(char c = 'A'; c<='Z';c++){
        ciphertext_table.push_back(c);
    }
    
    string plaintext = "hello";
    int key1 = 7;
    int key2 = 2;
    string ciphertext = encryption("hello", key1, key2);
    string plaintext_decrypt = decryption(ciphertext, key1, key2);
    cout << "Affine cipher" << endl;
    cout << "Encryption string '" << plaintext << "' with key = (" << key1 <<"," << key2 << ") " << ": " << ciphertext << endl;
    cout << "Decryption string '" << ciphertext << "' with key = (" << key1 <<"," << key2 << ") " << ": "  << plaintext_decrypt;
    
    return 0;
}

/*
special cases:
key1 = 1 key2 = 0 hello -> HELLO

*/