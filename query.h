#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

#include "dict.h"
#include "table.h"
#include "index.h"

#include "meta.h"

#include "tPP.h"

namespace QUERY { 

    struct QueryPlan {
        int TemplateId;

        std::map<int, std::string> to_query_list;

        inline void add(const int &PosId, const std::string &Term) { to_query_list[PosId] = Term; }
    };

    struct QueryResult {
        std::map<int, std::string> result;
        int restot;

        inline void addResult(const int &Lineid, const std::string &Line) { result[Lineid] = Line; restot++; }
        inline bool ifExist(const int &Lineid) const { return result.find(Lineid) != result.end(); }
        inline void clear() { result.clear(); restot = 0; }
        inline const std::string& getLine(const int &Lineid) const { return result.at(Lineid); }
    };

    class Query {
        public:
        Query() = delete;
        Query(int Tid, Meta *meta) : Tid(Tid), meta(meta) {};
        ~Query() {};

        // bool if_deserialized() const;
        // void deserialize();
        void getResult(const QUERY::QueryPlan &query_plan, QUERY::QueryResult *query_result);

        private:

        int Tid;
        Meta *meta;
    };

}


class QueryEngine {
    public:
    

    // query related 
    QUERY::QueryResult *Res;
    
    // () and ~()
    QueryEngine() = delete;
    QueryEngine(Meta *meta, std::string I, std::pair<int, int> metaMeta);
    ~QueryEngine();

    // main functions
    void clean_QueryResult();
    void query(const std::string &query);

    // statistics
    int decompressedCount_Dict();
    int decompressedCount_Index_Header();
    int decompressedCount_Index_PostingList();
    int decompressedCount_ab();
    int decompressedCount_Pos_unit();
    int decompressedCount_unit();
    int decompressedCount_Table();
    bool if_output_log;

    private:
    
    char buf[MAX_LINE_SIZE];
    Meta *meta;
    
    std::vector<QUERY::Query *> Q;
};