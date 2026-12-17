add_executable(watermark_test WatermarkTest.cpp)

target_link_libraries(watermark_test PRIVATE BMPInterface)

add_test(NAME WatermarkTest
         COMMAND sh -c "rm -f ${CMAKE_CURRENT_BINARY_DIR}/output.bmp && $<TARGET_FILE:watermark_test> ${CMAKE_CURRENT_BINARY_DIR}/output.bmp")

set_tests_properties(WatermarkTest PROPERTIES WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})