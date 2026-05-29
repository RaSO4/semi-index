#include "meta.h"

Meta::Meta() {
    this->UnitPath = null_string;
    
    this->T.clear();
    this->dict.clear();
    this->table.clear();
    this->index.clear();
    this->unit.clear();
    this->ab.clear();

    this->dict_map.clear();
    this->if_unit.clear();

    this->BlockCount.clear();

    this->if_deserialized_dict.clear();
    this->if_deserialized_index_Header.clear();
    this->if_deserialized_index_PostingList.clear();
    this->if_deserialized_block.clear();
    this->if_deserialized_abstract.clear();
    this->if_deserialized_unit.clear();

    this->empty_dict_rec.clear();
    // this->empty_index_PostingList_rec.clear();
    // this->empty_index_rec.clear();
    this->offset_dict.clear();
    this->offset_index_Header.clear();
    this->offset_index_PostingList.clear();
    this->offset_table.clear();
    this->offset_abstract.clear();
    this->offset_unit.clear();

    this->ttot = 0;
    this->dtot = 0;
    this->linetot = 0;
    this->compress_level = 0;
    this->Eid.clear();

    setDelim(this->delim);
}

Meta::~Meta() {

    for(int i = 0; i < index.size(); i++) delete index[i];
    for(int i = 0; i < table.size(); i++) delete table[i];
    for(int i = 0; i < dict.size(); i++) delete dict[i];
    for(int i = 0; i < ab.size(); i++) delete ab[i];
    for(int i = 0; i < unit.size(); i++) delete unit[i];
    for(int i = 0; i < T.size(); i++) {
        // printf("delete T[%d]\n", i);
        delete T[i];
        // printf("delete T[%d] done\n", i);
    }

    this->UnitPath = "";
    
    this->T.clear();
    this->dict.clear();
    this->table.clear();
    this->index.clear();

    this->dict_map.clear();
    this->if_unit.clear();

    this->BlockCount.clear();

    this->if_deserialized_dict.clear();
    this->if_deserialized_index_Header.clear();
    this->if_deserialized_index_PostingList.clear();
    this->if_deserialized_block.clear();
    this->if_deserialized_abstract.clear();
    this->if_deserialized_unit.clear();

    this->empty_dict_rec.clear();
    // this->empty_index_PostingList_rec.clear();
    // this->empty_index_rec.clear();
    this->offset_dict.clear();
    this->offset_index_Header.clear();
    this->offset_index_PostingList.clear();
    this->offset_table.clear();
    this->offset_abstract.clear();
    this->offset_unit.clear();

    this->ttot = 0;
    this->dtot = 0;
    this->linetot = 0;
    this->compress_level = 0;
    this->Eid.clear();
}

// void Meta::build(const std::string &Ipath, const std::vector<DICT_H::Dict *> &ex ) {

//     // check
//     if(Eid.size() != this->linetot) { puts("Error in Meta::build(): Eid.size() != this->linetot"); exit(1); }

//     // init dict, table, index
//     for(int i = 0; i < dtot; i++) this->dict.push_back(new DICT_H::Dict());
//     for(int i = 0; i < ttot; i++) this->table.push_back(new Table(T[i], dict, dict_map[i], 0));
//     for(int i = 0; i < ttot; i++) this->index.push_back(new Index_Template(T[i], table[i], dict, dict_map[i]));

//     // fill
//     FILE *fp = fopen(Ipath.c_str(), "r");
//     char buf[MAX_LINE_SIZE];
//     int Lineid = 0;
//     std::vector<Template_noDelim *> LineS;
//     std::vector<std::vector<int>> myLine;
//     for(int i = 0; i < ttot; i++) myLine.push_back(std::vector<int>());
//     while(fgets(buf, MAX_LINE_SIZE, fp)) {
//         int bl = strlen(buf);
//         if(buf[bl-1] == '\n') {
//             buf[bl-1] = '\0';
//             bl --;
//         }
//         // printf("Processing line %d\n", Lineid);

//         if(Eid[Lineid] < 0 || Eid[Lineid] > T.size()) {puts("Error: Invalid fa."); exit(1);}

//         myLine[Eid[Lineid]].push_back(Lineid);
//         LineS.push_back(new Template_noDelim(buf, delim));
//         // index[Eid[Lineid]]->insert(buf, Lineid, delim);
//         Lineid ++;
//     }
//     for(int i = 0; i < ttot; i++) for(int j = 0; j < myLine[i].size(); j ++)
//         index[i]->insert(*LineS[myLine[i][j]], myLine[i][j]);
//     for(int i = 0; i < LineS.size(); i ++) delete LineS[i];

//     fclose(fp);

//     for(int i = 0; i < table.size(); i ++) this->BlockCount.push_back(table[i]->getBlockCount());
//     for(int i = 0; i < index.size(); i ++) {
//         int Variable_cnt = 0;
//         for(int j = 0; j < T[i]->Vcnt; j ++) if(T[i]->if_constant[j] == false) Variable_cnt ++;
//         this->IndexCount.push_back(Variable_cnt);
//     }
// }

// bool Meta::check_if_can_compress() const {
//     return true;
//     if(Eid.size() != this->linetot) { puts("Error: Meta::check_if_can_compress()"); return false; }
//     for(int i = 0; i < this->linetot; i++) {
//         int Tid = Eid[i];
//         if(Tid < 0 || Tid >= this->ttot) {
//             puts("Error: Meta::check_if_can_compress()");
//             return false;
//         }
//     }
//     return true;
// }

