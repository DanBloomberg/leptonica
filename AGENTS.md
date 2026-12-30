# AGENTS.md

This file is for AI coding agents which prepare a pull request for Leptonica.
It lists what the maintainer asks for.

## Say that AI was used

- State in the description of the pull request that AI was used, and name the
  tool and the version of the model.
- The person who submits the pull request has to read and check the change, and
  the description has to say so with their name. An agent cannot make this
  statement for them.

## Leave the tests alone

- Do not add tests which only show that a fix works. The regression tests are
  there to show that results do not change, and they must not get bloated.
- Most fixes need no test. An argument check, a size limit or a fixed overflow
  is very unlikely to regress.
- Do not change the other programs in `prog/` either.
- Run the existing regression tests (`make check`) and say in the description
  that they still pass.

## Keep the change small and simple

- One problem per pull request. Send unrelated fixes as separate pull requests.
- Fix a problem in the function where it originates, not in its callers, and
  do not add a new function when the existing one can be corrected.
- Leptonica is a C library which prefers simple code to speed. It has no
  assembly code and no code for a special architecture.
- A new fuzzer must not read its input with libjpeg, libpng or libtiff. Their
  failures would be reported against Leptonica.
- Follow `style-guide.txt`.
