// { dg-do run }
// { dg-options "-std=c++26 -fthe-main-event" }

int state;
constexpr int args = 91;
struct Check { ~Check () { if (state != 2) __builtin_abort (); } } check;
struct Arguments {
  Arguments (char **, char **) { state = 1; }
  ~Arguments () { if (state != 1) __builtin_abort (); state = 2; }
};
int main (const Arguments) {
  static_assert (args == 91);
  if (state != 1) __builtin_abort ();
}
