# Static Analyzer for C++ Projects

A modular, rule-based static analysis tool for C++ code.  
The analyzer scans project source files, builds lightweight ASTs from tokenized input, applies a configurable rule set, and generates a summary + JSON report of detected violations.

This project was developed as part of a final-year dissertation on static analysis and software quality.

## Features

- Rule-based analysis framework with reusable `Rule` metadata and execution pipeline.
- AST-first analysis flow with shared context and violation deduplication.
- Multi-threaded file analysis using a thread pool.
- JSON report generation in `./reports/`.
- Optional in-run cache (`--no-cache` to disable).
- Optional profiling mode (`--profile`) with stage timing breakdown.
- Summary metrics including total lines analyzed.

## Current Rule Set (20 Rules)

### Style
- `line-length`
- `trailing-ws`
- `tab-indent`
- `magic-number`
- `naming`
- `use-nullptr`
- `c-style-cast`
- `const-ref`
- `header-guard`

### Complexity
- `func-complexity`
- `deep-nesting`
- `large-file`
- `long-param-list`
- `empty-catch`
- `global-var`
- `raw-ptr`

### Security
- `unsafe-func`
- `hardcoded-cred`
- `int-narrowing`
- `ignored-retval`

## Build

### Prerequisites

- C++17 compiler (`g++` or `clang++`)
- `make`
- POSIX-like environment (tested on macOS/Linux)

### Build command

```bash
make
```

Output binary:

```text
bin/static_analyzer
```

Clean artifacts:

```bash
make clean
```

## Usage

```bash
./bin/static_analyzer <source-dir> [options]
```

### Options

- `--threads=N` : number of worker threads (default `4`)
- `--single-thread` : force single-thread mode
- `--verbose` : print each violation line-by-line
- `--profile` : print stage-level timing breakdown
- `--max-line=N` : line-length threshold (default `120`)
- `--no-cache` : disable in-memory token/AST/violation cache

### Examples

```bash
./bin/static_analyzer ./src --threads=8
./bin/static_analyzer ./src --single-thread --verbose
./bin/static_analyzer /Users/shima/Downloads/test_repos --threads=8 --no-cache --profile
```

## How Caching Works

Caching is **in-memory only** for the current process:

- Cache keys are file paths.
- Cached items: tokens, ASTs, and per-file violations.
- Cache is not persisted to disk between separate program runs.

So:

- Running the analyzer again starts with an empty cache.
- `--no-cache` can still impact performance **within a single run** by disabling reuse of repeated per-file artifacts.

## Profiling Output (`--profile`)

When enabled, the analyzer prints:

- files attempted / succeeded / failed
- total violations
- total analysis wall-clock time
- cumulative time in:
  - file loading
  - tokenization
  - AST parsing
  - rule evaluation

Note: stage totals are cumulative across files and can exceed wall-clock time in multi-threaded runs.

## Architecture Overview

### Pipeline

1. Discover C/C++ source files.
2. Load content.
3. Tokenize.
4. Parse to AST.
5. Build analysis context.
6. Execute registered rules.
7. Deduplicate violations.
8. Aggregate summary and write JSON report.

### Main Components

- `StaticAnalyser` : orchestrates analysis lifecycle.
- `RuleManager` : rule registration and execution.
- `AnalysisContext` : shared per-file analysis inputs.
- `ViolationSink` : centralized deduplication.
- `AnalysisReport` / `ReportManager` : summary + JSON output.
- `ThreadPool` / `WorkerThread` : concurrency primitives.
- `CacheManager` : optional in-run cache.

## Report Output

Each run includes:

- total lines analyzed
- total violations by severity
- per-rule summary table (console)
- JSON report file under `./reports/`

## Extending with New Rules

1. Create a class deriving from `Rule`.
2. Implement rule evaluation logic.
3. Register the rule in `main.cpp`.

Minimal pattern:

```cpp
analyser->registerRule(std::make_shared<MyNewRule>());
```

## Known Limitations

- Parser is lightweight and does not model full C++ semantics.
- Some rules still rely on heuristics and may produce false positives/negatives.
- No persistent cache across separate executions.

## Future Improvements

- More semantic AST support / stronger parser.
- Rule-level profiling breakdown.
- Persistent incremental cache (checksum-based invalidation).
- SARIF export and CI integration.
