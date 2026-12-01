cmake_minimum_required(VERSION 3.16)
project(translate-nearest CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(WEB_SHELL_FILE "" CACHE FILEPATH "Optional Emscripten shell file")

if(EMSCRIPTEN)
    set(CMAKE_EXECUTABLE_SUFFIX .html)
endif()

add_executable(translate-nearest main.cpp)

if(EMSCRIPTEN)
    target_link_options(translate-nearest PRIVATE
        -sALLOW_MEMORY_GROWTH=1
        -sASYNCIFY
        "-sEXPORTED_RUNTIME_METHODS=[\"stringToNewUTF8\"]"
        "SHELL:--preload-file ${CMAKE_CURRENT_SOURCE_DIR}/wordlist.txt@wordlist.txt")
    if(WEB_SHELL_FILE)
        target_link_options(translate-nearest PRIVATE --shell-file ${WEB_SHELL_FILE})
    endif()
else()
    # The program reads wordlist.txt from the current directory.
    configure_file(wordlist.txt wordlist.txt COPYONLY)
endif()
