# Scheduler API - C (Mongoose) + dynamic plugin (basic FIFO)

## Prerequisites
- gcc, make
- Download `mongoose.c` and `mongoose.h` (single-file distribution) and place them into `third_party/`.
  - Recommended: https://github.com/cesanta/mongoose (use latest single-file distribution).
- Create `/usr/local/lib/algos` or supply plugin path when calling /run.

## Build
1. make
2. Build plugin:
   make plugin-basicfifo
3. Install plugin into algos dir:
   sudo mkdir -p /usr/local/lib/algos
   sudo cp plugins/basicfifo.so /usr/local/lib/algos/

## Run
- Ensure `pcb.txt` exists in project root.
- ./scheduler-api
- Server listens on http://0.0.0.0:8080

## Endpoints
- GET /processes -> JSON array of processes read from pcb.txt
- GET /algos -> JSON list of .so files in /usr/local/lib/algos
- POST /run -> run an algorithm plugin. Body example:
  {"algo":"basicfifo.so"}
  Or specify full path: {"algo":"/full/path/to/basicfifo.so"}

Response:
{
  "trace": [{"code":"p1","start":1,"end":4}, ...],
  "stats": {"per_process":[...], "avgRotation":..., "avgWaiting":...}
}
