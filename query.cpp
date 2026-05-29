#include "query.h"

// namespace QUERY::QueryPlan



// namespace QUERY::QueryResult



// namespace QUERY::Query

// bool QUERY::Query::if_deserialized() const {
//     for(int i = 0; i < meta->T[Tid]->Vcnt; i++) if(meta->T[Tid]->if_constant[i] == false) {
//         int DictId = meta->dict_map[Tid][i];
//         if(meta->if_deserialized_dict[DictId] == false) return false;
//     }
//     // if(meta->if_deserialized_table[Tid] == false) return false;
//     if(meta->if_deserialized_index[Tid] == false) return false;
//     return true;
// }

// void QUERY::Query::deserialize() {
//     for(int i = 0; i < meta->T[Tid]->Vcnt; i++) if(meta->T[Tid]->if_constant[i] == false) {
//         int DictId = meta->dict_map[Tid][i];
//         if(meta->if_deserialized_dict[DictId] == false) {
//             meta->decompress_Dict_byId(DictId);
//         }
//     }
//     // if(meta->if_deserialized_table[Tid] == false) meta->decompress_Table_byId(Tid);
//     if(meta->if_deserialized_index[Tid] == false) meta->decompress_Index_byId(Tid);
// }

void QUERY::Query::getResult(const QueryPlan &query_plan, QueryResult *query_result) {
    // if(meta->check_if_decompress_complete(Tid) == false ) { puts("error : Query not deserialized"); exit(1); }
    // if(meta->if_deserialized_index[Tid] == false ) { puts("error : Query Index not deserialized"); exit(1); }
    // if(query_plan.TemplateId != this->Tid) { puts("error : QueryPlan TemplateId != Query Id"); exit(1); }
    if(query_result->restot > DEFAULT_QUERY_OUTPUT_LIMIT && DEFAULT_QUERY_OUTPUT_LIMIT != -1) {
        return;
    }

    // check dict
    // for(int i = 0; i < meta->dict_map[Tid].size(); i++) {
    //     if(meta->dict_map[Tid][i] != -1) {
    //         int dict_id = meta->dict_map[Tid][i];
    //         if(meta->if_deserialized_dict[dict_id] == false) {
    //             meta->decompress_Dict_byId(dict_id);
    //         }
    //     }
    // }

    if(query_plan.to_query_list.size() == 0) {
        // nothing to check, return all

        // step 1 deserialize all the dict
        for(int i = 0; i < meta->dict_map[Tid].size(); i++) {
            if(meta->dict_map[Tid][i] != -1) {
                int dict_id = meta->dict_map[Tid][i];
                if(meta->if_deserialized_dict[dict_id] == false) {
                    meta->decompress_Dict_byId(dict_id);
                }
            }
        }
        // step 2 deserialize all the block
            // for(int BlockId = 0; BlockId < meta->BlockCount[Tid]; BlockId++) {
            // }
            // no need to decompress it because it may reach the DEFAULT_QUERY_OUTPUT_LIMIT
        // step 3 再现所有的行
        for(int lid = 0; lid < meta->index[Tid]->linetot; lid++) {
            int BlockId = meta->index[Tid]->getBlockId(lid);
            if(meta->if_deserialized_block[std::make_pair(Tid, BlockId)] == false) {
                meta->decompress_Block_byId(Tid, BlockId);
            }
            for(int j = 0; j < meta->T[Tid]->Vcnt; j++) {
                if(meta->T[Tid]->if_constant[j] == false) {
                    if(meta->if_unit[Tid][j] ==true) {
                        if(meta->if_deserialized_unit[std::make_pair(Tid, std::make_pair(j, BlockId / DEFAULT_UNIT_BLOCK_RATIO))] == false) {
                            meta->decompress_Unit_byId(Tid, j, BlockId / DEFAULT_UNIT_BLOCK_RATIO);
                        }
                    }
                }
            }
            int lid_in_block = meta->index[Tid]->getlid_in_block(lid);
            int LineId = meta->index[Tid]->getLid(lid_in_block, BlockId);
            if(query_result->ifExist(LineId)) continue;
            query_result->addResult(LineId, meta->getline(Tid, BlockId, lid_in_block));
            if(query_result->restot > DEFAULT_QUERY_OUTPUT_LIMIT && DEFAULT_QUERY_OUTPUT_LIMIT != -1) return;
        }
        // Note : no need to deseialize the index: index is for query only, we do not need to query here
        return ;
    }

    std::vector<std::pair<int, int>> to_query_block_tot;
    std::map<int, int> to_query_list;

    // get termId
    // 解压Index头
    // 同时也意味着解压每一个位置对应的字典


    // 检查是否有不满足摘要的，有的话直接pass
    for(const auto &it : query_plan.to_query_list) {
        int PosId = it.first;
        const std::string &term = it.second;

        // std::ostringstream oss; meta->ab[meta->dict_map[Tid][PosId]]->serialize(oss);
        // printf("%d  %d  <%s>\n", Tid, PosId, oss.str().c_str());
        if(meta->ab[meta->dict_map[Tid][PosId]]->if_belong(Abstract(term)) == false) {
            // printf("        T%d Pos %d:   Abs <%s>  but  <%s>\n", Tid, PosId, meta->ab[meta->dict_map[Tid][PosId]]->getStr().c_str(), term.c_str());
            return ;
        }
    }

    for(const auto &it : query_plan.to_query_list) {
        int PosId = it.first;
        if(meta->if_deserialized_index_Header[std::make_pair(Tid, PosId)] == false) {
            meta->decompress_Index_Header_byId(Tid, PosId);
        }
    } // 这个地方事实上只需要解压index头，因为还根本不知道有没有，<del> 所以说这个版本写完之后也仍然是低效的（在单独一个Term的查询上非常低效）</del>

    std::vector<int> check_unit_list; // 需要检查unit的位置合集

    for(const auto &it : query_plan.to_query_list) {
        int PosId = it.first;
        std::string Term = it.second;
        
        if(PosId < 0 || PosId >= meta->T[Tid]->Vcnt) { puts("error : PosId out of range"); exit(1); }
        if(to_query_list.find(PosId) != to_query_list.end()) { puts("error : repeated PosId"); exit(1);  }
        
        // int TermId = meta->index[Tid]->getTermId(Term, PosId);
        int TermId = meta->dict[meta->dict_map[Tid][PosId]]->getId_de(Term);
        // printf("  -  Term <%s> :    TermId %d,   Tid %d PosId %d\n", Term.c_str(), TermId, Tid, PosId);
        // if(TermId == -1) return;
        if(TermId == -1) {
            if(meta->if_unit[this->Tid][PosId] == false) return ; // 没有unit 直接return
            check_unit_list.push_back(PosId);
        }
        else {
            to_query_block_tot.push_back(std::make_pair(PosId, 0));
            to_query_list[PosId] = TermId;
        }

    }
    

    // printf("T%d Pos%d:  <%s>\n", Tid, query_plan.to_query_list.begin()->first, tPP::generate_demo(meta->T[Tid]).c_str());

    // 解压 indexPostingList, 获得 termCount
    for(int i = 0; i < to_query_block_tot.size(); i++) {
        int PosId = to_query_block_tot[i].first;
        if(meta->if_deserialized_index_PostingList[std::make_pair(Tid, PosId)] == false) {
            meta->decompress_Index_PostingList_byId(Tid, PosId);
        }
        to_query_block_tot[i].second = meta->index[Tid]->getTermCount(PosId, to_query_list[PosId]);
    }

    // sort to start query from the term appeared least
    std::sort(to_query_block_tot.begin(), to_query_block_tot.end(),
        [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            return a.second < b.second;
        });


    // find all the block
    std::map<int, bool> to_query_Block;

    // init
    // int start_PosId = to_query_block_tot[0].first;
    // int start_TermId = to_query_list[start_PosId];
    // for(int i = meta->index[Tid]->getHead(start_PosId, start_TermId); i != -1; i = meta->index[Tid]->getNext_b(start_PosId, i)) {
    //     int BlockId = meta->index[Tid]->getBlockId_b(start_PosId, i);
    //     to_query_Block[BlockId] = true;
    // }
    // 块的总数是少的，直接标记为全部需要检查
    for(int i = 0; i < meta->BlockCount[this->Tid]; i++) {
        to_query_Block[i] = true;
    }

    for(int i = 0; i < to_query_block_tot.size(); i++) {
        int PosId = to_query_block_tot[i].first;
        int TermId = to_query_list[PosId];

        // reset flag
        for(auto it = to_query_Block.begin(); it != to_query_Block.end(); it++) it->second = false;

        // query on PosId
        for(int i = meta->index[Tid]->getHead(PosId, TermId); i != -1; i = meta->index[Tid]->getNext_b(PosId, i)) {
            int BlockId = meta->index[Tid]->getBlockId_b(PosId, i);
            if(to_query_Block.find(BlockId) != to_query_Block.end()) {
                to_query_Block[BlockId] = true;
            }
        }

        // update to_query_line
        for(auto it = to_query_Block.begin(); it != to_query_Block.end(); ) {
            if(it->second == false) it = to_query_Block.erase(it);
            else it++;
        } 

        if(to_query_Block.size() == 0) { return; }
    }
    // for(const auto &it : to_query_Block) {
    //     int BlockId = it.first;
    //     printf("  -  %d\n", BlockId);
    // }
    // decompress related blocks
    // check the dict before




    // 解压并检查对应的unit
    
    if(to_query_Block.size() == 0) return;
    
    for(int i = 0; i < check_unit_list.size(); i++) {
        int PosId = check_unit_list[i];
        const std::string &Term = query_plan.to_query_list.at(PosId);

        // reset flag
        for(auto it = to_query_Block.begin(); it != to_query_Block.end(); it++) it->second = false;

        // query on PosId
        // 先解压摘要
        meta->decompress_Abstract_byId(this->Tid, PosId);

    
        std::map<int, bool> unit_if_checked;
        for(auto it = to_query_Block.begin(); it != to_query_Block.end(); it++) {
            int BlockId = it->first;
            int uid = BlockId / DEFAULT_UNIT_BLOCK_RATIO;
            unit_if_checked[uid] = false;
        }
        for(auto it = to_query_Block.begin(); it != to_query_Block.end(); it++) {
            if(it->second == true) continue; // 已经被确认存在了，直接jump 

            int BlockId = it->first;
            int uid = BlockId / DEFAULT_UNIT_BLOCK_RATIO;
            if(unit_if_checked[uid] == true) continue;
            unit_if_checked[uid] = true;

            if(meta->unit[this->Tid]->findbAb(PosId, uid, Term) == false) {
                to_query_Block[BlockId] = false;
            } else {
                if(meta->if_deserialized_unit[std::make_pair(this->Tid, std::make_pair(PosId, uid))] == false) {
                    meta->decompress_Unit_byId(this->Tid, PosId, uid);
                }
                std::vector<int> BlockId_list = meta->unit[this->Tid]->find(PosId, uid, Term);
                if(BlockId_list.size() != 0) {
                    for(int k = 0; k < BlockId_list.size(); k++) {
                        to_query_Block[BlockId_list[k]] = true;
                    }
                    // 特殊的优化：目前的策略下进unit必定只出现一次
                    break;
                }
            }
        }


        // update to_query_line
        for(auto it = to_query_Block.begin(); it != to_query_Block.end(); ) {
            if(it->second == false) it = to_query_Block.erase(it);
            else it++;
        } 

        if(to_query_Block.size() == 0) { return; }
    }


    if(to_query_Block.size() == 0) return ;

    // 进 table 检查
    for(int PosId = 0; PosId < meta->T[Tid]->Vcnt; PosId++) {
        if(meta->T[Tid]->if_constant[PosId] == false) {
            if(meta->if_deserialized_index_Header[std::make_pair(Tid, PosId)] == false) {
                meta->decompress_Index_Header_byId(Tid, PosId);
            }
        }
    } 
    // 解压所有对应的 unit 和block
    for(const auto &it : to_query_Block) {
        int BlockId = it.first;
        int uid = BlockId / DEFAULT_UNIT_BLOCK_RATIO;
        if(meta->if_deserialized_block[std::make_pair(Tid, BlockId)] == false) {
            meta->decompress_Block_byId(Tid, BlockId);
        }
        for(int j = 0; j < meta->T[Tid]->Vcnt; j++) {
            if(meta->T[Tid]->if_constant[j] == false) {
                if(meta->if_unit[Tid][j] == true) {
                    if(meta->if_deserialized_unit[std::make_pair(Tid, std::make_pair(j, uid))] == false) {
                        meta->decompress_Unit_byId(Tid, j, uid);
                    }
                }
            }
        }
    }


    // find all the line
    std::vector<int> VID;
    std::vector<int> PLTermPos;
    std::vector<int> VariableTermId;
    for(auto it = to_query_list.begin(); it != to_query_list.end(); it++) {
        int PosId = it->first;
        int TermId = it->second;
        PLTermPos.push_back(PosId);
        VariableTermId.push_back(TermId);
    }
    for(int i = 0, j = 0; i < meta->T[Tid]->Vcnt; i++) {
        if(meta->T[Tid]->if_constant[i] == false ) {
            VID.push_back(j++);
        } else {
            VID.push_back(-1);
        }
    }
    // for(int i = 0; i < VariableId.size(); i++) {
    //     printf("check  Vpos %d for TermId %d\n", VariableId[i], VariableTermId[i]);
    // }
    
    for(auto it = to_query_Block.begin(); it != to_query_Block.end(); it++) {
        int BlockId = it->first;
        // printf("Tid %d BlockId %d: [%d, %d]\n", Tid, BlockId, Lowlid, Uplid);
        for(int lid_in_block = 0; lid_in_block < DEFAULT_INDEX_BLOCK_SIZE; lid_in_block++) {
            int lid = meta->index[Tid]->getlid(lid_in_block, BlockId);
            if(lid >= meta->index[Tid]->linetot) break;

            int Lid = meta->index[Tid]->getLid(lid_in_block, BlockId);
            if(query_result->ifExist(Lid) == true) continue;

            // printf("T %d  Block %d    lid_in_block %d      lid %d\n", Tid, BlockId, lid_in_block, lid);
            // printf("  -  <%s> \n", meta->index[Tid]->getline(lid_in_block, BlockId).c_str());
            bool flag = true;
            if(flag) {
                for(int j = 0; j < VariableTermId.size(); j++) {
                    int VId = VID[PLTermPos[j]];
                    int TermId = VariableTermId[j];
                    // printf(" - PosId %d TermId %d\n", VId, TermId);
                    int actualTermId = meta->table[Tid]->getTermId(BlockId, lid_in_block, VId);
                    if(actualTermId != TermId) { flag = false; break; }
                }
            }
            // puts("111");
            if(flag) {
                for(int j = 0; j < check_unit_list.size(); j++) {
                    int VId = VID[check_unit_list[j]];
                    // tPP::print(meta->T[Tid]);
                    // printf("%d     %d   %d   %lu\n", VId, check_unit_list[j], meta->T[Tid]->Vcnt, VID.size());

                    // 此处是非unit单位，直接pass
                    if(meta->table[Tid]->getTermId(BlockId, lid_in_block, VId) != -1) { flag = false; break; }
                    int PosId = check_unit_list[j];
                    const std::string &Term = query_plan.to_query_list.at(PosId);
                    
                    int lid_in_ub = 0;
                    for(int k = 0; k < lid_in_block; k++) {
                        if(meta->table[Tid]->getTermId(BlockId, k, VId) == -1) lid_in_ub++;
                    }

                    if(Term != meta->unit[this->Tid]->get(PosId, BlockId, lid_in_ub)) { flag = false; break; }
                }
            }
            // puts("222");
            if(flag) {
                std::ostringstream oss;
                meta->getline(this->Tid, BlockId, lid_in_block, oss);
                query_result->addResult(Lid, oss.str());
                if(query_result->restot > DEFAULT_QUERY_OUTPUT_LIMIT  && DEFAULT_QUERY_OUTPUT_LIMIT != -1) return;
            }
            // printf("  -      %s \n", flag ? "accepted!" : "denied");
        }
    }
    // puts("end");
}



