
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <vector>
#include <cstdio>
#include <stdlib.h>
#include <unistd.h>
#include <thread>
#include <chrono>

#include "str.h"
#include "template.h"
#include "constant.h"
#include "utils.h"

#include "table.h"
#include "index.h"
#include "meta.h"

#include "query.h"

#include "tPP.h"

int query(Meta *meta, QueryEngine *QEngine, const std::string &query_string, bool if_record_the_text, int fileId) {
    QEngine->clean_QueryResult();
    QEngine->query(query_string);
    
    FILE *fo = stdout;
    int tot = QEngine->Res->result.size();
    int output_counter = 0;
    for(auto it = QEngine->Res->result.begin(); it != QEngine->Res->result.end(); it ++) {
        if(if_record_the_text == true) {
            fprintf(fo, "   -   FileId %d LineId %d, Text: <%s>\n", fileId, it->first + 1, it->second.c_str());
            if(output_counter ++ >= 3) { fprintf(fo, "  -  ...\n"); break; }
        } else fprintf(fo, "%d\n", it->first + 1);
    }
    
    printf("query on <%s> finished, find %d in line %d, decompressed Dict tot: %d, Index PostingList tot: %d, Abstract %d, UnitPos %d, Unit %d, Table tot: %d\n",
        query_string.c_str(), QEngine->Res->restot, tot, 
        QEngine->decompressedCount_Dict(),
        QEngine->decompressedCount_Index_PostingList(),
        QEngine->decompressedCount_ab(),
        QEngine->decompressedCount_Pos_unit(),
        QEngine->decompressedCount_unit(),
        QEngine->decompressedCount_Table());
    return QEngine->Res->restot;
}
void init(int i, std::vector<Meta *> &metalist, std::vector<QueryEngine *> &QEnginelist,
        const std::vector<int> &valid_fid, const std::string &I, std::pair<int, int> metaMeta) {
    QEnginelist[i] = new QueryEngine(metalist[i], I + std::to_string(valid_fid[i]) + "/", metaMeta);
    printf("succeed in initialize file %d\n", valid_fid[i]);
}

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



    // Read meta
    FILE *fm = fopen((I + "meta").c_str(), "r");
    if(fm == NULL) { puts("Error: Cannot open meta file"); return 1; }
    std::vector<int> valid_fid;
    int ftot; fscanf(fm, "%d", &ftot);
    for(int i = 0; i < ftot; i++) { 
        int fid; fscanf(fm, "%d", &fid);
        valid_fid.push_back(fid);
    }
    fclose(fm);

    // Read metaMeta
    FILE *fmm = fopen((I + "metaMeta").c_str(), "r");
    if(fmm == NULL) { puts("Error: Cannot open metaMeta file"); return 1; }
    std::vector<std::pair<int, int>> metaMeta;
    fscanf(fmm, "%d", &ftot);
    for(int i = 0; i < ftot; i++) { 
        std::pair<int, int> metaMetanw; fscanf(fmm, "%d%d", &metaMetanw.first, &metaMetanw.second);
        metaMeta.push_back(metaMetanw);
    }
    fclose(fmm);

    auto startinit = std::chrono::high_resolution_clock::now();
    std::vector<Meta *> metalist;
    std::vector<QueryEngine *> QEnginelist;
    for(int i = 0; i < valid_fid.size(); i++) {

        metalist.push_back(nullptr);
        QEnginelist.push_back(nullptr);
    }
#if 0
    std::vector<std::thread> initt;
    for(int i = 0; i < valid_fid.size(); i ++ ) {
        initt.push_back(std::thread(init, i, std::ref(metalist), std::ref(QEnginelist), std::cref(valid_fid), I));
    }
    for(int i = 0; i < valid_fid.size(); i ++ ) {
        initt[i].join();
    }
#else
    for(int i = 0; i < valid_fid.size(); i ++ ) {


    }
