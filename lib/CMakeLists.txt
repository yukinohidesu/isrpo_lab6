add_library(BMPInterface
    BMPInterface.cpp
    Watermark.cpp
)

target_include_directories(BMPInterface PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})