# Contributing

Run `bash verify.sh` before proposing changes. Include a minimal reproducer for each behavioral fix. Update [checks.c](checks.c) and describe the effect on memory use and running time.

The caller advances a monotonic clock and supplies readiness notifications. All storage is bounded and callbacks run outside the scheduler. There is no operating-system polling adapter.
