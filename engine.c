#include "engine.h"
#include <string.h>
static bool before(Loop *l, int a, int b) {
  Timer x = l->t[a], y = l->t[b];
  return x.when < y.when || (x.when == y.when && x.generation < y.generation);
}
static void swap(Loop *l, int a, int b) {
  int i = l->heap[a], j = l->heap[b];
  l->heap[b] = i;
  l->heap[a] = j;
  l->t[i].index = b;
  l->t[j].index = a;
}
static void repair(Loop *l, int k) {
  while (k && before(l, l->heap[k], l->heap[(k - 1) / 2])) {
    swap(l, k, (k - 1) / 2);
    k = (k - 1) / 2;
  }
  for (;;) {
    int a = 2 * k + 1;
    if (a >= l->n)
      break;
    if (a + 1 < l->n && before(l, l->heap[a + 1], l->heap[a]))
      a++;
    if (!before(l, l->heap[a], l->heap[k]))
      break;
    swap(l, a, k);
    k = a;
  }
}
static void erase(Loop *l, int id) {
  int k = l->t[id].index;
  swap(l, k, --l->n);
  l->t[id].active = false;
  if (k < l->n)
    repair(l, k);
}
uint64_t arm(Loop *l, int id, uint64_t when) {
  if (id < 0 || id >= CAP || l->seq == UINT64_MAX)
    return 0;
  if (l->t[id].active)
    erase(l, id);
  l->t[id] = (Timer){when, ++l->seq, l->n, true};
  l->heap[l->n++] = id;
  repair(l, l->n - 1);
  return l->seq;
}
bool cancel(Loop *l, int id, uint64_t gen) {
  if (id < 0 || id >= CAP || !l->t[id].active || l->t[id].generation != gen)
    return false;
  erase(l, id);
  return true;
}
bool ready(Loop *l, int value) {
  if (l->count == CAP)
    return false;
  l->q[(l->head + l->count++) % CAP] = value;
  return true;
}
int poll_events(Loop *l, uint64_t now, Event *out, int budget) {
  if (now < l->now || budget < 0 || !out)
    return -1;
  l->now = now;
  int i = 0;
  while (i < budget) {
    bool due = l->n && l->t[l->heap[0]].when <= now;
    if (!due && !l->count)
      break;
    if (due && (!l->count || !l->prefer_io)) {
      int id = l->heap[0];
      erase(l, id);
      out[i++] = (Event){true, id};
      l->prefer_io = true;
    } else {
      out[i++] = (Event){false, l->q[l->head]};
      l->head = (l->head + 1) % CAP;
      l->count--;
      l->prefer_io = false;
    }
  }
  return i;
}
