cmake_minimum_required(VERSION 3.22)

project(RoomCorrectionTest)

enable_testing()

add_executable(${PROJECT_NAME}
        source/RoomCorrectionTest.cpp
)



target_link_libraries(${PROJECT_NAME}
        PRIVATE
        RoomCorrectionData
        RoomCorrectionPlugin
        GTest::gtest_main
        juce::juce_audio_utils
        juce::juce_dsp
)

target_include_directories(${PROJECT_NAME}
        PRIVATE
        ${GOOGLETEST_SOURCE_DIR}/googletest/include
        ${CMAKE_CURRENT_SOURCE_DIR}/../plugin/include
        ${JUCE_SOURCE_DIR}/modules
)

include(GoogleTest)
gtest_discover_tests(${PROJECT_NAME})