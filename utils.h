#pragma once

#include <zstd.h>
#include <iostream>
#include <cstring>
#include <vector>
#include <string>
#include <sstream>
#include <map>
#include <fstream>

#include "str.h"
#include "template.h"
#include "constant.h"

/**
 * @brief compress and decompress related functions
 */
namespace ZSTD {

    /**
     * @brief compress data into *fp, *fp and compress_level must be checked before,
     *  return the size of data, aka decompressedSize
     */
    int compressToFile(const std::string &data, FILE* fp, int compress_level);

    /**
     * @brief decompress data from *fp
     */
    void decompressFromFile(FILE* fp, std::string &data, size_t decompressedSize);


    /**
     * @brief compress ss and append the result into Opath
     */
    std::pair<int, int> compressToFileBlock(const std::ostringstream &ss, const std::string &Opath, int compress_level);
    void decompressFromFileBlock(std::string &data, const std::string &Ipath, const std::pair<int, int> &offset);
    
    std::pair<int, int> compressToFileBlock_ByteStream(const std::vector<char> &byteStream, const std::string &Opath, int compress_level);
    void decompressFromFileBlock_ByteStream(std::vector<char> &byteStream, const std::string &Ipath, const std::pair<int, int> &offset);
};

/**
 * @brief IO related functions
 */
namespace IO {
    inline int read(const char *src) {
        int num = 0, f = 1, sl = strlen(src), curr = 0; char ch = src[curr++];
        while(!isdigit(ch) && curr <= sl) f = (ch=='-'?-1:1), ch = src[curr++];
        while(isdigit(ch) && curr <= sl) num = num*10 + (ch^48), ch = src[curr++];
        return num * f; 
    };
    inline int readF(FILE *fp, char * buf, int LINE_MAX_SIZE) {
        fgets(buf, LINE_MAX_SIZE, fp);
        return IO::read(buf);
    }
};

/**
 * @brief utils::string_to_int
 */
inline int string_to_int(const std::string &s) { return IO::read(s.c_str()); }
/**
 * @brief utils::int_to_string
 */
inline std::string int_to_string(int x) { return std::to_string(x); }

namespace TERMTAG {

    inline bool isPureNumber(const std::string& str) {
        for (char c : str) {
            if (!std::isdigit(c)) {
                return false;
            }
        }
        return true;
    }

    inline bool isYYYYMMDD(const std::string& date) {
        int year, month, day;
        char dash1, dash2;

        std::istringstream ss(date);
        ss >> year >> dash1 >> month >> dash2 >> day;

        if (ss.fail() || dash1 != '-' || dash2 != '-' || !ss.eof()) {
            return false;
        }

        if (month < 1 || month > 12) {
            return false;
        }

        int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        
        if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
            daysInMonth[1] = 29;
        }

        if (day < 1 || day > daysInMonth[month - 1]) {
            return false;
        }

        return true;
    }
}



namespace FILE_UTILS { 
    // AI generated code
    inline int getFileSize(const std::string& filePath) {
        std::ifstream file(filePath, std::ios::binary | std::ios::ate); // 以二进制模式打开文件，并将文件指针移到文件末尾
        if (!file.is_open()) return -1;

        // 获取文件的大小，tellg返回当前文件指针的位置，这里即为文件的大小
        int fileSize = static_cast<int>(file.tellg());

        file.close(); // 关闭文件
        return fileSize;
    }
}