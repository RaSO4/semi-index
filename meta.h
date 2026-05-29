#pragma once

#include <cstring>
#include <vector>
#include <map>
#include <queue>
#include <fstream>

#include "str.h"
#include "template.h"
#include "constant.h"
#include "utils.h"

#include "dict.h"
#include "table.h"
#include "index.h"

#include "abstract.h"
#include "unit.h"

#include "tPP.h"

struct metaMeta;

class Meta {
    public:

    std::string UnitPath;

    std::vector<Template *> T;
    std::vector<DICT_H::Dict *> dict;
    std::vector<Table *> table;
    std::vector<Index_Template *> index;
    std::vector<Unit_Template *> unit;
    std::vector<Abstract *> ab;

    std::map<int, std::vector<int> > dict_map;
    std::map<int, std::vector<bool> > if_unit;

    std::vector<int> IndexCount;
    std::vector<int> BlockCount;
    std::vector<int> ubtot;

    std::map<int, bool> if_deserialized_dict;
    std::map<std::pair<int, int>, bool> if_deserialized_block;
    std::map<std::pair<int, int>, bool> if_deserialized_index_Header;
    std::map<std::pair<int, int>, bool> if_deserialized_index_PostingList;
    std::map<std::pair<int, int>, bool> if_deserialized_abstract;
    std::map<std::pair<int, std::pair<int, int>>, bool> if_deserialized_unit;

    std::map<int, bool> empty_dict_rec;
    // std::map<std::pair<int, int>, int> empty_index_PostingList_rec;
    // std::map<int, bool> empty_index_rec;

    std::map<int, std::pair<int, int>> offset_dict;
    std::map<std::pair<int, int>, std::pair<int, int>> offset_table;
    std::map<std::pair<int, int>, std::pair<int, int>> offset_index_Header;
    std::map<std::pair<int, int>, std::pair<int, int>> offset_index_PostingList;
    std::map<std::pair<int, int>, std::pair<int, int>> offset_abstract;
    std::map<std::pair<int, std::pair<int, int>>, std::pair<int, int>> offset_unit;


    int ttot;
    int dtot;
    int linetot;
    int compress_level;
    std::vector<int> Eid;

    bool delim[128];

    // build
    /**
     * @brief build function, T, dict_map, ttot, dtot, linetot, Eid must be initialized
     */
    // void build(const std::string &Ipath, const std::vector<DICT_H::Dict *> &ex );

    // compress
    /**
     * @brief compress function, T, dict, table, index, dict_map, ttot, dtot, linetot, compress_level, Eid must be full initialized
     */
    std::pair<int, int> compress(const std::string &Opath, int compress_level, bool if_generate_metaMeta);

    // decompress
    void decompress_Init(const std::string &Idir_path, std::pair<int, int> metaMeta);
    void decompress_Dict_byId(const int &decompress_Dict_Id);
    void decompress_Block_byId(const int &decompress_Table_Id, const int &BlockId);
    
    void decompress_Index_Header_byId(const int &decompress_Index_Id, const int &PosId);
    void decompress_Index_PostingList_byId(const int &decompress_Index_Id, const int &PosId);

    void decompress_Abstract_byId(const int &Tid, const int &PosId);
    void decompress_Unit_byId(const int &decompress_Unit_Id, const int &PosId, const int &uid);

    void decompress_all(const std::string Ipath, const std::string &Opath, std::pair<int, int> metaMeta);

    // () and ~()
    Meta();
    ~Meta();

    // checkers
    // bool check_if_can_compress() const;  // need to be complete
    // bool check_if_decompress_complete(int Tid) const;
    // bool check_if_decompress_complete() const;

    // demo and debug
    void demo() const;
    void getline(int Tid, int BlockId, int lid_in_block, std::ostringstream &oss) const;
    std::string getline(int Tid, int BlockId, int lid_in_block) const;
    // void param(std::string Param, int value);
};