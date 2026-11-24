cmake_minimum_required(VERSION 3.20)
project(BitvantaConsumer LANGUAGES C)

find_package(Bitvanta 0.1 CONFIG REQUIRED)
add_executable(bitvanta_consumer main.c)
target_link_libraries(bitvanta_consumer PRIVATE Bitvanta::Bitvanta)
enable_testing()
add_test(NAME Bitvanta::installed_consumer COMMAND bitvanta_consumer)
