# DEMOS

## UV_THREADPOOL_SIZE experiment
The single most "ohhh, THAT'S why" moment available. One Node script: launch 8 concurrent fs.readFile calls (or better, dns.lookup / pbkdf2), time them. Run with default pool (4 threads): you'll see batches of 4. Run with UV_THREADPOOL_SIZE=16: suddenly all 8 run in parallel. Zero C required — it's pure Node + an env var — but it makes the thread pool visible. This is the demo where the room goes quiet and then asks questions.

## strace on a Node process
Run a small Node HTTP server under strace -f -e trace=network,read,write and show the actual syscalls. Then: "Node is one JS thread — but look at these threads" (ps -L), the 4 libuv pool threads sitting there. Connect it to your C Kafka sender: "these are the same syscalls my C program makes." Cheap, live, concrete.

## Phase diagram made real
A ~15-line script mixing setTimeout(fn, 0), setImmediate, process.nextTick, and a file read, then predict the output order as a group before running it. The predictions will be wrong in interesting ways — that's the demo. It turns the abstract phase diagram into a puzzle the audience just felt.

## Script with a lot of async 
write a simple scripting language called: "hoodie script" 
