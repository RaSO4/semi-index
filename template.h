#pragma once

#include <iostream>
#include <cstring>
#include <vector>

#include "str.h"
#include "constant.h"

class Template {
    public:
    int Vcnt;
    
    std::vector<char> D;
    std::vector<Str> T;
    std::vector<bool> if_constant;

    void merge(const Template *b);
    void set(const char *src, const bool *delim);
    void clear();

    Template() = delete;
    Template(const char *src, const bool *delim);
    Template(const Template &) = delete;
    Template(Template&&) = delete;
    Template& operator=(const Template &) = default;
    Template& operator=(Template&&) = delete;
    ~Template();
};

class Template_noDelim {
    public:
    int Vcnt;

    std::vector<Str> T;
    
    void set(const char *src, const bool *delim);
    void clear() { Vcnt = 0; T.clear(); }

    Template_noDelim() = delete;
    Template_noDelim(const char *src, const bool *delim) { this->set(src, delim); }
    Template_noDelim(const Template_noDelim &) = delete;
    Template_noDelim(Template_noDelim&&) = delete;
    Template_noDelim& operator=(const Template_noDelim &) = default;
    Template_noDelim& operator=(Template_noDelim&&) = delete;
    ~Template_noDelim() { this->clear(); }
};

void setDelim(bool *delim);