// QueryEngine

QueryEngine::QueryEngine(Meta *meta, std::string I, std::pair<int, int> metaMeta) { 
    this->meta = meta;

    this->meta->decompress_Init(I, metaMeta);

    for(int i = 0; i < this->meta->ttot; i++ ) {
        this->Q.push_back(new QUERY::Query(i, this->meta));
    }

    this->Res = new QUERY::QueryResult();
    this->if_output_log = true;
}

QueryEngine::~QueryEngine() {
    for(int i = 0; i < this->meta->ttot; i++ ) {
        delete this->Q[i];
    }

    delete this->Res;
}

void QueryEngine::clean_QueryResult() {
    this->Res->clear();
}

void QueryEngine::query(const std::string &query) {
    
    this->clean_QueryResult();

    // generate queryplan
    std::vector<QUERY::QueryPlan> query_plan;

    // generate normalized query string set
    Template q(query.c_str(), meta->delim);

    bool if_end_with_delim = false;
    bool if_check_uncomplete_start_term = false;
    bool if_check_uncomplete_end_term = false;

    if(q.T[q.Vcnt - 1] == Str("")) {
        if_end_with_delim = true;
        if_check_uncomplete_end_term = false;

        q.T.pop_back();
        q.D.pop_back();
        q.if_constant.pop_back();
        q.Vcnt--;
    }
    
    for(int i = 0; i < meta->T.size(); i++) {
        for(int st = 0; st + q.Vcnt <= meta->T[i]->Vcnt; st++) {
            bool flag = true;
            for(int j = 0; j < q.Vcnt && flag; j++) if(q.D[j] != meta->T[i]->D[st + j])
                if(!(if_end_with_delim == false && j == q.Vcnt -1)) { flag = false; break; }
            for(int j = 0; j < q.Vcnt && flag; j++) if(meta->T[i]->if_constant[st + j] == true) {
                if(q.T[j] == meta->T[i]->T[st + j]) continue;
                else { flag = false; break; }
            }
            if(flag == true) {
                QUERY::QueryPlan nw_plan;
                nw_plan.TemplateId = i;
                for(int j = 0; j < q.Vcnt; j++) if(meta->T[i]->if_constant[st + j] == false)
                    { nw_plan.add(st + j, std::string(q.T[j].getStr())); }
                query_plan.push_back(nw_plan);
            }
        }
    }

    // for(int i = 0; i < query_plan.size(); i++) {
    //     for(auto it: query_plan[i].to_query_list) {
    //         printf(" <%d:  %s>  ", it.first, it.second.c_str());
    //     }
    //     printf("\n");
    // }

    // query on queryplan
    for(int i = 0; i < query_plan.size(); i++) {
        int Id = query_plan[i].TemplateId;

        // if(this->Q[Id]->if_deserialized() == false) {
        //     this->Q[Id]->deserialize();
        // }

        this->Q[Id]->getResult(query_plan[i], this->Res);
    }

    if(if_output_log) printf("query on <%s> succeed, result tot: %lu\n", query.c_str(), this->Res->result.size());
}

