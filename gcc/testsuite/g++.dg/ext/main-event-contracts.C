// { dg-do run }
// { dg-options "-std=c++26 -fthe-main-event -fcontracts -fcontract-evaluation-semantic=enforce" }

int state, pre_checks, post_checks;
bool before () { ++pre_checks; return state == 0; }
bool after () { ++post_checks; return state == 3; }
struct Check {
  ~Check () {
    if (state != 3 || pre_checks < 1 || post_checks < 1) __builtin_abort ();
  }
} check;
struct Arguments {
  Arguments (char **, char **) {
    if (state != 0 || pre_checks < 1) __builtin_abort ();
    state = 1;
  }
  ~Arguments () { if (state != 2) __builtin_abort (); state = 3; }
};
struct Local {
  ~Local () { if (state != 1) __builtin_abort (); state = 2; }
};
int main (const Arguments turkey) pre (before ()) post (after ()) {
  contract_assert (state == 1);
  Local local;
}
