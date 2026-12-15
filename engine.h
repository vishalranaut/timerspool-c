#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
enum { CAP = 128 };
typedef struct {
  uint64_t when, generation;
  int index;
  bool active;
} Timer;
typedef struct {
  bool timer;
  int id;
} Event;
typedef struct {
  Timer t[CAP];
  int heap[CAP], q[CAP], n, count, head;
  uint64_t seq, now;
  bool prefer_io;
} Loop;
uint64_t arm(Loop *, int, uint64_t);
bool cancel(Loop *, int, uint64_t);
bool ready(Loop *, int);
int poll_events(Loop *, uint64_t, Event *, int);