std::pair<int, int> Meta::compress(const std::string &Opath, int compress_level, bool if_generate_metaMeta) {
    // if(check_if_can_compress() == false) { puts("Error on Mtea::compress()"); exit(1); }

    this->UnitPath = Opath;
    this->compress_level = compress_level;
    
    char buf[MAX_LINE_SIZE];

    // .metaMeta
    if(if_generate_metaMeta) {
        std::string metaMetaPath = Opath + "metaMeta";
        FILE *fmm = fopen(metaMetaPath.c_str(), "w");
        fprintf(fmm, "%d\n%d\n", this->ttot, compress_level);
        fclose(fmm);
        puts(".metaMeta generate succeed");
    }

    // .meta
    std::ostringstream osss;
    osss << dict.size() << "\n" << linetot << "\n";
    for(int i = 0; i < T.size(); i++) {
        std::string Template_example = tPP::generate_demo(T[i]);
        osss << Template_example << "\n";
    }
    for(int i = 0; i < ttot; i++) {
        for(int j = 0; j < T[i]->Vcnt; j++) {
            int type = 0;
            if(T[i]->if_constant[j] == false) type = 1;
            if(if_unit[i][j] == true) type = 2;
            osss << type << "\n";
        }
    }
    for(int i = 0; i < ttot; i++) {
        for(int j = 0; j < this->dict_map[i].size(); j++) osss << this->dict_map[i][j] << "\n";
    }
    for(int i = 0; i < ttot; i++) {
        osss << this->BlockCount[i] << "\n";
    }
    for(int i = 0; i < ttot; i++) {
        osss << this->IndexCount[i] << "\n";
    }
    for(int i = 0; i < ttot; i++) {
        osss << this->ubtot[i] << "\n";
    }
    for(int i = 0; i < ttot; i++) {
        osss << this->index[i]->linetot << "\n";
    }
    for(int i = 0; i < ttot; i++) {
        for(int j = 0; j < T[i]->Vcnt; j++) {
            if(T[i]->if_constant[j] == false) {
                this->ab[this->dict_map[i][j]]->serialize(osss);
                osss << "\n";
            }
        }
    }

    if(compress_level != -1) {
        std::string metaPath = Opath + "meta";
        FILE *fm = fopen(metaPath.c_str(), "wb");
        if(fm == NULL) {puts("Error: Can't open .meta file."); exit(1);}
        ZSTD::compressToFile(osss.str(), fm, compress_level);
        fclose(fm);
        puts(".meta generate succeed");
    }

// #ifdef DEMO_TEMPLATE
//     for(int i = 0; i < T.size(); i++) {
//         fprintf(fm, "T%d:  ", i);
//         tPP::fprint(fm, T[i]);
//     }
// #endif



    // .dict

    if(compress_level == -1) {
        for(int i = 0; i < dict.size(); i++) {
            std::string dictPath_i = Opath + std::to_string(i) + ".dict";
            std::ostringstream oss;
            dict[i]->serialize(oss);
            std::string data = oss.str();
            empty_dict_rec[i] = false;
            std::ofstream ofs(dictPath_i);
            if(ofs.is_open()) {
                ofs << data;
            } else { printf("Error: can't open dict file on DictId %d\n", i); exit(1); }
            ofs.close();
        }
    } else {
        std::string dictPath = Opath + "dict";
        for(int i = 0; i < dict.size(); i++) {
            std::ostringstream oss;
            dict[i]->serialize(oss);
            if(dict[i]->getTermCount() == 0) {
                empty_dict_rec[i] = true;
            } else {
                empty_dict_rec[i] = false;
                std::pair<int, int> offset = ZSTD::compressToFileBlock(oss, dictPath, compress_level);
                offset_dict[i] = offset;
            }
        }
    }
    puts(".dict generate succeed");



    // .index Header
    // 对齐
    for(int i = 0; i < T.size(); i++) {
        for(int Pos = 0; Pos < T[i]->Vcnt; Pos++) {
            if(this->T[i]->if_constant[Pos] == false) {
                offset_index_Header[std::make_pair(i, Pos)] = std::make_pair(-1, -1);
            }
        }
    }
#ifndef DO_NOT_USE_INDEX_HEADER
    if(compress_level == -1) {
        for(int i = 0; i < T.size(); i++) {
            for(int Pos = 0; Pos < T[i]->Vcnt; Pos++) {
                if(this->T[i]->if_constant[Pos] == false) {
                    std::string indexPath_i = Opath + int_to_string(i) + "_" + int_to_string(Pos) + ".indexHeader";
                    std::ostringstream oss;
                    index[i]->serialize_Header(oss, Pos);
                    std::string data = oss.str();
                    // if(index[i]->getPosArraySize() == 0) empty_index_rec[i] = true;
                    std::ofstream ofs(indexPath_i);
                    if(ofs.is_open()) {
                        ofs << data;
                    } else { puts("Error: can't open index file"); exit(1); }
                    ofs.close();
                    // printf(" - finish index %d\n", i);
                }
            }
        }
    } else {
        // compress version
        std::string indexPath = Opath + "indexHeader";
        for(int i = 0; i < T.size(); i++) {
            for(int Pos = 0; Pos < T[i]->Vcnt; Pos++) {
                if(this->T[i]->if_constant[Pos] == false) {
                    // printf(" - start index %d\n", i);
                    // printf(" - linetot : %d\n", index[i]->getPosArraySize());
                    std::ostringstream ss;
                    index[i]->serialize_Header(ss, Pos);
                    std::pair<int, int> offset = ZSTD::compressToFileBlock(ss, indexPath, compress_level);
                    offset_index_Header[std::make_pair(i, Pos)] = offset;
                    // printf(" - finish index %d\n", i);
                }
            }
        }
    }
#endif
    puts(".index Header generate suceed");





    // .index PostingList
    
    if(compress_level == -1) {
        for(int i = 0; i < T.size(); i++) {
            for(int Pos = 0; Pos < T[i]->Vcnt; Pos++) {
                if(this->T[i]->if_constant[Pos] == false) {
                    std::string indexPath_i = Opath + int_to_string(i) + "_" + int_to_string(Pos) + ".indexPostingList";
                    std::ostringstream oss;
                    index[i]->serialize_PostingList(oss, Pos);
                    std::string data = oss.str();
                    // if(index[i]->getPosArraySize() == 0) empty_index_rec[i] = true;
                    std::ofstream ofs(indexPath_i);
                    if(ofs.is_open()) {
                        ofs << data;
                    } else { puts("Error: can't open index file"); exit(1); }
                    ofs.close();
                    // printf(" - finish index %d\n", i);
                }
            }
        }
    } else {
        // compress version
        std::string indexPath = Opath + "indexPostingList";
        for(int i = 0; i < T.size(); i++) {
            for(int Pos = 0; Pos < T[i]->Vcnt; Pos++) {
                if(this->T[i]->if_constant[Pos] == false) {
                    // printf(" - start index %d\n", i);
                    // printf(" - linetot : %d\n", index[i]->getPosArraySize());
                    std::ostringstream ss;
                    index[i]->serialize_PostingList(ss, Pos);

                    // check if all zero
                    std::istringstream iss(ss.str());
                    std::string line;
                    bool tag = true;
#ifdef USE_INDEX_POSTINGLIST_ALL_ZERO_CHECKER
                    while(std::getline(iss, line)) {
                        if(line != "0 ") {
                            tag = false;
                            break;
                        }
                    }
#else
                    tag = false;
#endif
                    if(tag == true) {
                        // this->empty_index_PostingList_rec[std::make_pair(i, Pos)] = this->dict[dict_map[i][Pos]]->getTermCount();
                    }
                    else {
                        std::pair<int, int> offset = ZSTD::compressToFileBlock(ss, indexPath, compress_level);
                        offset_index_PostingList[std::make_pair(i, Pos)] = offset;
                        // printf(" - finish index %d\n", i);
                        // this->empty_index_PostingList_rec[std::make_pair(i, Pos)] = -1;
                    }
                }
            }
        }
    }
    puts(".index PostingList generate suceed");



    // .table

    if(compress_level == -1) {
        for(int i = 0; i < T.size(); i++) {
            for(int BlockId = 0; BlockId < table[i]->getBlockCount(); BlockId++) {
                // std::string tablePath_i = Opath + int_to_string(i) + "_" + int_to_string(BlockId) + ".table";
                // std::ostringstream oss;
                // table[i]->serialize(oss, BlockId);
                // std::string data = oss.str();

                // std::ofstream ofs(tablePath_i);
                // if(ofs.is_open()) {
                //     ofs << data;
                // } else { puts("Error: can't open table file"); exit(1); }
                // ofs.close();
            }
        }
    } else {
        // compress version
        std::string tablePath = Opath + "table";
        for(int i = 0; i < T.size(); i++) {
            for(int BlockId = 0; BlockId < table[i]->getBlockCount(); BlockId++) {
                std::vector<char> ByteStream;
                table[i]->serialize(ByteStream, BlockId);

                std::pair<int, int> offset = ZSTD::compressToFileBlock_ByteStream(ByteStream, tablePath, compress_level);
                offset_table[std::make_pair(i, BlockId)] = offset;
            }
        }
    }
    puts(".table generate succeed");



    // abstract

    if(compress_level == -1) {
        for(int i = 0; i < this->ttot; i++) {
            for(int j = 0; j < this->T[i]->Vcnt; j++) {
                if(this->if_unit[i][j] == true) {
                    std::string abPath_i = Opath + int_to_string(i) + "_" + int_to_string(j) + ".ab";
                    std::ostringstream oss;
                    unit[i]->serializeAb(j, oss);
                    std::string data = oss.str();

                    std::ofstream ofs(abPath_i);
                    if(ofs.is_open()) {
                        ofs << data;
                    } else { puts("Error: can't open table file"); exit(1); }
                    ofs.close();
                }
            }
        }
    } else {
        std::string abPath = Opath + "ab";
        for(int i = 0; i < this->ttot; i++) {
            for(int j = 0; j < this->T[i]->Vcnt; j++) {
                if(this->if_unit[i][j] == true) {
                    std::ostringstream oss;
                    unit[i]->serializeAb(j, oss);

                    std::pair<int, int> offset = ZSTD::compressToFileBlock(oss, abPath, compress_level);
                    offset_abstract[std::make_pair(i, j)] = offset;
                }
            }
        }
    }
    puts(".ab generate succeed");



    // unit

    if(compress_level == -1) {
        for(int i = 0; i < T.size(); i++) {
            for(int Pos = 0; Pos < T[i]->Vcnt; Pos++) {
                if(if_unit[i][Pos] == true) {
                    for(int k = 0; k < this->unit[i]->get_ubtot(); k++) {
                        std::string unitPath_i = Opath + int_to_string(i) + "_" + int_to_string(Pos) + "_" + int_to_string(k) + ".unit";
                        std::ostringstream oss;
                        unit[i]->serialize(Pos, k, oss);
                        std::string data = oss.str();
                        std::ofstream ofs(unitPath_i);
                        if(ofs.is_open()) {
                            ofs << data;
                        } else { puts("Error: can't open index file"); exit(1); }
                        ofs.close();
                    }
                }
            }
        }
    } else {
        std::string unitPath = Opath + "unit";
        for(int i = 0; i < T.size(); i++) {
            for(int Pos = 0; Pos < T[i]->Vcnt; Pos++) {
                if(if_unit[i][Pos] == true) {
                    for(int k = 0; k < this->unit[i]->get_ubtot(); k++) {
                        std::ostringstream ss;
                        unit[i]->serialize(Pos, k, ss);
                        std::pair<int, int> offset = ZSTD::compressToFileBlock(ss, unitPath, compress_level);
                        offset_unit[std::make_pair(i, std::make_pair(Pos, k))] = offset;
                    }
                }
            }
        }
    }
    puts(".unit generate succeed");






    // .extra

    if(compress_level != -1) {

        std::ostringstream oss;

        for(int i = 0; i < dict.size(); i++) {
            oss << (empty_dict_rec[i] ? 1 : 0) << "\n";
        }

        oss << offset_dict.size() << "\n";
        int lst = 0;
        for(auto &p : offset_dict) {
            oss << p.first << " " << p.second.first - lst << " " << p.second.second << "\n";
            lst = p.second.first;
        }
        oss << offset_index_Header.size() << "\n";
        lst = 0;
        for(auto &p: offset_index_Header) {
            oss << p.first.first << " " << p.first.second << " " << p.second.first - lst << " " << p.second.second << "\n";
            lst = p.second.first;
        }
        oss << offset_index_PostingList.size() << "\n";
        lst = 0;
        for(auto &p: offset_index_PostingList) {
            oss << p.first.first << " " << p.first.second << " " << p.second.first - lst << " " << p.second.second << "\n";
            lst = p.second.first;
        }
        oss << offset_table.size() << "\n";
        lst = 0;
        for(auto &p: offset_table) {
            oss << p.first.first << " " << p.first.second << " " << p.second.first - lst << " " << p.second.second << "\n";
            lst = p.second.first;
        }
        oss << offset_abstract.size() << "\n";
        lst = 0;
        for(auto &p: offset_abstract) {
            oss << p.first.first << " " << p.first.second << " " << p.second.first - lst << " " << p.second.second << "\n";
            lst = p.second.first;
        }
        oss << offset_unit.size() << "\n";
        lst = 0;
        for(auto &p: offset_unit) {
            oss << p.first.first << " " << p.first.second.first << " " << p.first.second.second << " " << p.second.first - lst << " " << p.second.second << "\n";
            lst = p.second.first;
        }


        std::string extraPath = Opath + "extra";
        FILE *fe = fopen(extraPath.c_str(), "wb");  // 使用二进制模式打开文件
        if(fe == NULL) { 
            puts("Error: can't open extra file"); 
            exit(1); 
        }
    
        ZSTD::compressToFile(oss.str(), fe, compress_level);

        fclose(fe);
        puts(".extra generate succeed");

    }


    return std::make_pair(this->ttot, compress_level);
}



