// { dg-do compile }
// { dg-options "-std=c++26 -fmain-event" }

struct Parser {
  [[nodiscard]] int operator() (int, char **) { return 63; }
} parser;
int main (parser) {} // { dg-warning "ignoring return value" }
