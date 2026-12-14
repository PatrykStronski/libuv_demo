import * as fs from "fs";

const DIRNAME = './input/'

const POOL = process.env.UV_THREADPOOL_SIZE || 4;
console.log(`pool size: ${POOL}, pid: ${process.pid}`);
const t0 = Date.now();

function promiseReadFileExtended(file: string): Promise<void> {
  return new Promise((res, rej) => {
    const start = Date.now() - t0;
    fs.open(file, (err1, fd) => { // fd is file descriptor
      if (err1) return rej(err1);
      fs.stat(file, (err2,data) => {
          if (err2) return rej(err2);
          fs.readFile(file, (err3, data) => {
              if (err3) return rej(err3);
              const done = Date.now() - t0;
              console.log(`${file}: start=${start}ms done=${done}ms (${done - start}ms)`);
              res();
          })
      })
    });
  });
}

function promiseReadFile(file: string): Promise<void> {
  return new Promise((res, rej) => {
    const start = Date.now() - t0;
    fs.readFile(file, (err1, data) => { 
      if (err1) return rej(err1);
      const done = Date.now() - t0;
      console.log(`${file}: start=${start}ms done=${done}ms (${done - start}ms)`);
      res();
    });
  });
}

async function processFiles(files: string[]): Promise<void> {
    await Promise.all(files.map(async (f) => {
        return promiseReadFileExtended(f)
    }))
}

fs.readdir(DIRNAME, (err: unknown, files: string[]) => {
    if(err) console.error('Dammit, we ve gotta problem!');
    const start = Date.now() - t0;
    processFiles(files.map(f => `${DIRNAME}${f}`)).then(() => {
        console.log(`All files start=${start}ms  done=${Date.now() - t0}ms`);
    }) 
})