// decompress

void Meta::decompress_Init(const std::string &Idir_path, std::pair<int, int> metaMeta) {
    this->UnitPath = Idir_path;
    this->ttot = metaMeta.first;
    this->compress_level = metaMeta.second;

    // .meta
    std::string line = "";
    if(compress_level != -1) {
        std::string metaPath = Idir_path + "meta";
        FILE *fm = fopen(metaPath.c_str(), "r");
        if(fm == NULL) { puts("Error: cannot open meta file"); exit(1); }

        ZSTD::decompressFromFile(fm, line, EXTRA_FILE_RAW_SIZE_LIMIT);
        fclose(fm);
    }
    std::istringstream iss(line);


    // fseek(fm, 0, SEEK_END);
    // long file_size = ftell(fm);
    // fseek(fm, 0, SEEK_SET);
    // std::string file_content(file_size, '\0');
    // fread(&file_content[0], 1, file_size, fm);
    // fclose(fm);
    // std::istringstream iss(file_content);
    // std::string line;

    // std::getline(iss, line); this->ttot = string_to_int(line);
    // std::getline(iss, line); this->compress_level = string_to_int(line);
    std::getline(iss, line); this->dtot = string_to_int(line);
    std::getline(iss, line); this->linetot = string_to_int(line);

    for(int i = 0; i < ttot; i++) {

        std::getline(iss, line);
        T.push_back(new Template(line.c_str(), delim));
    }
    for(int i = 0; i < ttot; i++) {
        if_unit[i] = std::vector<bool>(T[i]->Vcnt);
        for(int j = 0; j < T[i]->Vcnt; j++) {
            int type; iss >> type;
            T[i]->if_constant[j] = true;
            if_unit[i][j] = false;
            if(type >= 1) {
                T[i]->if_constant[j] = false;
                if(type == 2) if_unit[i][j] = true;
            }
        }
    }
    for(int i = 0; i < ttot; i++) {
        this->dict_map[i] = std::vector<int>(T[i]->Vcnt);
        for(int j = 0; j < T[i]->Vcnt; j++) {
            iss >> this->dict_map[i][j];
        }
    }
    this->BlockCount = std::vector<int>(ttot);
    for(int i = 0; i < ttot; i++) iss >> this->BlockCount[i];
    this->IndexCount = std::vector<int>(ttot);
    for(int i = 0; i < ttot; i++) iss >> this->IndexCount[i];
    this->ubtot = std::vector<int>(ttot);
    for(int i = 0; i < ttot; i++) iss >> this->ubtot[i];

    this->dict = std::vector<DICT_H::Dict*>(dtot);
    this->table = std::vector<Table *>(ttot);
    this->index = std::vector<Index_Template*>(ttot);
    this->unit = std::vector<Unit_Template *>(ttot);
    this->ab = std::vector<Abstract *>(dtot);
    for(int i = 0; i < dtot; i++) this->dict[i] = new DICT_H::Dict();
    for(int i = 0; i < ttot; i++) this->table[i] = new Table(T[i], dict, dict_map[i], BlockCount[i]);
    for(int i = 0; i < ttot; i++) this->index[i] = new Index_Template(T[i], table[i], dict, dict_map[i]);
    for(int i = 0; i < ttot; i++) this->unit[i] = new Unit_Template(ubtot[i], T[i], if_unit[i]);
    for(int i = 0; i < dtot; i++) this->ab[i] = new Abstract("");

    for(int i = 0; i < ttot; i++) {
        iss >> this->index[i]->linetot;
    }
    std::getline(iss, line);
    for(int i = 0; i < ttot; i++) {
        for(int j = 0; j < T[i]->Vcnt; j++) {
            if(T[i]->if_constant[j] == false) {
                std::getline(iss, line);
                this->ab[this->dict_map[i][j]]->deserialize(line);
            }
        }
    }
    puts(".meta deserialize succeed");
    printf("Template count: %d,  Dict count: %d,  Line count: %d,  compress level: %d\n", ttot, dtot, linetot, compress_level);

    // .extra

    if(compress_level != -1) {
        std::string extraPath = Idir_path + "extra";
        FILE *fe = fopen(extraPath.c_str(), "r");
        if(fe == NULL) { puts("Error: can not open extra file."); exit(1); }

        std::string data;
        ZSTD::decompressFromFile(fe, data, EXTRA_FILE_RAW_SIZE_LIMIT);
        std::istringstream iss(data);

        fclose(fe);

        for(int i = 0; i < dtot; i++) {
            int tag;
            iss >> tag;
            this->empty_dict_rec[i] = tag;
        }

        // int empty_postinglist_rec;
        // iss >> empty_postinglist_rec;
        // for(int i = 0; i < empty_postinglist_rec; i++) {
        //     int Tid, PosId, tag;
        //     iss >> Tid >> PosId >> tag;
        //     this->empty_index_PostingList_rec[std::make_pair(Tid, PosId)] = tag;
        // }

        int decompressSize_dict_tot;
        iss >> decompressSize_dict_tot;
        for(int i = 0, lst = 0; i < decompressSize_dict_tot; i++) {
            int dict_id, offset, decompressSize;
            iss >> dict_id >> offset >> decompressSize;
            offset += lst; 
            lst = offset;
            this->offset_dict[dict_id] = std::make_pair(offset, decompressSize);
        }

        int deompressSize_index_Header_tot;
        iss >> deompressSize_index_Header_tot;
        for(int i = 0, lst = 0; i < deompressSize_index_Header_tot; i++) {
            int index_id, PosId, offset, decompressSize;
            iss >> index_id >> PosId >> offset >> decompressSize;
            offset += lst; 
            lst = offset;
            this->offset_index_Header[std::make_pair(index_id, PosId)] = std::make_pair(offset, decompressSize);
        }

        int deompressSize_index_PostingList_tot;
        iss >> deompressSize_index_PostingList_tot;
        for(int i = 0, lst = 0; i < deompressSize_index_PostingList_tot; i++) {
            int index_id, PosId, offset, decompressSize;
            iss >> index_id >> PosId >> offset >> decompressSize;
            offset += lst; 
            lst = offset;
            this->offset_index_PostingList[std::make_pair(index_id, PosId)] = std::make_pair(offset, decompressSize);
        }

        int decompressSize_table_tot;
        iss >> decompressSize_table_tot;
        for(int i = 0, lst = 0; i < decompressSize_table_tot; i++) {
            int table_id, BlockId, offset, decompressSize;
            iss >> table_id >> BlockId >> offset >> decompressSize;
            offset += lst; 
            lst = offset;
            this->offset_table[std::make_pair(table_id, BlockId)] = std::make_pair(offset, decompressSize);
        }

        int decompressSize_ab_tot;
        iss >> decompressSize_ab_tot;
        for(int i = 0, lst = 0; i < decompressSize_ab_tot; i++) {
            int Tid, PosId, offset, decompressSize;
            iss >> Tid >> PosId >> offset >> decompressSize;
            offset += lst; 
            lst = offset;
            this->offset_abstract[std::make_pair(Tid, PosId)] = std::make_pair(offset, decompressSize);
        }

        int decompressSize_unit;
        iss >> decompressSize_unit;
        for(int i = 0, lst = 0; i < decompressSize_unit; i++) {
            int Tid, PosId, k, offset, decompressSize;
            iss >> Tid >> PosId >> k >> offset >> decompressSize;
            offset += lst;
            lst = offset;
            this->offset_unit[std::make_pair(Tid, std::make_pair(PosId, k))] = std::make_pair(offset, decompressSize);
        }



        puts(".extra load succeed");
    }


    for(int i = 0; i < dtot; i++) this->if_deserialized_dict[i] = false;
    for(int i = 0; i < ttot; i++) {
        for(int j = 0; j < this->BlockCount[i]; j++) {
            this->if_deserialized_block[std::make_pair(i, j)] = false;
        }
    }
    for(int i = 0; i < ttot; i++) {
        for(int j = 0; j < T[i]->Vcnt; j++) {
            if(T[i]->if_constant[j] == false) {
                this->if_deserialized_index_Header[std::make_pair(i, j)] = false;
                this->if_deserialized_index_PostingList[std::make_pair(i, j)] = false;
                if(if_unit[i][j] == true) {
                    this->if_deserialized_abstract[std::make_pair(i, j)] = false;
                    for(int k = 0; k < this->ubtot[i]; k ++) {
                        this->if_deserialized_unit[std::make_pair(i, std::make_pair(j, k))] = false;
                    }
                }
            }
        }
    }
}

