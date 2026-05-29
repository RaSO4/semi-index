#pragma once

#include <string>
#include <sstream>

#include "str.h"
#include "goodchar.h"
#include "template.h"
#include "utils.h"
#include "constant.h"

#include "dict.h"

#include "abstract.h"


namespace UNIT {
    // int get_ubid(int BlockId);
    // int get_lid_in_ub(int lid);
    // to be finish
};

class UnitBlock {
    public:
    
    // before serialize
    UnitBlock();
    std::vector<std::string *> u[DEFAULT_UNIT_BLOCK_RATIO];
    void insert(int ubid, const std::string& src); // ubid: 0 1 2 3 4
    void serialize(std::ostringstream &oss) const;
    
    // after deserialize
    void deserialize(const std::string &data);
    char** du[DEFAULT_UNIT_BLOCK_RATIO];
    int siz[DEFAULT_UNIT_BLOCK_RATIO];
    bool find(int ubid, const std::string& src) const;
    std::string get(int ubid, int lid_in_ub) const;

    ~UnitBlock();
};


class Unit {
    public:
    Unit(int ubtot);
    Unit() = delete;
    ~Unit();

    // before serialize
    void insert(int BlockId, const std::string& src);
    void serialize(std::ostringstream &oss, int uid) const;
    void serializeAb(std::ostringstream &oss) const;

    // after deserialize
    void deserializeAb(const std::string &data);
    void deserialize(const std::string &data, int uid);
    bool findAb(int uid, const std::string& src) const;
    std::vector<int> find(int uid, const std::string& src) const; // return ubid
    std::string get(int BlockId, int lid_in_ub) const;

    private:
    std::vector<UnitBlock *> ub;
    std::vector<Abstract *> ab;
    std::vector<bool> if_deserialize;
    int ubtot;
};


class Unit_Template {
    public:
    Unit_Template(int ubtot, Template *t, const std::vector<bool> &if_unit);
    Unit_Template() = delete;
    ~Unit_Template();

    // before serialize
    void insert(int PosId, int BlockId, const std::string& src);
    void serialize(int PosId, int uid, std::ostringstream &oss) const;
    void serializeAb(int PosId, std::ostringstream &oss) const;

    // after deserialize
    void deserializeAb(int PosId, const std::string &data);
    void deserialize(int PosId, int uid, const std::string &data);
    // bool findAb(int PosId, const std::string &src) const;
    bool findbAb(int PosId, int uid, const std::string &src) const;
    std::vector<int> find(int PosId, int uid, const std::string &src) const; // return BlockId
    std::string get(int PosId, int BlockId, int lid_in_ub) const;

    // stat
    int get_ubtot() const;

    private:
    std::vector<Unit * > unit;
    // std::vector<Abstract * > ab;
    std::vector<bool> if_unit;
    const Template *t;
    int ubtot;
};