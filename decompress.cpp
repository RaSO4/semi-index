#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <vector>
#include <cstdio>
#include <stdlib.h>
#include <unistd.h>

#include "str.h"
#include "template.h"
#include "constant.h"
#include "utils.h"

#include "dict.h"
#include "table.h"
#include "index.h"

#include "meta.h"
#include "query.h"

#include "tPP.h"

char buf[MAX_LINE_SIZE];

int main(int argc, char **argv) {
    std::string I = "";
    std::string O = "";

    int opt;
    while((opt = getopt(argc, argv, "I:E:O:")) != -1) {
        switch(opt) {
            case 'I' :
                I = optarg;
                break ;
            case 'O' :
                O = optarg;
                break ;
            case '?' :
                return 1;
            default :
                return 1;
        }
    }

    if(I == "") { puts("Error: No input file"); return 1; }
    if(O == "") { puts("Error: No output file"); return 1; }

    FILE *fmm = fopen((I + "/metaMeta").c_str(), "r");
    std::pair<int, int> metaMeta;
    fscanf(fmm, "%d%d", &metaMeta.first, &metaMeta.second);
    fclose(fmm);

    Meta *meta = new Meta();

    meta->decompress_all(I, O, metaMeta);

    puts("decompress succeed");
    // meta->demo();

    delete meta;
    return 0; 
}