void Meta::decompress_Dict_byId(const int &decompress_Dict_Id) { 
    if(decompress_Dict_Id < 0 || decompress_Dict_Id >= dtot) { puts("decompress_Dict_Id out of range"); exit(1); }
    if(this->if_deserialized_dict[decompress_Dict_Id] == true) return;
    this->if_deserialized_dict[decompress_Dict_Id] = true;


    if(compress_level == -1) {
        if(empty_dict_rec[decompress_Dict_Id] == false) {
            std::string DictPath_i = this->UnitPath + std::to_string(decompress_Dict_Id) + ".dict";
            std::ifstream inFile(DictPath_i);
            if(!inFile) { printf("Error: can't open dict file on DictId %d\n", decompress_Dict_Id); exit(1); }
            std::stringstream ss; ss << inFile.rdbuf();
            inFile.close(); 

            dict[decompress_Dict_Id]->deserialize(ss.str());
        } else { dict[decompress_Dict_Id]->deserialize("0\n"); }
    } else {
        if(empty_dict_rec[decompress_Dict_Id] == false) {
            std::string DictPath = this->UnitPath + "dict";
            std::string data;
            ZSTD::decompressFromFileBlock(data, DictPath, offset_dict[decompress_Dict_Id]);

            dict[decompress_Dict_Id]->deserialize(data);
        } else { dict[decompress_Dict_Id]->deserialize("0\n"); }
    }
}

