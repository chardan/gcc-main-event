// { dg-do run }
// { dg-options "-std=c++26 -fthe-main-event" }

int state;
namespace app {
struct Result { ~Result () { if (state != 1) __builtin_abort (); state = 2; } };
struct Parser {
  Result operator() (int count, char **values) & {
    if (state != 0 || count < 1 || values[count] != nullptr)
      __builtin_abort ();
    state = 1;
    return {};
  }
  void operator() (char **, char **) = delete;
} parser;
}
namespace alias = app;
int main (app::parser);
int main (alias::parser) {
  if (state != 2) __builtin_abort ();
}
