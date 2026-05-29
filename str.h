#pragma once
#include<cstring>

class Str {
    private:
    char *ch;
    unsigned int H;

    public:
    void set(const char *src) {
        if(ch != nullptr) delete [] ch;
        int siz = strlen(src);
        ch = new char[siz + 1];
        strcpy(ch, src);
        ch[siz] = '\0';

        H = 0u;
        if(siz == 0) return ;
        if(src[0] == '\0') return ;
        for(int i = 0; i<siz; i++) H = H * 133u + src[i];
    }
    void remov() {
        if(ch != nullptr) {
            delete [] ch;
            ch = nullptr;
            H = 0u;
        }
    }
    unsigned int hash() const {
        return H;
    }
    const char *getStr() const {
        return ch;
    }
    const std::string getString() const {
        return std::string(ch);
    }

    Str(const char *src) {
        ch = nullptr;
        if(src != nullptr) this->set(src);
        else {
            this->set("");
        }
    }
    Str() = delete;
    ~Str() {
        this->remov();
    }

    bool operator == (const Str &b) {
        if(this->hash() != b.hash()) return false;
        if(strcmp(this->ch, b.ch) != 0) return false;
        return true;
    }
    Str(const Str &b) {
        ch = nullptr;
        this->set(b.ch);
    }
};