void Meta::decompress_Index_Header_byId(const int &decompress_Index_Id, const int &PosId) {
    if(this->if_deserialized_index_Header.find(std::make_pair(decompress_Index_Id, PosId)) == this->if_deserialized_index_Header.end()) 
        { puts("decompress index err"); exit(1); }
    if(this->if_deserialized_index_Header[std::make_pair(decompress_Index_Id, PosId)] == true) return;
    this->if_deserialized_index_Header[std::make_pair(decompress_Index_Id, PosId)] = true;

    int DictId = this->dict_map[decompress_Index_Id][PosId];
    if(DictId == -1) { puts("dict not exist"); exit(1); }
    if(this->if_deserialized_dict[DictId] == false) {
#if 0
        printf("deserializing dict %d   at Index %d Pos %d\n", DictId, decompress_Index_Id, PosId);
#endif
        this->decompress_Dict_byId(DictId);
    }

    // printf("deserializing index %d\n", decompress_Index_Id);

#ifndef DO_NOT_USE_INDEX_HEADER
    if(compress_level == -1) {
        std::string IndexPath_i = UnitPath + std::to_string(decompress_Index_Id) + "_" + int_to_string(PosId) + ".indexHeader";
        std::ifstream inFile(IndexPath_i);
        if(!inFile) { puts("Error: can't open index file."); exit(1); }
        std::stringstream ss; ss << inFile.rdbuf();
        inFile.close();

        index[decompress_Index_Id]->deserialize_Header(ss.str(), PosId);
    } else {
        /* decompress version
        */
       
        std::string IndexPath = this->UnitPath + "indexHeader";
        std::string data;
        ZSTD::decompressFromFileBlock(data, IndexPath, offset_index_Header[std::make_pair(decompress_Index_Id, PosId)]);

        index[decompress_Index_Id]->deserialize_Header(data, PosId);
    }
#endif
    // printf(" - finished\n");
}

