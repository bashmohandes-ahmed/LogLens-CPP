# LogLens

A small, dependency-free C++17 command-line utility for inspecting application log files. It parses common timestamp/severity formats, filters entries, summarizes severity counts, and exports CSV or JSON reports.

## Features

- Parses timestamped records with bracketed or plain severity labels.
- Recognizes TRACE, DEBUG, INFO, WARN/WARNING, ERROR/ERR, and FATAL/CRITICAL.
- Case-insensitive message search.
- Minimum-severity filtering.
- Severity summary and error/fatal collection.
- CSV and JSON export.
- CMake build and a lightweight test executable.

## Build

Requirements: CMake 3.20+ and a C++17 compiler.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

On Windows, the executable may be located under `build/Release/` when using a multi-configuration generator.

## Usage

```bash
loglens --input examples/sample.log
loglens --input examples/sample.log --level WARNING
loglens --input examples/sample.log --contains database
loglens --input examples/sample.log --level ERROR --csv errors.csv --json report.json
```

## Input format

Supported examples:

```text
2026-12-18 10:20:30 [ERROR] database connection failed
2026-12-18T10:20:30Z INFO service started
```

Lines that do not match the supported format are retained as `UNKNOWN` entries rather than discarded.

## Project layout

```text
include/loglens/   Public headers
src/               Implementation and CLI
tests/             Automated tests
examples/          Sample input
docs/              Design notes and format details
```

## Scope

LogLens is intended as a compact, extensible log-inspection tool. It currently reads one input file at a time and keeps parsed records in memory. It does not yet implement recursive directory scanning, multiline stack-trace grouping, or streaming exports.

## License

All rights reserved. See [LICENSE](LICENSE).
