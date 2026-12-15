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
