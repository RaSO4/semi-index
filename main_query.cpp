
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

#include "table.h"
#include "index.h"
#include "meta.h"

#include "query.h"

#include "tPP.h"


#define DEBUG_FOR_QUERY 0

int main(int argc, char *argv[]) {
    if(DEBUG_FOR_QUERY) system("free -m");
    
    std::string I = "";
    std::string O = "";
    bool if_record_the_text = false;

    char buf[MAX_LINE_SIZE];

    int opt;
    while((opt = getopt(argc, argv, "I:RO:")) != -1) {
        switch(opt) {
            case 'I' :
                I = optarg;
                break ;
            case 'R' :
                if_record_the_text = true;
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
    
    FILE *fo = NULL;
    if(O != "") {
        fo = fopen(O.c_str(), "w");
        if(fo == NULL) { puts("Error: Cannot open output file"); return 1; }
    }
    else fo = stdout;

    FILE *fmm = fopen((I + "/metaMeta").c_str(), "r");
    std::pair<int, int> metaMeta;
    fscanf(fmm, "%d%d", &metaMeta.first, &metaMeta.second);
    fclose(fmm);

    Meta *meta = new Meta();
    QueryEngine QEngine(meta, I, metaMeta);
    puts("QueryEngine initialize succeed");

    while(fgets(buf, MAX_LINE_SIZE, stdin)) {
        int bl = strlen(buf);
        if(buf[bl - 1] == '\n') {
            buf[bl - 1] = '\0';
            bl --;
        }

        std::string query_string(buf);
        if(query_string == "end") break;
        QEngine.query(query_string);

        int tot = QEngine.Res->result.size();
        int output_counter = 0;
        for(auto it = QEngine.Res->result.begin(); it != QEngine.Res->result.end(); it ++) {
            if(if_record_the_text == true) {
                fprintf(fo, "  -  LineId: %d: Text: <%s>\n", it->first + 1, it->second.c_str());
                if(output_counter ++ >= 10 && O == "") { fprintf(fo, "  -  ...\n"); break; }
            } else fprintf(fo, "%d\n", it->first + 1);
        }
        printf("query on <%s> finished, find %d in line %d, decompressed Dict tot: %d, Index PostingList tot: %d, Abstract %d, UnitPos %d, Unit %d, Table tot: %d\n\n",
             query_string.c_str(), QEngine.Res->restot, tot, 
             QEngine.decompressedCount_Dict(),
             QEngine.decompressedCount_Index_PostingList(),
             QEngine.decompressedCount_ab(),
             QEngine.decompressedCount_Pos_unit(),
             QEngine.decompressedCount_unit(),
              QEngine.decompressedCount_Table());
    }

    if(DEBUG_FOR_QUERY) system("free -m");
    if(O != "") {
        fclose(fo);
    }
    delete meta;
    return 0;
}