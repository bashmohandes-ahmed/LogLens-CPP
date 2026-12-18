# Architecture

LogLens is split into four small layers:

- **Parsing** (`LogParser`) turns a raw line into a `LogEntry`.
- **Analysis** (`Analyzer`) computes severity counts and applies filters.
- **Export** (`Exporter`) writes selected records to CSV or a compact JSON report.
- **CLI** (`main.cpp`) validates arguments and coordinates the components.

The core library has no third-party dependencies, which keeps the build portable and makes the parsing and analysis code straightforward to test.
