cmake_minimum_required(VERSION 4.5.1)
project("multithreading" VERSION 1.0.0 DESCRIPTION "Practice multithreading and concurrency with book" LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS)

add_subdirectory(atomicflag)
add_subdirectory(atomics)
add_subdirectory(mutex)
add_subdirectory(spinlock)
add_subdirectory(thread-synchronization-atomic-flag)
