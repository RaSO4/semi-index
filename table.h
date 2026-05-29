#pragma once

#include <string>
#include <sstream>

#include "str.h"
#include "template.h"
#include "utils.h"
#include "constant.h"
#include "IO.h"

#include "dict.h"


class Block {
    public:
    Block(const std::vector<DICT_H::Dict *> &dict);
    ~Block();
    Block() = delete;
    
    std::vector<DICT_H::Dict *> dict;

    int linetot;
    std::vector<std::vector<int> *> Line;
    std::vector<int> LineId;

    int addNewLine(int Lineid);

    void serialize(std::vector<char> &byteStream) const;
    void deserialize(const std::vector<char> &byteStream, int Variable_cnt);
};


class Table {
    public:

    // () and ~()
    Table(Template *T, const std::vector<DICT_H::Dict *> &dict_, const std::vector<int> &dict_map, int blocktot);
    ~Table();
    Table() = delete;

    // insert related
    int addNewLine(int BlockId, int Lineid);
    void push_back(int BlockId, int lid_in_block, int TermId);
    void update(int BlockId, int lid_in_block, int PosId, int TermId);
    int getTermId(int BlockId, int lid_in_block, int PosId) const;

    // serialize and deserialize
    void serialize(std::vector<char> &byteStream, int BlockId) const;
    void deserialize(const std::vector<char> &byteStream, int BlockId);

    // stats
    int getBlockCount() const;
    int getlid_in_block(int Lid, int BlockId) const;
    int getLid(int lid_in_block, int BlockId) const;
    int getMinLineId(int BlockId) const;
    int getMaxLineId(int BlockId) const;



    private:
    std::vector<Block *> block;

    Template *t;
    std::vector<DICT_H::Dict *> dict;
};