import * as fs from "fs";

const FILE_TO_READ="../task_main.md"

// process.nextTick is outside of libuv
// Promise.then is in V8, not in libuv,
// THUS the enlisted above shall be first - they are outside of the libuv loop
// setTimeout - libuv timer
// setImmediate - libuv check phase
// eadFile - libuv poll, waiting for fs response etc

setTimeout(() => console.log('timer'), 0);
setImmediate(() => console.log('immediate'));
process.nextTick(() => console.log('nextTick'));
Promise.resolve().then(() => console.log('promise'));
fs.readFile(FILE_TO_READ, () => {
  setTimeout(() => console.log('timer-in-io'), 0);
  setImmediate(() => console.log('immediate-in-io'));
  process.nextTick(() => console.log('nextTick-in-io'));
});
