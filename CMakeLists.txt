cmake_minimum_required(VERSION 3.16)

project(RainMachine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(CTest)

if(BUILD_TESTING)
    include(FetchContent)

    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2
        GIT_SHALLOW TRUE
    )

    set(INSTALL_GTEST OFF CACHE BOOL "Disable GoogleTest installation" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_executable(RainMachine_test
        tests/CalibrationLex_test.cpp
        CalibrationLex.cpp
        tests/CalibrationParser_test.cpp
        CalibrationParser.cpp
        tests/TextProcess_test.cpp
        TextProcess.cpp
        tests/MapLex_test.cpp
        MapLex.cpp
        tests/MapParser_test.cpp
        MapParser.cpp
    )

    target_include_directories(RainMachine_test PRIVATE
        ${PROJECT_SOURCE_DIR}
    )

    target_link_libraries(RainMachine_test PRIVATE GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(RainMachine_test)
endif()


add_executable(RainMachine main.cpp
    CalibrationLex.h CalibrationLex.cpp
    CalibrationParser.h CalibrationParser.cpp
    TextProcess.h TextProcess.cpp
    MapLex.h MapLex.cpp
    MapParser.h MapParser.cpp)

include(GNUInstallDirs)

install(TARGETS RainMachine
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY data
    DESTINATION ${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME}
)

install(FILES README.md
    DESTINATION ${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME}
)


