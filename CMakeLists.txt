cmake_minimum_required(VERSION 3.20)

project(MyProject LANGUAGES CXX)

add_library(figures_lib OBJECT
    src/figure_registry.cpp
    src/figures.cpp
    src/factory.cpp
    src/abstract_factory.cpp
    src/app.cpp
)

target_compile_features(figures_lib PUBLIC cxx_std_20)

target_include_directories(figures_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(app src/main.cpp)

target_link_libraries(app PRIVATE figures_lib)

include(CTest)

if(BUILD_TESTING)

    include(FetchContent)

    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.18.0
        GIT_SHALLOW TRUE
    )

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(googletest)

    add_executable(figures_tests
        tests/figures_tests.cpp
        tests/factory_tests.cpp
        tests/abstract_factory_tests.cpp
        tests/app_tests.cpp
    )

    target_link_libraries(figures_tests
        PRIVATE
            figures_lib
            GTest::gtest_main
    )

    add_executable(registry_extension_tests
        tests/registry_extension_tests.cpp
    )

    target_link_libraries(registry_extension_tests
        PRIVATE
            figures_lib
            GTest::gtest_main
    )

    include(GoogleTest)

    gtest_discover_tests(figures_tests)
    gtest_discover_tests(registry_extension_tests)

endif()