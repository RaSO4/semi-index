#include "template.h"
void setDelim(bool *delim) {
    for(int i = 0; i < 128; i++) delim[i] = false;

    delim['\0'] = true;
    delim[' '] = true;
    delim['\t'] = true;
    delim[':'] = true;
    delim['='] = true;
    delim[','] = true;
    delim['['] = true;
    delim[']'] = true;
    // delim['.'] = true;
    // delim['/'] = true;
}

void Template::clear() {
    Vcnt = 0;
    D.clear();
    T.clear();
    if_constant.clear();
}

void Template::set(const char *src, const bool *delim) {
    char *buf = new char[MAX_TOKEN_SIZE];

    this->clear(); 
    int len = strlen(src), top = 0;
    for(int i = 0; i <= len; i++) {
        if(top == MAX_TOKEN_SIZE) {
            char *tmp = new char[MAX_TOKEN_SIZE * 2];
            memcpy(tmp, buf, top);
            delete [] buf;
            buf = tmp;
        }
        if(src[i] < 0 || src[i] >= 128) {
            continue;
        }

        if(delim[src[i]] == false) {
            buf[top++] = src[i];
        }
        else {
            buf[top] = '\0';
            T.push_back(Str(buf));
            D.push_back(src[i]);
            if_constant.push_back(true);
            this->Vcnt ++ ;

            top = 0;
        }
    }

    delete[] buf;
}

void Template::merge(const Template *b) { 
    /**
     * @brief merge b into *this, b must be CONSTANT
     */
    if(b->Vcnt != this->Vcnt) {
        throw "Template::merge: Vcnt not equal";
    }

    for(int i = 0; i< this->Vcnt; i++) {
        if(this->if_constant[i] == false) continue;
        if(this->T[i] == b->T[i]) continue;
        this->if_constant[i] = false;
        this->T[i].remov();
    }
}

Template::Template(const char *src, const bool *delim) {
    this->set(src, delim);
}
Template::~Template() {
    this->clear();
}


// Template_noDelim

void Template_noDelim::set(const char *src, const bool *delim) {
    char *buf = new char[MAX_TOKEN_SIZE];

    this->clear(); 
    int len = strlen(src), top = 0;
    for(int i = 0; i <= len; i++) {
        if(top == MAX_TOKEN_SIZE) {
            char *tmp = new char[MAX_TOKEN_SIZE * 2];
            memcpy(tmp, buf, top);
            delete [] buf;
            buf = tmp;
        }
        if(src[i] < 0 || src[i] >= 128) {
            continue;
        }

        if(delim[src[i]] == false) {
            buf[top++] = src[i];
        }
        else {
            buf[top] = '\0';
            T.push_back(Str(buf));
            this->Vcnt ++ ;

            top = 0;
        }
    }

    delete[] buf;
}