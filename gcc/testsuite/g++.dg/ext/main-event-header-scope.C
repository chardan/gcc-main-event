// { dg-do compile }
// { dg-options "-std=c++26 -fmain-event" }

struct Arguments { Arguments (char **, char **); };
int main (Arguments turkey) noexcept (sizeof (turkey) > 0) {} // { dg-error "turkey.*not.*declared" }
