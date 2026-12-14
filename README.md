# libuv demos

Small C and Node.js programs demonstrating libuv event-loop behavior,
asynchronous I/O, DNS lookup, timers, and the thread pool. The `fs/` directory
is intentionally not covered here.

## `simple/`

Standalone C examples built with the included Makefile:

- `hello_world.c` initializes and runs an empty libuv loop.
- `idle.c` uses an idle callback to count loop iterations.
- `timeout.c` counts in an idle callback until a timer fires.
- `read_multiple.c` scans `./to_read` and prints the entry names.
- `catuv.c` reads a file given on the command line and writes its contents to
  standard output using libuv file-system callbacks.
- `resolve_address.c` resolves a hostname to IPv4 and attempts a TCP connection
  to port 443.
- `generate_files.sh` creates random files in `./input` (20 files of 200 MB by
  default). **It removes the existing `./input` directory before creating the
  files.**

## `domain_monitor/`

`main.c` scans files in `./domains`; the file-system callbacks read each
domain, `domain.c` resolves it, and `csv.c` appends the domain, IP, and status
to `report.csv`. The current implementation marks successfully resolved
domains active; it does not perform a TCP reachability check. `make` builds
`domain_monitor.out` (the Makefile expects libuv to be installed via Homebrew).

## `node/`

- `phase_diagram.js` compares output timing for timers, immediates,
  `process.nextTick`, promises, and file I/O callbacks.
- `uv_threadpool_crypto.js` launches eight asynchronous PBKDF2 jobs and logs
  their completion times to demonstrate thread-pool concurrency.
- `fs_uv_pool_size.ts` reads files from `./input` concurrently and reports
  elapsed times, with the pool size shown from `UV_THREADPOOL_SIZE` (default
  `4`).
- `fs_prerun.sh` recreates `./input` and generates the input files used by the
  file-I/O experiment, deleting any existing contents in that directory.
