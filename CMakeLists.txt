cmake_minimum_required(VERSION 3.20)

project(Not_Defteri LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Not_Defteri
        src/main.cpp
        src/ogrenci.cpp
        src/ders.cpp
        src/degerlendirme.cpp
        src/ders_kaydi.cpp
        src/karne.cpp
        src/not_defteri.cpp
)

target_include_directories(Not_Defteri PRIVATE
        include
)

if (MSVC)
    target_compile_options(Not_Defteri PRIVATE /W4)
else()
    target_compile_options(Not_Defteri PRIVATE -Wall -Wextra -pedantic)
endif()

enable_testing()

add_executable(testler
        tests/testler.cpp
        src/ogrenci.cpp
        src/ders.cpp
        src/degerlendirme.cpp
        src/ders_kaydi.cpp
        src/karne.cpp
        src/not_defteri.cpp
)

target_include_directories(testler PRIVATE
        include
)

if (MSVC)
    target_compile_options(testler PRIVATE /W4)
else()
    target_compile_options(testler PRIVATE -Wall -Wextra -pedantic)
endif()

add_test(NAME testler COMMAND testler)
