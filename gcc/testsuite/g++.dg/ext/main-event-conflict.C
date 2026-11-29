// { dg-do compile }
// { dg-options "-std=c++26 -fmain-event" }

struct A { A (char **, char **); };
struct B { B (char **, char **); };
int main (A); // { dg-message "previous declaration" }
int main (B turkey) {} // { dg-error "conflicting entry forms" }
