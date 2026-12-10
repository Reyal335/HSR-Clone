cmake_minimum_required(VERSION 3.15)
project(MyProject)

set(CMAKE_CXX_STANDARD 20)
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_executable(MyProject ${PROJECT_SOURCES})
target_include_directories(MyProject PRIVATE src)

# The TUI is built on notcurses. Only the core library is linked (no
# image/video support), so the ffmpeg-backed libnotcurses isn't needed.
# MSYS2 UCRT64: pacman -S mingw-w64-ucrt-x86_64-notcurses
if(MINGW)
    target_link_libraries(MyProject PRIVATE notcurses-core)
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(NOTCURSES REQUIRED IMPORTED_TARGET notcurses-core)
    target_link_libraries(MyProject PRIVATE PkgConfig::NOTCURSES)
endif()
