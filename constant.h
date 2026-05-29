#pragma once

/**
 * @brief Limit constants
 */

#define MAX_TOKEN_SIZE 1000

#define MAX_LINE_SIZE 100000

#define MAX_LINE_TOT 1000000

#define DEFAULT_QUERY_OUTPUT_LIMIT 100

#define SKETCH_TEMPLATE_MAX_SIZE 10000

#define EXTRA_FILE_RAW_SIZE_LIMIT 10000000

#define DEFAULT_COMPRESS_LEVEL 10



/**
 * @brief parser controller
 */

#define DEFAULT_EPSILON 0.5
// #define DEFAULT_ETA 0.1
#define DEFAU_SPLIT_ETA 0.15

// #define DEFAULT_INDEX_BLOCK_SIZE 1200
// #define DEFAULT_INDEX_BLOCK_SIZE 100
#define DEFAULT_INDEX_BLOCK_SIZE 800

#define DEFAULT_COMPRESS_LEVEL 10

#define DEFAULT_UNIT_BLOCK_RATIO 5

#define LINETOT_BELOW_THIS_DO_NOT_USE_UNIT 400
#define BAD_TERM_CNT_BELOW_THIS_DO_NOT_USE_UNIT 50


/**
 * @brief compile and optimiz controller
 */

#define USE_DIFF_INDEX_POSTINGLIST
// #define USE_INDEX_POSTINGLIST_ALL_ZERO_CHECKER

#define DO_NOT_USE_INDEX_HEADER

// #define NEVER_CHECK_AND_NO_EXCEPTION

#define CHECK_IO_H_BYTESTREAM

#define COMPRESS_META_FILE




/**
 * @brief fun constants
 */

#define null_string "UCFSmEOP"
#define place_holder "eoOgrGsY"



/**
 * @brief debug and demo
 */

// #define DEMO_TEMPLATE 0

// #define GABAGE_COLLECT 1





/**
 * @brief math constant
 */

#define SHORT_LIMIT 65536