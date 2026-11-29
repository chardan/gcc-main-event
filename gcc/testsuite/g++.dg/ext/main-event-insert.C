// { dg-do run }
// { dg-options "-std=c++26 -fthe-main-event" }

#include <algorithm>
#include <iterator>
#include <string>
#include <vector>

std::vector<std::string> args{"existing"};
int main (args) {
  if (args.size () != 2 || args.front ().empty () || args.back () != "existing")
    __builtin_abort ();
}
