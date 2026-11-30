// { dg-do run }
// { dg-options "-std=c++26 -fthe-main-event" }

struct Arguments { Arguments (char **, char **) { throw 17; } };
int main (Arguments args) try {
  __builtin_abort ();
} catch (int error) {
  if (error != 17) __builtin_abort ();
}
