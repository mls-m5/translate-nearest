# translate-nearest

A joke "translator" (2017): every word is replaced with the nearest word,
by Levenshtein edit distance, in a list of about 10 000 common Swedish
words (`wordlist.txt`). "jag gillar programering" becomes "jag dollar
regering".

    translate-nearest hello world      # translate the arguments
    echo "some text" | translate-nearest

The program reads `wordlist.txt` from the current directory. The old web
interface (`index.html`, `main.js`, `translate.php`) sent the text of a
text box to the program on a PHP server.

## Building

With CMake (the old Makefile is kept, but CMake is the documented way):

    cmake -S . -B build
    cmake --build build
    cd build && ./translate-nearest hello world

The build copies `wordlist.txt` into the build directory.

For the web, with Emscripten:

    emcmake cmake -S . -B build-web
    cmake --build build-web

This gives `build-web/translate-nearest.html` with `wordlist.txt`
preloaded. Set `-DWEB_SHELL_FILE=<file>` to use another Emscripten shell
page.

## Status

- Native: builds with current gcc and clang and translates arguments and
  standard input.
- Web: each line is read from the page (the input line of the gallery's
  shell through `Module.readLine()`, or a `prompt()` dialog without it,
  with Asyncify) and translated as soon as it is entered. The PHP
  interface is not part of the web build.
- `translate` in the repository is an old Linux binary from 2017; it is
  not used by the CMake build.
