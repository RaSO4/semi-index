#pragma once

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cmath>

#include "str.h"
#include "template.h"
#include "utils.h"

namespace tPP { 
    void print(const Template *T);
    void fprint(FILE *fp, const Template *T);
    const std::string sprint(const Template *T);
    const std::string generate_demo(const Template *T);
    void print_in_num(const Template *T);

    int Variable_cnt(const Template *T);
    int Constant_cnt(const Template *T);

    bool belong(const Template *src, const Template *dest);
};