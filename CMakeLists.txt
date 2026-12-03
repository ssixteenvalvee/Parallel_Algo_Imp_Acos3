cmake_minimum_required(VERSION 3.16)
project(Parallel_Algo_Imp_Acos3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

add_executable(app
	src/main.cpp
	src/producer.cpp
	src/filter.cpp
	src/writer.cpp
	src/fmanager.cpp
)

target_include_directories(app PRIVATE include)

target_link_libraries(app PRIVATE Threads::Threads)
