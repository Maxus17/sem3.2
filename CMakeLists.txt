cmake_minimum_required(VERSION 3.8)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project(lab2)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    Catch2
    URL https://github.com/catchorg/Catch2/archive/refs/tags/v3.5.2.zip
)
FetchContent_MakeAvailable(Catch2)

add_library(core 
    core/src/resource.cpp
    core/src/tableres.cpp
    core/src/inp.cpp
    core/include/resource.h
    core/include/tableres.h
    core/include/inp.h
)

target_include_directories(core PUBLIC core/include)

add_library(apps_lib
    apps/src/menu.cpp
    apps/src/main.cpp
    apps/include/menu.h
)

target_include_directories(apps_lib PUBLIC apps/include)
target_link_libraries(apps_lib PRIVATE core)

add_executable(lab2 
    apps/src/main.cpp
)

target_link_libraries(lab2 PRIVATE apps_lib core)

add_executable(lab2_tests 
    tests/test_resource.cpp
    tests/test_tableres.cpp
)

target_link_libraries(lab2_tests PRIVATE core Catch2::Catch2WithMain)

enable_testing()
add_test(NAME lab2_tests COMMAND lab2_tests)