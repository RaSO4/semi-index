#include "utils.h"

// namespace ZSTD
int ZSTD::compressToFile(const std::string &data, FILE* fp, int compress_level) {
    size_t inputSize = data.size();
    size_t maxCompressedSize = ZSTD_compressBound(inputSize);
    std::vector<char> compressedData(maxCompressedSize);

    size_t compressedSize = \
        ZSTD_compress(compressedData.data(), maxCompressedSize, data.data(), inputSize, compress_level);

    if (ZSTD_isError(compressedSize)) {
        std::cerr << "Compression failed: " << ZSTD_getErrorName(compressedSize) << std::endl;
        exit(1);
    }

    compressedData.resize(compressedSize);
    fwrite(compressedData.data(), 1, compressedData.size(), fp);

    return inputSize;
}

void ZSTD::decompressFromFile(FILE* fp, std::string &data, size_t decompressedSize) {
    fseek(fp, 0, SEEK_END);
    size_t compressedSize = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    std::vector<char> compressedData(compressedSize);
    fread(compressedData.data(), 1, compressedSize, fp);

    std::vector<char> decompressedData(decompressedSize);

    size_t decompressedBytes = \
        ZSTD_decompress(decompressedData.data(), decompressedSize, compressedData.data(), compressedSize);
    if (ZSTD_isError(decompressedBytes)) {
        std::cerr << "Decompression failed: " << ZSTD_getErrorName(decompressedBytes) << std::endl;
        data = "";
        return;
    }

    data = std::string(decompressedData.data(), decompressedBytes);
}


std::pair<int, int> ZSTD::compressToFileBlock(const std::ostringstream &ss, const std::string &Opath, int compress_level) {
    std::ofstream outFile(Opath, std::ios::binary | std::ios::app);
    if (!outFile.is_open()) {
        puts( "ZSTD: open output file error");
        exit(1);
    }

    
    std::string data = ss.str();
    size_t maxCompressedSize = ZSTD_compressBound(data.size());
    std::vector<char> compressedData(maxCompressedSize);
    size_t compressedSize = ZSTD_compress(compressedData.data(), maxCompressedSize, data.data(), data.size(), compress_level);

    if (ZSTD_isError(compressedSize)) {
        std::cerr << "Compression failed: " << ZSTD_getErrorName(compressedSize) << std::endl;
        exit(1);
    }
    compressedData.resize(compressedSize);


    size_t fileStartPos = outFile.tellp();
    outFile.write(compressedData.data(), compressedSize);
    outFile.close();
    return std::make_pair(fileStartPos, compressedSize);
}

void ZSTD::decompressFromFileBlock(std::string &data, const std::string &Ipath, const std::pair<int, int> &offset) { 
    std::ifstream inFile(Ipath, std::ios::binary);
    if (!inFile.is_open()) {
        puts("ZSTD decompress err");
        exit(1);
    }

    size_t compressedSize = offset.second;
    size_t startPos = offset.first;

    inFile.seekg(startPos, std::ios::beg);

    std::vector<char> compressedData(compressedSize);
    inFile.read(compressedData.data(), compressedSize);
    if (inFile.eof()) {
        puts("ZSTD decompress err");
        exit(1);
    }

    size_t decompressedSize = ZSTD_getDecompressedSize(compressedData.data(), compressedSize);
    std::vector<char> decompressedData(decompressedSize);

    size_t actualDecompressedSize = ZSTD_decompress(decompressedData.data(), decompressedSize, compressedData.data(), compressedSize);
    if (ZSTD_isError(actualDecompressedSize)) {
        puts("ZSTD decompress err");
        exit(1);
    }

    // 转换解压后的数据为字符串
    decompressedData.resize(actualDecompressedSize);
    data = std::string(decompressedData.data(), actualDecompressedSize);
}


std::pair<int, int> ZSTD::compressToFileBlock_ByteStream(const std::vector<char> &byteStream, const std::string &Opath, int compress_level) {
    std::ofstream outFile(Opath, std::ios::binary | std::ios::app);
    if (!outFile.is_open()) {
        puts("ZSTD: open output file error");
        exit(1);
    }

    // 直接使用字节流数据，无需从ostringstream转换
    size_t maxCompressedSize = ZSTD_compressBound(byteStream.size());
    std::vector<char> compressedData(maxCompressedSize);
    size_t compressedSize = ZSTD_compress(compressedData.data(), maxCompressedSize, 
                                         byteStream.data(), byteStream.size(), compress_level);

    if (ZSTD_isError(compressedSize)) {
        std::cerr << "Compression failed: " << ZSTD_getErrorName(compressedSize) << std::endl;
        exit(1);
    }
    compressedData.resize(compressedSize);

    size_t fileStartPos = outFile.tellp();
    outFile.write(compressedData.data(), compressedSize);
    outFile.close();
    return std::make_pair(fileStartPos, compressedSize);
}

void ZSTD::decompressFromFileBlock_ByteStream(std::vector<char> &byteStream, const std::string &Ipath, const std::pair<int, int> &offset) {
    std::ifstream inFile(Ipath, std::ios::binary);
    if (!inFile.is_open()) {
        puts("ZSTD decompress err");
        exit(1);
    }

    size_t compressedSize = offset.second;
    size_t startPos = offset.first;

    inFile.seekg(startPos, std::ios::beg);

    std::vector<char> compressedData(compressedSize);
    inFile.read(compressedData.data(), compressedSize);
    if (inFile.eof()) {
        puts("ZSTD decompress err");
        exit(1);
    }

    size_t decompressedSize = ZSTD_getDecompressedSize(compressedData.data(), compressedSize);
    std::vector<char> decompressedData(decompressedSize);

    size_t actualDecompressedSize = ZSTD_decompress(decompressedData.data(), decompressedSize, 
                                                  compressedData.data(), compressedSize);
    if (ZSTD_isError(actualDecompressedSize)) {
        puts("ZSTD decompress err");
        exit(1);
    }

    // 直接将解压后的数据存入vector<char>，无需转换为string
    decompressedData.resize(actualDecompressedSize);
    byteStream = std::move(decompressedData);
}
