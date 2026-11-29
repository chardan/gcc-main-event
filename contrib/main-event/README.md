# The main() Event: G++ prototype

This port implements the same body-injection rules as the Clang experiment,
behind the opt-in `-fthe-main-event` switch. The baseline is GCC 16.2.0,
tag `releases/gcc-16.2.0`, commit
`78d4ac73dd391005b895a6148cd9831e28e1208b`.

The compiler and its matching runtime libraries are installed locally at
`/home/jfw/cpp/claude-codex/gcc-main-install`. The source checkout is
`gcc-main-event`; the separate build directory is `gcc-main-build`.

## Try it

From `/home/jfw/cpp/claude-codex`:

```sh
gcc-main-install/bin/g++ -std=c++26 -fthe-main-event \
  -Wl,-rpath,"$PWD/gcc-main-install/lib64" \
  gcc-main-event/contrib/main-event/construct.cpp \
  -o gcc-main-build/main-event-construct
gcc-main-build/main-event-construct alpha "beta gamma"
```

The runtime search path selects this compiler's matching libstdc++ when the
example is run. `invoke.cpp` demonstrates a configured callable parser;
`insert-existing.cpp` demonstrates a qualified existing `forward_list` object.

## Semantics

* `int main(T args)` creates a body local as if the first statement were
  `T args(argv, argv + argc);`. It is direct, parenthesized initialization,
  without an intermediate copy or move.
* `const T` constructs a const local directly; an unqualified `T` gives a
  mutable local. The definition controls that constness even when an earlier
  declaration differs in top-level parameter cv-qualification.
* A declaration without a name still constructs an object and keeps it alive
  through the body. It introduces no `args` name.
* `int main(object)` accepts a bare, possibly qualified, name of an existing
  entity. A callable is invoked exactly as `object(argc, argv);`; its return
  value is discarded, with ordinary `[[nodiscard]]` diagnostics.
* For other class types, the generated statement is
  `std::copy(argv, argv + argc, std::inserter(object, std::begin(object)));`.
  A type with a `before_begin` member instead uses
  `object.insert_after(object.before_begin(), argv, argv + argc);`.
  The illustrated standard sequences preserve argument order and prepend
  arguments before existing elements.
* Classification selects an operation, then ordinary C++ checks it. A private,
  deleted, constrained-out, or otherwise invalid call does not fall back to
  insertion. There is no list of supported containers or new library concept.
* Required declarations must be visible, including `<algorithm>` and
  `<iterator>` for the `std::copy` expansion. No headers are synthesized.
* The range includes the program name when `argc` is nonzero and excludes
  the terminating null pointer. Hidden native inputs introduce no visible
  `argc` or `argv` names.
* Injection occurs inside the body compound-statement, including the protected
  block of a function-try-block. Construction, invocation, insertion, cleanup,
  and exceptions have their ordinary handwritten meanings. Existing objects
  keep their ordinary initialization and storage duration.
* A deferred name is outside the scope of `noexcept`, trailing return types,
  function contracts, and function-try-block handlers. Outer names continue
  to participate in ordinary lookup there. The object has body-local lifetime.
* `main` remains a non-template function. Native entry forms, including the
  customary third environment argument, retain their existing behavior.
* Source declarations are checked before a common native ABI can erase their
  differences. Distinct declared types or named entities, or mixed native and
  deferred forms, conflict. Aliases and renamed parameters work normally.
  This information survives PCH, and the PCH validity check requires matching
  `-fthe-main-event` settings.

No special adaptation makes `span<string_view>` constructible from `char**`;
`span<char* const>` can view the native pointer sequence. Additional startup
arguments mentioned as possible extensions in the paper are outside this port.

## Contracts

GCC 16.2 supports C++26 contracts with `-fcontracts`. Use
`-fcontract-evaluation-semantic=enforce` to exercise their runtime checks.
The G++ driver supplies the experimental contract runtime library automatically.

