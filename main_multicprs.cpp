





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
#include "parser.h"
#include "query.h"

#include "tPP.h"

typedef long long ll;
bool fexist(std::string fname) {
    std::ifstream file(fname);
    return file.good();
}
ll fsize(std::string fname) {
    std::ifstream file(fname.c_str(), std::ios::binary);
    if (!file.is_open()) { return 0ll; }
    file.seekg(0, std::ios::end);
    ll file_size = file.tellg();
    file.close();
    return file_size;
}
ll Usize(std::string uname) {
    std::vector<std::string> appends = {
        "dict",
        "extra",
        "indexPostingList",
        "meta",
        "table",
        "unit",
        "ab",
    };
    ll total = 0ll;
    for(auto append : appends) {
        std::string fname = uname + append;
        total += fsize(fname);
    }
    return total;
}

int main(int argc, char **argv) {
    std::string I = "";
    std::string O = "";

    int opt;
    int compress_level = 10;
    while((opt = getopt(argc, argv, "I:O:L:")) != -1) {
        switch(opt) {
            case 'I' :
                I = optarg;
                break ;
            case 'O' :
                O = optarg;
                break ;
            case 'L':
                compress_level = atoi(optarg);
                break;
            case '?' :
                return 1;
            default :
                return 1;
        }
    }

    if(I == "") { puts("Error: No input file"); return 1; }
    if(O == "") { puts("Error: No output file"); return 1; }
    

    // prepare
    system(("rm -rf " + O).c_str());
    system(("mkdir -p " + O).c_str());

    // compress
    std::vector<int> valid_fid;
    std::vector<int> fail_fid;
    std::vector<std::pair<int, int>> metaMeta;
    ll log = 0ll, res = 0ll;
    for(int fid = 0; fid < 500; fid ++) {
        std::string fname = I + std::to_string(fid) + ".log";
        std::string uname = O + std::to_string(fid) + "/";

        if(fexist(fname) == false) continue;

        valid_fid.push_back(fid);
        system(("mkdir " + uname).c_str());

        Meta *meta = new Meta();
        // Parser *parser = new MetaParser();
        MetaParser *parser = new MetaParser();

        parser->init();
        parser->parse(fname, 0, meta);
        parser->build(meta, fname);
        auto mm = meta->compress(uname, compress_level, false);
        metaMeta.push_back(mm);

        ll fsiz = fsize(fname);
        ll Usiz = Usize(uname);
        double ratio = (double) fsiz / (double) Usiz;
        log += fsiz, res += Usiz;
        printf("    -  fileId %d done, path: %s, ratio: %.3lf\n", fid, fname.c_str(), ratio);

        delete meta;
        delete parser;
    }


    // generate .meta file
    FILE *fp = fopen((O + "meta").c_str(), "w");
    fprintf(fp, "%lu\n", valid_fid.size());
    for(int i = 0; i < valid_fid.size(); i++) {
        fprintf(fp, "%d\n", valid_fid[i]);
    }
    fclose(fp);

    FILE *fmm = fopen((O + "metaMeta").c_str(), "w");
    fprintf(fmm, "%lu\n", metaMeta.size());
    for(int i = 0; i < metaMeta.size(); i++) {
        fprintf(fmm, "%d %d\n", metaMeta[i].first, metaMeta[i].second);
    }
    fclose(fmm);



    double ratio = (double) log / (double) res;
    printf("    -  compress on %s complete, success file: %d, total ratio: %.3lf\n", I.c_str(), (int)valid_fid.size(), ratio);
    


    return 0;
}