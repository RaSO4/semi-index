#pragma once

#include <vector>
#include <map>
#include <string>
#include <sstream>
#include <set>

#include "str.h"
#include "template.h"
#include "utils.h"
#include "constant.h"

#include "dict.h"
#include "table.h"

namespace INDEX {
    struct Node { int BlockId, nxt; };
};

#ifndef DO_NOT_USE_INDEX_HEADER
class Index_Header {
    public:
    std::map<int, int> d;
    int TermTotal;

    DICT_H::Dict *dict;

    int insert(int TermId);
    int getId(int TermId) const;

    void serialize(std::ostringstream &oss);
    void deserialize(std::istringstream &iss);

    Index_Header(DICT_H::Dict *dict);
    ~Index_Header();
};
#else
class Index_Header {
    public:
    DICT_H::Dict *dict;

    int insert(int TermId);
    int getId(int TermId) const;


    Index_Header(DICT_H::Dict *dict);
    ~Index_Header();
};
#endif

class Index_PostingList {
    public:
    std::vector<int> c;
    std::vector<INDEX::Node> b;

    Index_Header * index_header;

    void serialize(std::ostringstream &oss, int max_block_Id);
    void deserialize(std::istringstream &iss, std::vector<int> &term_count, int max_block_Id); // 这个函数的实现非常非常差劲！！！

    Index_PostingList(Index_Header *header);
    ~Index_PostingList();
};

class Index {
    public:
    Index(DICT_H::Dict *dict, Index_Header *index_header, Index_PostingList *index_posting_list);
    ~Index();

    int getId(const std::string &term) const;
    // int getTernCount(const int TermId) const;
    // int getTermCount(const std::string &Term) const;

    // bool if_exist(const std::string &term) const;
    // bool if_exist(const int TermId) const;
    // int getTermId_withExistencyCheck(const std::string &term);

    int insert(const std::string &term, int BlockId);

#ifndef DO_NOT_USE_INDEX_HEADER
    void serialize_Header(std::ostringstream &ss);
    /**
     * @brief dict must be serialized before!!
     */
    void deserialize_Header(std::istringstream &ss);
#endif
    void serialize_PostingList(std::ostringstream &ss, int max_block_Id);
    void deserialize_PostingList(std::istringstream &ss, int max_block_Id);

    private:

    DICT_H::Dict *dict;
    Index_Header * index_Header;
    Index_PostingList * index_PostingList;

    std::vector<int> term_count;

    friend class Index_Template;
};

class Index_Template {
    public:
    Index_Template(Template *T, Table *ta, const std::vector<DICT_H::Dict *> &dict, const std::vector<int> &dict_map);
    ~Index_Template();
    Index_Template() = delete;

    void insert(const Template_noDelim & L, int Lid);
    void insert(const char *src, int Lid, const bool *delim);

#ifndef DO_NOT_USE_INDEX_HEADER
    void serialize_Header(std::ostringstream &data, int PosId);
    void deserialize_Header(const std::string &data, int PosId);
#endif
    void serialize_PostingList(std::ostringstream &data, int PosId);
    void deserialize_PostingList(const std::string &data, int PosId, int max_block_Id);

    std::pair<int, int> getBid_lid_in_block(int Lineid) const;
    int getLid(int lid_in_block, int BlockId) const;
    const std::string getline(int lid_in_block, int BlockId) const;
    const std::string getLine(int Lineid) const;

    int getPosArraySize() const;
    int getTermCount(int PosId, int TermId) const;
    // int getTermCount(int PosId, const std::string &Term) const;

    // index for query
    int getHead(int PosId, int TermId) const noexcept;
    int getBlockId_b(int PosId, int PosArrayId) const;
    int getNext_b(int PosId, int PosArrayId) const;
    /**
     * @brief powful getId func() that could check if term really exists
     */
    int getTermId(const std::string &Term, int PosId) const; 

    // block
    int getBlockId(int lid) const;
    int getlid_in_block(int lid) const;
    int getlid(int lid_in_block, int BlockId) const;
    int getLowlid(int BlockId) const;
    int getUplid(int BlockId) const;

    int linetot;

    private:
    Template *t;
    Table *table;
    std::vector<Index *> index;
};