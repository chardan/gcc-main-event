// { dg-do run }
// { dg-options "-std=c++26 -fthe-main-event" }

struct Arguments {
  int count = 0;
  int before_begin () const { return -1; }
  void insert_after (int where, char **first, char **last) {
    if (where != -1 || *last != nullptr) __builtin_abort ();
    count = last - first;
  }
} args;
int main (args) {
  if (args.count < 1) __builtin_abort ();
}