void Meta::decompress_Index_PostingList_byId(const int &decompress_Index_Id, const int &PosId) {
    if(this->if_deserialized_index_PostingList.find(std::make_pair(decompress_Index_Id, PosId)) == this->if_deserialized_index_PostingList.end()) 
        { puts("decompress index err"); exit(1); }
    if(this->if_deserialized_index_PostingList[std::make_pair(decompress_Index_Id, PosId)] == true) return;
    this->if_deserialized_index_PostingList[std::make_pair(decompress_Index_Id, PosId)] = true;

    int DictId = this->dict_map[decompress_Index_Id][PosId];
    if(this->if_deserialized_dict[DictId] == false) {
#if 1
        printf("deserializing dict %d   at Index %d Pos %d\n", DictId, decompress_Index_Id, PosId);
#endif
        this->decompress_Dict_byId(DictId);
    }

    // printf("deserializing index %d\n", decompress_Index_Id);

    if(compress_level == -1) {
        std::string IndexPath_i = UnitPath + std::to_string(decompress_Index_Id) + "_" + int_to_string(PosId) + ".indexPostingList";
        std::ifstream inFile(IndexPath_i);
        if(!inFile) { puts("Error: can't open index file."); exit(1); }
        std::stringstream ss; ss << inFile.rdbuf();
        inFile.close();

        index[decompress_Index_Id]->deserialize_PostingList(ss.str(), PosId, this->BlockCount[decompress_Index_Id]);
    } else {
        /* decompress version
        */
    //    if(this->empty_index_PostingList_rec[std::make_pair(decompress_Index_Id, PosId)] == -1) {

        std::string IndexPath = this->UnitPath + "indexPostingList";
        std::string data;
        ZSTD::decompressFromFileBlock(data, IndexPath, offset_index_PostingList[std::make_pair(decompress_Index_Id, PosId)]);

        index[decompress_Index_Id]->deserialize_PostingList(data, PosId, this->BlockCount[decompress_Index_Id]);
    //    } else {
    //     std::string data = ""; int counter = this->empty_index_PostingList_rec[std::make_pair(decompress_Index_Id, PosId)];
    //     for(int i = 0; i < counter; i++) {
    //         data += "0\n";
    //     }
    //     index[decompress_Index_Id]->deserialize_PostingList(data, PosId, this->BlockCount[decompress_Index_Id]);
    //    }
    }

    // printf(" - finished\n");
}

