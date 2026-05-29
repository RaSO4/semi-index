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

#include "parser.h"
#include "meta.h"
#include "query.h"

#include "tPP.h"

char buf[MAX_LINE_SIZE];

#define Epsilon_or_Eta 1

int main(int argc, char **argv) {

    std::string I = "";
    std::string O = "";
    // double E = Epsilon_or_Eta ? DEFAULT_EPSILON : DEFAULT_ETA;
    double E = 0;
    int compress_level = DEFAULT_COMPRESS_LEVEL;

    int opt;
    while((opt = getopt(argc, argv, "I:O:E:L:")) != -1) {
        switch(opt) {
            case 'I' :
                I = optarg;
                break ;
            case 'O' :
                O = optarg;
                break ;
            case 'E' :
                E = (double) atoi(optarg) / 1000.0;
                break ;
            case 'L' :
                compress_level = atoi(optarg);
                break ;
            case '?' :
                return 1;
            default :
                return 1;
        }
    }

    if(I == "") { puts("Error: No input file"); return 1; }
    if(O == "") { puts("Error: No output file"); return 1; }
    

    Meta *meta = new Meta();

    // Parse
    //Parser *parser = new EpsilonParser();
    //Parser *parser = new TermParser();
    //Parser *parser = new PosTermParser();
    //Parser *parser = new MetaParser();
    MetaParser *parser = new MetaParser();
    parser->init();
    parser->parse(I, E, meta);
    // parser->group(meta, meta);

    printf("build template succeed on %s %.3lf, total: template %lu, dict %d, line %d\n", Epsilon_or_Eta ? "Epsilon" : "Eta",
     E, meta->T.size(), meta->dtot, meta->linetot);
    // meta->build(I, std::vector<DICT_H::Dict*>());
    parser->build(meta, I);
    printf("fill template succeed\n");


    // compress
    meta->compress(O, compress_level, true);
    printf("compress succeed\n");
    // meta->demo();


    // gc
    delete parser;
    delete meta;
    return 0; 
}