int QueryEngine::decompressedCount_Dict() {
    int res = 0;
    for(int i = 0; i < this->meta->dtot; i++) {
        if(this->meta->if_deserialized_dict[i] == true) {
            res++;
        }
    }
    return res;
}

int QueryEngine::decompressedCount_Index_Header() {
    int res = 0;
    for(int i = 0; i < meta->ttot; i++) {
        for(int Pos = 0; Pos < meta->T[i]->Vcnt; Pos ++) {
            if(meta->T[i]->if_constant[Pos] == false) {
                if(meta->if_deserialized_index_Header[std::make_pair(i, Pos)] == true) res ++;
            }
        }
    }
    return res;
}

int QueryEngine::decompressedCount_Index_PostingList() {
    int res = 0;
    for(int i = 0; i < meta->ttot; i++) {
        for(int Pos = 0; Pos < meta->T[i]->Vcnt; Pos ++) {
            if(meta->T[i]->if_constant[Pos] == false) {
                if(meta->if_deserialized_index_PostingList[std::make_pair(i, Pos)] == true) res ++;
            }
        }
    }
    return res;
}

int QueryEngine::decompressedCount_Table() {
    int res = 0;
    for(int i = 0; i < meta->ttot; i++) {
        for(int Block = 0; Block < meta->BlockCount[i]; Block ++)
            if(meta->if_deserialized_block[std::make_pair(i, Block)] == true) res ++;
    }
    return res;
}

