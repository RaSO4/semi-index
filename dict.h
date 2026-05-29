#pragma once

#include <vector>
#include <map>
#include <string>
#include <sstream>
#include <algorithm>

#include "str.h"
#include "template.h"
#include "utils.h"
#include "constant.h"


namespace DICT_H {
    class Dict {
        public:
        Dict();
        ~Dict();

        // WARNING: insert() DO NOT CHECK whether term already exists!!!!
        int insert(const std::string &term);
        int getId(const std::string &term) const;
        const std::string &getTerm(const int &id) const;
        int getTermCount() const;
        int getTermWeight(int TermId) const;
        int getUnSortedTermId(const int SortedTermId) const;

        void serialize(std::ostringstream &oss);

        friend class Index;
        friend class Index_Template;

        // reconstruct dict 
        void addTermWeight(int TermId, int weight);
        void reconstruct();
        int getNewTermId(int TermId) const;

        // after deserialize
        void deserialize(const std::string &data);
        int getId_de(const std::string &term) const;
        const std::string &getTerm_de(const int TermId) const;

        private:
        std::map<std::string, int> dict;
        std::vector<std::string> id2term;
        int term_cnt;

        std::vector<int> TermWeight;
        std::map<int, int> NewTermId;
        // std::vector<std::pair<int, int>> vec;
        std::vector<std::pair<int, std::string>> vec;

        // after deserialize
        std::vector<std::string> vec_de;
    };
}