void Meta::decompress_Block_byId(const int &decompress_Table_Id, const int &BlockId) {
    if(this->if_deserialized_block.find(std::make_pair(decompress_Table_Id, BlockId)) == this->if_deserialized_block.end())
        { puts("decompress block err"); exit(1); }
    if(this->if_deserialized_block[std::make_pair(decompress_Table_Id, BlockId)] == true) return ;
    this->if_deserialized_block[std::make_pair(decompress_Table_Id, BlockId)] = true;

    
    if(compress_level == -1) {
        // std::string TablePath_i = this->UnitPath + std::to_string(decompress_Table_Id) + "_" + int_to_string(BlockId) + ".table";
        // std::ifstream inFile(TablePath_i);
        // if(!inFile) { puts("Error: can't open table file."); exit(1); }
        // std::stringstream ss; ss << inFile.rdbuf();
        // inFile.close();

        // table[decompress_Table_Id]->deserialize(ss.str(), BlockId);
    } else {
        std::string TablePath = this->UnitPath + "table";
        std::vector<char> ByteStream;
        ZSTD::decompressFromFileBlock_ByteStream(ByteStream, TablePath, offset_table[std::make_pair(decompress_Table_Id, BlockId)]);

        table[decompress_Table_Id]->deserialize(ByteStream, BlockId);
    }
}

void Meta::decompress_Abstract_byId(const int &Tid, const int &PosId) { 
    if(Tid < 0 || Tid >= ttot) { puts("Tid out of range"); exit(1); }
    if(PosId < 0 || PosId >= this->T[Tid]->Vcnt) { puts("Tid out of range"); exit(1); }
    if(this->if_unit[Tid][PosId] == false) { puts("no unit here"); exit(1); }
    if(this->if_deserialized_abstract[std::make_pair(Tid, PosId)] == true) return;
    this->if_deserialized_abstract[std::make_pair(Tid, PosId)] = true;


    if(compress_level == -1) {
        std::string abPath_i = this->UnitPath + int_to_string(Tid) + "_" + int_to_string(PosId) + ".ab";
        std::ifstream inFile(abPath_i);
        if(!inFile) { puts("Error: can't open abstract file."); exit(1); }
        std::stringstream ss; ss << inFile.rdbuf();
        inFile.close(); 

        this->unit[Tid]->deserializeAb(PosId, ss.str());
    } else {
        std::string abPath = this->UnitPath + "ab";
        std::string data;
        ZSTD::decompressFromFileBlock(data, abPath, offset_abstract[std::make_pair(Tid, PosId)]);

        this->unit[Tid]->deserializeAb(PosId, data);
    }
}

void Meta::decompress_Unit_byId(const int &decompress_Unit_Id, const int &PosId, const int &uid) {
    if(this->if_deserialized_unit.find(std::make_pair(decompress_Unit_Id, std::make_pair(PosId, uid))) == this->if_deserialized_unit.end())
        { puts("decompress unit err"); exit(1); }
    if(this->if_deserialized_unit[std::make_pair(decompress_Unit_Id, std::make_pair(PosId, uid))] == true) return ;
    this->if_deserialized_unit[std::make_pair(decompress_Unit_Id, std::make_pair(PosId, uid))] = true;

    
    if(compress_level == -1) {
        std::string UnitPath_i = this->UnitPath + std::to_string(decompress_Unit_Id) + "_" + int_to_string(PosId) + "_" + int_to_string(uid) + ".unit";
        std::ifstream inFile(UnitPath_i);
        if(!inFile) { printf("Error: can't open unit file at T%d Pos%d uid%d.\n", decompress_Unit_Id, PosId, uid); exit(1); }
        std::stringstream ss; ss << inFile.rdbuf();
        inFile.close();

        unit[decompress_Unit_Id]->deserialize(PosId, uid, ss.str());
    } else {
        std::string UnitPath = this->UnitPath + "unit";
        std::string data;
        ZSTD::decompressFromFileBlock(data, UnitPath, offset_unit[std::make_pair(decompress_Unit_Id, std::make_pair(PosId, uid))]);

        // printf("T%d Pos%d uid%d   len %d\n%s\n", decompress_Unit_Id, PosId, uid,
        //     offset_unit[std::make_pair(decompress_Unit_Id, std::make_pair(PosId, uid))].second,
        //       data.c_str());

        unit[decompress_Unit_Id]->deserialize(PosId, uid, data);
    }
}

