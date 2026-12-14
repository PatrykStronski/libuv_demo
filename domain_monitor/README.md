# Domain Monitor — TODO

Goal: read domains from /domains, resolve DNS, TCP-check each, write report.csv
(loop, cycle by cycle). Single-file C program using libuv.

## Phase 0 — Setup (30 min)
- [ ] Project folder + Makefile (`cc main.c -luv -o monitor`)
- [ ] Verify libuv dev package installed (`pkg-config --libs libuv`)
- [ ] v0 skeleton: init loop, one timer printing "tick", uv_run
- [ ] Commit: "skeleton runs"

## Phase 1 — Read domains (2–3 h)
- [ ] `uv_fs_open` + `uv_fs_read` on `/domains/domains.txt` (one domain per line)
- [ ] Parse into a list of per-domain context structs
- [ ] Context struct v1: { char *name; }
- [ ] Print all domains to stdout → exit
- [ ] free() everything, clean valgrind pass
- [ ] (Later) upgrade to `uv_fs_scandir` over /domains/*

## Phase 2 — DNS resolution (2–3 h)
- [ ] `uv_getaddrinfo` for each domain, all fired at once (concurrency!)
- [ ] Walk addrinfo chain, format IPs into a comma-separated string
- [ ] Print "example.com -&gt; 93.184.216.34, ..." AS CALLBACKS COMPLETE
      (note the out-of-order output — this is the event loop made visible)
- [ ] `uv_freeaddrinfo` in the callback (leak check: RSS must stay flat)
- [ ] Valgrind pass
- [ ] Checkpoint: all domains resolve, no leaks

## Phase 3 — TCP reachability check (2–3 h)
- [ ] After resolve: `uv_tcp_init` + `uv_tcp_connect` to port 443
- [ ] active = connect succeeded; on error → inactive
- [ ] Store 0/1 in context struct
- [ ] Connect timeout: `uv_timer_t` per connect (handle the
      timer/connect race: close exactly once!)
- [ ] Checkpoint: full sweep prints domain;ips;0/1 to stdout

## Phase 4 — CSV report (1 h)
- [ ] Accumulate results in memory per cycle
- [ ] At cycle end: `uv_fs_write` full report.csv (header + rows)
- [ ] Format: `domain;ips(comma-separated);active(0/1)`
- [ ] Check report.csv after run — correct rows, no garbage

## Phase 5 — Monitoring loop (1–2 h)
- [ ] Wrap sweep in `uv_timer_t` (e.g. every 10s, configurable)
- [ ] Free all per-cycle allocations when cycle ends (no leaks across cycles!)
- [ ] Clean shutdown on SIGINT: `uv_signal_t` → stop timer → uv_run returns
- [ ] Valgrind over 5+ cycles: memory must not grow

## Phase 6 — Demo polish (2 h)
- [ ] Test domains: mix of real + fake (e.g. example.com, nonexistent.invalid)
- [ ] Show status flip: block/unblock a domain mid-demo (iptables or
      point a domain to a dead IP in /etc/hosts)
- [ ] Pool experiment: time a 50-domain sweep with UV_THREADPOOL_SIZE=4
      vs 32 — record numbers for the slide
- [ ] Live demo dry run: `watch cat report.csv` + run monitor in second pane

## Known pitfalls (check before each commit)
- [ ] uv_getaddrinfo result freed with uv_freeaddrinfo, not free()
- [ ] Requests: uv_fs_req_cleanup / free own reqs; handles: uv_close only
- [ ] Never reuse a uv_fs_t or uv_getaddrinfo_t while in flight
- [ ] No shared static buffers — every in-flight op owns its memory
