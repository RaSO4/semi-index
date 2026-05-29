# Semi Index

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

**Semi Index** is a log compression, indexing, and query system for semi-structured logs. It automatically extracts log templates, encodes dictionaries, inverted indexes, and data tables in a layered format, and stores them with [Zstandard](https://github.com/facebook/zstd) compression.



## Requirements

- C++11 compiler (g++ or clang++)
- [Zstandard](https://github.com/facebook/zstd) development library (`libzstd`)
- GNU Make
- Linux or macOS (uses POSIX APIs such as `unistd.h`)



## Installing Dependencies

**macOS (Homebrew)**

```bash
brew install zstd make
```

**Ubuntu / Debian**

```bash
sudo apt update
sudo apt install build-essential libzstd-dev pkg-config
```

**Fedora / RHEL**

```bash
sudo dnf install gcc-c++ make libzstd-devel pkg-config
```



## Build

```bash
make
```

This produces five executables:

| Binary | Description |
|--------|-------------|
| `compress` | Compress a single log file |
| `decompress` | Decompress a single log file |
| `query` | Query on a single log file |
| `multicompress` | Batch-compress multiple log files |
| `multiquery` | Query across multiple compressed log files |

Clean build artifacts:

```bash
make clean
```



## Sample Data

The `Sample/` directory contains five Hadoop HDFS log files (`0.log`–`4.log`). Together they comprise ~33K lines and ~5 MB of raw text.

> Note: These samples are small enough to compress in under a second per file on a typical laptop.



## Quick Start

All commands below are run from the project root (the directory containing the `Makefile`).

> **Log block size:** In production, logs are typically split into **64 MB** blocks before compression. At this size, Semi Index achieves favorable compression ratios (roughly **20×–200×**, depending on log type and content). The bundled `Sample/` files are only ~1 MB each for quick demonstration; smaller blocks yield lower compression ratios and are not representative of production performance.

### 1. Compress a single log file

Compress `Sample/1.log` into `output_single/`:

```bash
mkdir -p output_single
./compress -I Sample/1.log -O output_single/ -L 10
```

Expected output (abbreviated):

```
Parser: sketch group complete, total sketch: 56
PosTermParser::parse() complete
build template succeed on Epsilon 0.000, total: template 56, dict 432, line 3961
...
.extra generate succeed
compress succeed
~MetaParser()
```

This produces a compressed archive under `output_single/`:

```
output_single/
├── metaMeta
├── meta
├── dict
├── indexPostingList
├── ab
├── unit
├── table
└── extra
```

| Flag | Description |
|------|-------------|
| `-I` | Input log file path (required) |
| `-O` | Output directory; **must end with `/`** (required) |
| `-L` | ZSTD compression level (default 10) |

### 2. Query a single log file

Query the compressed archive. Semi Index matches your input against extracted templates using the same delimiter rules as compression.

| Flag | Description |
|------|-------------|
| `-I` | Compressed archive directory; **must end with `/`** (required) |
| `-R` | Print full matching log lines instead of line numbers |
| `-O` | Write results to a file instead of stdout |

```bash
echo "INFO org.apache.hadoop.hdfs.server.datanode.DataNode" | ./query -I output_single/
```

This returns 1-based line numbers of matching rows (up to 100 by default):

```
...
query on <INFO org.apache.hadoop.hdfs.server.datanode.DataNode> finished, find 101 in line 101
```

To print full log text (`-R`) or save results to a file (`-O`):

```bash
echo "INFO org.apache.hadoop.hdfs.server.datanode.DataNode" | ./query -I output_single/ -R
```

Interactive mode — type queries on stdin, enter `end` to quit:

```bash
./query -I output_single/
```

> **Token matching:** Semi Index only matches **complete tokens**, not substrings. Query terms must align exactly with a token as produced by the delimiter-based tokenizer. For example, if a log line contains the token `block` (i.e. `\tblock\t` after tokenization), you must query `block` — querying `blo` will not match.

### 3. Decompress a single log file

Fully restore the original log and verify line count:

```bash
./decompress -I output_single/ -O restored.log
wc -l restored.log Sample/1.log    # both should show 3961
```

`-I` must end with `/` (same as query).

### 4. Batch compression

`multicompress` expects input files named `{id}.log` (e.g. `0.log`, `1.log`, …) in a directory. The `Sample/` layout matches this convention. **Warning:** it deletes the output directory (`-O`) before writing.

```bash
./multicompress -I Sample/ -O output_batch/ -L 10
```

Both `-I` and `-O` must end with `/`.

Expected output (abbreviated):

```
    -  fileId 0 done, path: Sample/0.log
    -  fileId 1 done, path: Sample/1.log
    ...
    -  compress on Sample/ complete, success file: 5
```

The batch output directory:

```
output_batch/
├── meta          # list of file IDs
├── metaMeta      # per-file template counts and compression levels
├── 0/            # compressed archive for Sample/0.log
├── 1/
├── 2/
├── 3/
└── 4/
```

### 5. Batch query

Query across all compressed archives in a batch directory:

```bash
echo "INFO org.apache.hadoop.hdfs.server.datanode.DataNode" | ./multiquery -I output_batch/
```

`multiquery` scans each sub-archive and aggregates matching line numbers. Results are prefixed by file ID when using `-R`:

```bash
echo "INFO org.apache.hadoop.hdfs.server.datanode.DataNode" | ./multiquery -I output_batch/ -R
```



## Configuration

Key constants are defined in `constant.h`:

| Constant | Default | Description |
|----------|---------|-------------|
| `DEFAULT_INDEX_BLOCK_SIZE` | 800 | Block Size |
| `DEFAULT_UNIT_BLOCK_RATIO` | 5 | the ratio of Unit Size / Block Size |
| `DEFAULT_COMPRESS_LEVEL` | 10 | ZSTD compression level |
| `DEFAULT_QUERY_OUTPUT_LIMIT` | 100 | Maximum results per query |
| `MAX_LINE_SIZE` | 100000 | Maximum length of a single log line |



## Limitations

- In this version, only **ASCII** characters are processed and non-ASCII characters are skipped



## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.