void Meta::decompress_all(const std::string Ipath, const std::string &Opath, std::pair<int, int> metaMeta) {
    this->UnitPath = Ipath;

    this->decompress_Init(Ipath, metaMeta);

    for(int i = 0; i < dtot; i++) this->decompress_Dict_byId(i);
    puts(".dict deserialize succeed");
    for(int i = 0; i < ttot; i++) for(int j = 0; j < this->BlockCount[i]; j++) this->decompress_Block_byId(i, j);
    puts(".table deserialize succeed");
    for(int i = 0; i < ttot; i++) {
        for(int j = 0; j < T[i]->Vcnt; j++) {
            if(T[i]->if_constant[j] == false) {
                this->decompress_Index_Header_byId(i, j);
                this->decompress_Index_PostingList_byId(i, j);
            }
        }
    }
    puts(".index deserialize succeed");
    for(int i = 0; i < ttot; i++) {
        for(int j = 0; j < T[i]->Vcnt; j++) {
            if(if_unit[i][j] == true) {
                this->decompress_Abstract_byId(i, j);
            }
        }
    }
    puts(".abstract deserialize succeed");
    for(int i = 0; i < ttot; i++) {
        // printf("%d :  %d\n", i, this->ubtot[i]);
        for(int j = 0; j < T[i]->Vcnt; j++) {
            if(if_unit[i][j] == true) {
                for(int k = 0; k < this->ubtot[i]; k++) {
                    this->decompress_Unit_byId(i, j, k);
                }
            }
        }
    }
    puts(".unit deserialize succeed");

    FILE *fp = fopen(Opath.c_str(), "w");
    if(fp == NULL) { puts("Error: cannot open output file."); exit(1);  }
    // std::priority_queue<std::pair<int, int> > q;
    // for(int i = 0; i < ttot; i++) if(this->table[i]->LineId.size() > 0) {
    //     q.push(std::make_pair(-this->table[i]->LineId[0], i));
    // }
    // while(!q.empty()) {
    //     int LineId = -q.top().first;
    //     int Id = q.top().second;
    //     q.pop();
    //     printf("%d: T%d\n", LineId, Id);
    //     fprintf(fp, "%s", this->index[Id]->getLine(LineId).c_str());
    //     if(LineId + 1 < this->table[Id]->Line.size()) {
    //         q.push(std::make_pair(-this->table[Id]->LineId[lid + 1], Id));
    //     }
    // }
    for(int i = 0; i < this->linetot; i++) {
        int fa = -1;
        for(int j = 0; j < T.size(); j++) {
            std::pair<int, int> pos = index[j]->getBid_lid_in_block(i);
            int BlockId = pos.first;
            int lid_in_block = pos.second;
            if(BlockId != -1 && lid_in_block != -1) {
                fa = j; break;
            }
        }
        if(fa == -1) { puts("error: line no template"); exit(1); }
        std::ostringstream oss;
        auto p = this->index[fa]->getBid_lid_in_block(i);
        int BlockId = p.first, lid_in_block = p.second;
        this->getline(fa, BlockId, lid_in_block, oss);
        fprintf(fp, "%s\n", oss.str().c_str());
        // printf("%d/%d    T%d\n", i, Linetot, fa);
    }
    fclose(fp);
    return;
}


// bool Meta::check_if_decompress_complete(int Tid) const {
//     for(int i = 0; i < this->T[Tid]->Vcnt; i++) if(this->T[Tid]->if_constant[i] == false) {
//         int DictId = this->dict_map.at(Tid).at(i);
//         if(this->if_deserialized_dict.at(DictId) == false) return false;
//     }
//     if(this->if_deserialized_index.at(Tid) == false) return false;
//     if(this->if_deserialized_table.at(Tid) == false) return false;
//     return true;
// }

// bool Meta::check_if_decompress_complete() const {
//     for(int i = 0; i < dtot; i++) if(this->if_deserialized_dict.at(i) == false) return false;
//     for(int i = 0; i < ttot; i++) if(this->check_if_decompress_complete(i) == false) return false;
//     return true;
// }



// demo and debug

void Meta::demo() const { 
    printf("meta:\nTemplate count: %d\nLine total: %d\ndict count: %d\n", this->ttot, this->linetot, this->dtot);
    for(int i = 0 ; i < this->ttot; i++) {
        printf("T %d: ", i);
        tPP::print(this->T[i]);
    }
    puts("\nwith Abstract:");
    for(int i = 0 ; i < this->ttot; i++) {
        printf("T %d: ", i);
        for(int j = 0; j < this->T[i]->Vcnt; j++) {
            std::ostringstream oss;
            std::string nwTerm = "";
            if(this->T[i]->if_constant[j] == true) {
                nwTerm = this->T[i]->T[j].getString();
            } else {
                this->ab[this->dict_map.at(i).at(j)]->serialize(oss);
                nwTerm = oss.str();
            }
            printf("<%d:%s>%c", j, nwTerm.c_str(), this->T[i]->D[j]);
        }
        printf("\n");
    }
}

void Meta::getline(int Tid, int BlockId, int lid_in_block, std::ostringstream &oss) const {
    // if(lid < 0 || lid >= this->table->LineId.size()) { puts("error: lid out of range"); exit(1); }

    // printf("%d %d:  ", BlockId, lid_in_block);
    for(int i = 0, j=0; i < this->T[Tid]->Vcnt; i++) {

        std::string nw_token;
        if(this->T[Tid]->if_constant[i] == true) {
            nw_token = this->T[Tid]->T[i].getString();
        } else {
            int TermId = this->table[Tid]->getTermId(BlockId, lid_in_block, j);
            if(TermId != -1) {
                nw_token = this->dict[this->dict_map.at(Tid).at(i)]->getTerm_de(TermId);
            } else {
                // printf("T%d Block %d lid_in_blk %d\n", Tid, BlockId, lid_in_block);
                if(this->if_unit.at(Tid).at(i) == false) { puts("Error: unit not found"); exit(1); }
                int lid_in_ub = 0;
                for(int k = 0; k < lid_in_block; k++) {
                    if(this->table[Tid]->getTermId(BlockId, k, j) == -1) lid_in_ub++;
                }
                // printf("%d  with   %d\n", lid_in_block, lid_in_ub);
                nw_token = this->unit[Tid]->get(i, BlockId, lid_in_ub);
            }
            
            if(nw_token == null_string) nw_token = "";
            j++;
        }
        

        // printf("<%s>%c",nw_token.c_str(), this->t->D[i]);
        oss << nw_token;
        oss << this->T[Tid]->D[i];
    }
}

std::string Meta::getline(int Tid, int BlockId, int lid_in_block) const {
    std::ostringstream oss;
    this->getline(Tid, BlockId, lid_in_block, oss);
    return oss.str();
}