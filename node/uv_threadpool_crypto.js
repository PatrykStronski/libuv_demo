const crypto = require('crypto');
const POOL = process.env.UV_THREADPOOL_SIZE || 4;
console.log(`pool size: ${POOL}, pid: ${process.pid}`);
const t0 = Date.now();

for (let i = 0; i < 8; i++) {
  const start = Date.now() - t0;
  crypto.pbkdf2('secret', 'salt', 200_000, 64, 'sha512', () => {
    console.log(`task ${i}  start=${start}ms  done=${Date.now() - t0}ms`);
  });
}
