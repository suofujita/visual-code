#include<iostream>
#include<vector>
using namespace std;

vector<char> plaintext_table;
vector<char> ciphertext_table;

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

string encryption(string plaintext, int key){
    string ciphertext;
    vector<int> key_stream;
    vector<int> plaintext_value;
    vector<int> ciphertext_value;
    key_stream.push_back(key);
    int i;
    for(i=0;i<plaintext.length();i++){
        int value = getValuePlaintext(plaintext[i]);
        if (value == -1) continue;
        key_stream.push_back(value);
        plaintext_value.push_back(value);
    }
    key_stream.pop_back();
    
    for(int i=0; i<plaintext.length();i++){
        ciphertext_value.push_back((key_stream[i] + plaintext_value[i]) % 26);
    }
     
    for(int i=0; i<plaintext.length();i++) {
        int id = ciphertext_value[i];
        ciphertext += ciphertext_table[id];
    }
    return ciphertext;
}

string decryption(string ciphertext, int key){
    string plaintext;
    vector<int> plaintext_value;
    vector<int> ciphertext_value;
    vector<int> key_stream;
    key_stream.push_back(key);

    for(int i=0; i < ciphertext.length(); i++){
        int id = getValueCiphertext(ciphertext[i]);
        if(id==-1) continue;
        ciphertext_value.push_back(id);
    }
    
    for(int i=0; i < ciphertext.length(); i++){
        int value = ((ciphertext_value[i]-key_stream[i])%26+26)%26;
        key_stream.push_back(value);
        plaintext_value.push_back(value);
    }
    key_stream.pop_back();
    
    for(int i=0; i<ciphertext.length();i++) {
        int id = plaintext_value[i];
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
    
    string plaintext = "attackistoday";
    int key = 12;
    string ciphertext = encryption(plaintext, key);
    string plaintext_decrypt = decryption(ciphertext,key);
    cout << "Encryption string '" << plaintext << "' with key = " << key << ": " << ciphertext << endl;
    cout << "Decryption string '" << ciphertext << "' with key = " << key << ": " << plaintext_decrypt;
    return 0;
}