# timerspool-c

Balance timer deadlines and readiness events under a bounded polling budget.

Maintain deadlines in an indexed binary heap ordered by deadline and stable sequence. A generation on each slot prevents stale cancellation after slot reuse. Polling alternates due timers with a FIFO of readiness notifications and applies a caller-supplied event budget.

## Run the checks

Use GCC with C17 on Linux with address and undefined behavior sanitizers. From the repository root run the same checks as CI.

```sh
bash verify.sh
```

## Executable example

[Source](engine.c) · [Full test suite](checks.c) · [Design decision](docs/design.md)

Reuse timer slots and reject old cancellation handles. Check delivery order and the per-poll event budget. The following example is the full contents of `checks.c`.

```c
#include "engine.h"
#include <assert.h>
#include <string.h>
int main() {
  Loop loop = {0};
  Event ev[CAP * 2];
  for (int i = 0; i < CAP; i++) {
    uint64_t old = arm(&loop, i, 100);
    arm(&loop, i, CAP - i);
    assert(!cancel(&loop, i, old));
    assert(ready(&loop, i));
  }
  assert(!ready(&loop, 5));
  assert(poll_events(&loop, CAP, ev, 2 * CAP) == 2 * CAP);
  for (int i = 0; i < CAP; i++) {
    assert(ev[i * 2].timer && ev[i * 2].id == CAP - i - 1);
    assert(!ev[i * 2 + 1].timer && ev[i * 2 + 1].id == i);
  }
  assert(poll_events(&loop, 0, ev, 1) < 0);
  for (int i = 0; i < CAP; i++) {
    uint64_t t = arm(&loop, i, 500);
    if (i % 2)
      assert(cancel(&loop, i, t));
  }
  assert(poll_events(&loop, 500, ev, 1) == 1);
  assert(poll_events(&loop, 500, ev, CAP) == CAP / 2 - 1);
  return 0;
}
```

## Limits

The caller advances a monotonic clock and supplies readiness notifications. All storage is bounded and callbacks run outside the scheduler. There is no operating-system polling adapter.

## Further work

Support multiple pollers. See [contribution notes](CONTRIBUTING.md) and [license](LICENSE).
