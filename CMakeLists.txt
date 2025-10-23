cmake_minimum_required(VERSION 3.22)
project(mailbox)

set(CMAKE_CXX_STANDARD 20)

find_package(OpenCV REQUIRED)
find_package(Boost REQUIRED  )
find_package(Crow REQUIRED)

add_executable(mailbox main.cpp)

target_link_libraries(mailbox PRIVATE ${OpenCV_LIBS} ${Boost_LIBRARIES})

# ------------------ Crow HTTP Server ------------------
add_executable(crow_server crow_server.cpp)
target_link_libraries(crow_server PRIVATE Crow::Crow pthread ${OpenCV_LIBS})
target_compile_features(crow_server PRIVATE cxx_std_14)
target_include_directories(crow_server PRIVATE ${OpenCV_INCLUDE_DIRS})

# ------------------ Unit tests (delegated to tests/CMakeLists.txt) ------------------
include(CTest)
add_subdirectory(tests)
