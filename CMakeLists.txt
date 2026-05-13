cmake_minimum_required(VERSION 3.23)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(MyProject)



add_executable(MyProgram)


target_sources(MyProgram
  PRIVATE
    src/main.cpp
)

find_package(OpenSSL REQUIRED)
target_link_libraries(MyProgram PRIVATE OpenSSL::SSL OpenSSL::Crypto)

find_package(httplib CONFIG REQUIRED)
target_link_libraries(MyProgram PRIVATE httplib::httplib)



if (MSVC)
    target_compile_options(MyProgram PRIVATE /utf-8)
endif()