int QueryEngine::decompressedCount_ab() {
    int res = 0;
    for(int i = 0; i < meta->ttot; i++) {
        for(int j = 0; j < meta->T[i]->Vcnt; j++) {
            if(meta->T[i]->if_constant[j] == false) {
                if(meta->if_unit[i][j] == true) {
                    if(meta->if_deserialized_abstract[std::make_pair(i, j)] == true) {
                        res ++;
                    }
                }
            }
        }
    }
    return res;
}

int QueryEngine::decompressedCount_Pos_unit() {
    int res = 0;
    for(int i = 0; i < meta->ttot; i++) {
        for(int j = 0; j < meta->T[i]->Vcnt; j++) {
            if(meta->T[i]->if_constant[j] == false) {
                if(meta->if_unit[i][j] == true) {
                    bool tag = false;
                    for(int k = 0; k < meta->ubtot[i]; k++) {
                        if(meta->if_deserialized_unit[std::make_pair(i, std::make_pair(j, k))] == true) {
                            tag = true; break;
                        }
                    }
                    if(tag == true) res++;
                }
            }
        }
    }
    return res;
}

int QueryEngine::decompressedCount_unit() {
    int res = 0;
    for(int i = 0; i < meta->ttot; i++) {
        for(int j = 0; j < meta->T[i]->Vcnt; j++) {
            if(meta->T[i]->if_constant[j] == false) {
                if(meta->if_unit[i][j] == true) {
                    for(int k = 0; k < meta->ubtot[i]; k++) {
                        if(meta->if_deserialized_unit[std::make_pair(i, std::make_pair(j, k))] == true) {
                            res ++;
                        }
                    }
                }
            }
        }
    }
    return res;
}