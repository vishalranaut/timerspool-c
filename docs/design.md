# Event loops

## Goal

Balance timer deadlines and readiness events under a bounded polling budget.

## Decision

Maintain deadlines in an indexed binary heap ordered by deadline and stable sequence. A generation on each slot prevents stale cancellation after slot reuse. Polling alternates due timers with a FIFO of readiness notifications and applies a caller-supplied event budget.

## Constraints

The caller advances a monotonic clock and supplies readiness notifications. All storage is bounded and callbacks run outside the scheduler. There is no operating-system polling adapter.

## Verification

Reuse timer slots and reject old cancellation handles. Check delivery order and the per-poll event budget. Run [the checks](../checks.c) with `bash verify.sh`. The optional `bash benchmark.sh` measures the full verification cycle, including tool startup and compilation where applicable.