#endif
    auto endinit = std::chrono::high_resolution_clock::now();
    auto durationinit = std::chrono::duration_cast<std::chrono::milliseconds>(endinit - startinit);

    // query
    while(fgets(buf, MAX_LINE_SIZE, stdin)) {
        int bl = strlen(buf);
        if(buf[bl - 1] == '\n') {
            buf[bl - 1] = '\0';
            bl --;
        }

        std::string query_string(buf);
        if(query_string == "end") break;



        // query
#if 0
        auto start = std::chrono::high_resolution_clock::now();
        std::vector<std::thread> trds;
        for(int i = 0; i < valid_fid.size(); i++) {
            trds.push_back(std::thread(query, metalist[i], QEnginelist[i], query_string, if_record_the_text, valid_fid[i])); 
        }
        for(int i = 0; i < valid_fid.size(); i++) {
            trds[i].join();
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        printf("\n    -   query on <%s> finished, find - in line - within time %.3lfs, initialize time %.3lfs\n",
            query_string.c_str(), (double)duration.count()/1000.0, durationinit.count() / 1000.0);
#else
        int restot = 0;
        int totot = 0;
        int decompressedCount_Dict = 0;
        int decompressedCount_Index_PostingList = 0;
        int decompressedCount_Table = 0;
        int decompressedCount_ab = 0;
        int decompressedCount_Pos_unit = 0;
        int decompressedCount_unit = 0;
        double st = clock();
        for(int i = 0; i < valid_fid.size(); i ++ ) {
            
            
            metalist[i] = new Meta();
            QEnginelist[i] = new QueryEngine(metalist[i], I + std::to_string(valid_fid[i]) + "/", metaMeta[i]);
            printf("succeed in initialize file %d\n", valid_fid[i]);
            Meta *meta = metalist[i];
            QueryEngine *QEngine = QEnginelist[i];
            QEngine->clean_QueryResult();
            QEngine->query(query_string);
            
            int tot = QEngine->Res->result.size();
            int output_counter = 0;
            for(auto it = QEngine->Res->result.begin(); it != QEngine->Res->result.end(); it ++) {
                if(if_record_the_text == true) {
                    fprintf(fo, "   -   FileId %d LineId %d, Text: <%s>\n", valid_fid[i], it->first + 1, it->second.c_str());
                    if(output_counter ++ >= 3 && O == "") { fprintf(fo, "  -  ...\n"); break; }
                } else fprintf(fo, "%d\n", it->first + 1);
            }

            restot += QEngine->Res->restot;
            totot += tot;

            decompressedCount_Dict += QEngine->decompressedCount_Dict();
            decompressedCount_Index_PostingList += QEngine->decompressedCount_Index_PostingList();
            decompressedCount_Table += QEngine->decompressedCount_Table();
            decompressedCount_ab += QEngine->decompressedCount_ab();
            decompressedCount_Pos_unit += QEngine->decompressedCount_Pos_unit();
            decompressedCount_unit += QEngine->decompressedCount_unit();

            printf("query on <%s> finished, find %d in line %d, decompressed Dict tot: %d, Index PostingList tot: %d, Abstract %d, UnitPos %d, Unit %d, Table tot: %d\n",
             query_string.c_str(), QEngine->Res->restot, tot, 
             QEngine->decompressedCount_Dict(),
             QEngine->decompressedCount_Index_PostingList(),
             QEngine->decompressedCount_ab(),
             QEngine->decompressedCount_Pos_unit(),
             QEngine->decompressedCount_unit(),
              QEngine->decompressedCount_Table());
            if(restot > DEFAULT_QUERY_OUTPUT_LIMIT) break;
        }
        double ed = clock();


        // finish
        printf("\n    -   query on <%s> finished, find %d in line %d within query time %.3lfs initialize time %.3lfs,\
 decompressed Dict tot: %d, Index PostingList tot: %d, Abstract %d, UnitPos %d, Unit %d, Table tot: %d\n",
             query_string.c_str(), restot, totot, double(ed - st) / CLOCKS_PER_SEC, durationinit.count() / 1000.0,
             decompressedCount_Dict,
             decompressedCount_Index_PostingList,
             decompressedCount_ab,
             decompressedCount_Pos_unit,
             decompressedCount_unit,
              decompressedCount_Table
            );
#endif
    }

    if(DEBUG_FOR_QUERY) system("free -m");
    if(O != "") {
        fclose(fo);
    }

    for(int i = 0; i < valid_fid.size(); i++) {
        delete metalist[i];
        delete QEnginelist[i];
        // printf("delete file %d\n", valid_fid[i]);
    } 
    return 0;
}