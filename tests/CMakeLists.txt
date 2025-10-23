# Simple GTest setup - link directly to installed libraries

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTEST REQUIRED gtest)
pkg_check_modules(GTEST_MAIN REQUIRED gtest_main)

add_executable(gtest_sample sample_test.cpp)

target_include_directories(gtest_sample PRIVATE ${GTEST_INCLUDE_DIRS})
target_link_libraries(gtest_sample PRIVATE 
    ${GTEST_LIBRARIES} 
    ${GTEST_MAIN_LIBRARIES}
    pthread
)
target_compile_options(gtest_sample PRIVATE ${GTEST_CFLAGS_OTHER})

# Catch2 sample test - temporarily disabled due to linking issues
# add_executable(catch2_sample catch2_sample_test.cpp)
# target_include_directories(catch2_sample PRIVATE /usr/include/catch2)
# target_compile_features(catch2_sample PRIVATE cxx_std_17)

enable_testing()
add_test(NAME gtest_sample COMMAND gtest_sample)
# add_test(NAME catch2_sample COMMAND catch2_sample)
