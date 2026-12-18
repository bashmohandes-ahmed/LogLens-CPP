# Input format

A recognized line contains a timestamp, a severity label, and a message.

Examples:

- `2026-12-18 10:20:30 [ERROR] database connection failed`
- `2026-12-18T10:20:30Z INFO service started`

Severity names are matched without regard to case. `WARN` maps to `WARNING`, `ERR` maps to `ERROR`, and `CRITICAL` maps to `FATAL`.

Unrecognized lines are preserved with level `UNKNOWN` and the trimmed original line as the message.