The ordinary order applies: function preconditions, the injected statement,
the user body and its local cleanup, then postconditions on normal exit.
The deferred argument object is destroyed with the body locals before the
postconditions. An existing parser's preconditions can observe its state
before parsing. Body assertions can use the constructed local normally.

No special contract timing or violation-handling rule is added. In particular,
if injected initialization throws and a function-try-block handler returns,
postconditions apply to that normal return, through the existing rules.

## Build

Check for active builds before compiling. Use one build driver and at most
eight compilation jobs; keep build configurations and testing sequential.
The exact initial configure command is recorded in
`../gcc-main-build/configure-command.txt`.

The local build uses C and C++ only, with bootstrap and multilib disabled,
checking enabled, and host compilation at `-O1 -g1`. GCC's
`contrib/download_prerequisites --no-isl` supplies and verifies local GMP,
MPFR, MPC, and gettext sources. These prerequisite libraries are built locally.

To configure another checkout with the same settings, starting in the source
directory:

```sh
./contrib/download_prerequisites --no-isl
mkdir -p ../gcc-main-build
cd ../gcc-main-build
CC=/usr/bin/gcc CXX=/usr/bin/g++ CFLAGS='-O1 -g1' CXXFLAGS='-O1 -g1' \
  ../gcc-main-event/configure --prefix="$PWD/../gcc-main-install" \
  --enable-languages=c,c++ --disable-bootstrap --disable-multilib \
  --disable-nls --enable-checking=yes --disable-libsanitizer \
  --disable-libquadmath --disable-libgomp --disable-libssp --disable-libvtv \
  --disable-libstdcxx-pch --disable-lto --without-isl --without-zstd \
  --with-system-zlib=no
```

After editing compiler sources, from the build directory:

```sh
nice -n 10 make -j8 all-gcc
nice -n 10 make -j8 all-target-libgcc all-target-libstdc++-v3 all-target-libatomic
nice -n 10 make -j8 install-gcc install-target-libgcc \
  install-target-libstdc++-v3 install-target-libatomic
```

The libatomic installation includes `libatomic_asneeded`, which GCC 16's C++
driver requires. All install paths are under the local configured prefix.

## Test

From the source checkout:

```sh
python3 contrib/main-event/check.py --gxx ../gcc-main-install/bin/g++ -v
```

This suite ports the 51 Clang behavioral cases and adds six contract cases
and a GCC PCH option-compatibility check.
It compiles and runs sequentially. GCC diagnostic checks account for its native
wording, and PCH checks require the `-H` trace to confirm actual PCH use.

The native GCC tests live in `gcc/testsuite/g++.dg/ext/main-event*.C`.
A local DejaGnu installation is available in `../gcc-main-tools`.
From the workspace directory, run the GCC harness after builds finish:

```sh
PATH="$PWD/gcc-main-tools/bin:$PATH" \
LD_LIBRARY_PATH="$PWD/gcc-main-install/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" \
make -C gcc-main-build/gcc -j1 check-g++ \
  'RUNTESTFLAGS=dg.exp=main-event*.C'
```

For source-generating properties and checks extracted directly from the paper,
see [VERIFYING.rst](VERIFYING.rst). `verify.py` can check both patched compilers
sequentially, comparing each generated form with handwritten C++.

## Where to change the experiment

* `gcc/cp/parser.cc` recognizes the header forms, limits the existing-entity
  form to names, removes deferred names from header scope, and requests the
  startup statement when entering the body.
* `gcc/cp/decl.cc` records and checks source forms, lowers the native entry
  signature, and builds the startup declaration or expression with ordinary
  C++ semantic routines in `finish_main_event_startup`.
* `gcc/cp/cp-tree.h` provides the original-entry metadata. Its trees are traced
  by GCC's collector and PCH machinery. `gcc/cp/module.cc` streams the field.
* `gcc/c-family/c.opt` declares the feature switch; `c-pch.cc` checks it when
  deciding whether a PCH is compatible.
