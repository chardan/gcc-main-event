// { dg-do run }
// { dg-options "-std=c++26 -fthe-main-event" }

int state;
struct Check {
  ~Check () { if (state != 3) __builtin_abort (); }
} check;
struct Arguments {
  Arguments (char **first, char **last) {
    if (first == last || *last != nullptr) __builtin_abort ();
    state = 1;
  }
  Arguments (const Arguments &) = delete;
  Arguments (Arguments &&) = delete;
  ~Arguments () { if (state != 2) __builtin_abort (); state = 3; }
};
struct Local {
  ~Local () { if (state != 1) __builtin_abort (); state = 2; }
};
using Alias = Arguments;
int main (Arguments);
int main (const Alias turkey) {
  static_assert (__is_same (decltype (turkey), const Arguments));
  if (state != 1) __builtin_abort ();
  Local local;
}
