#pragma once
#include <fstream>
#include <cstdint>
#include <vector>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

namespace bmp{

const uint16_t kBfType = 0x4D42;
const uint32_t kBitOffset = 54;
const uint16_t kBiBitCount = 24;
const uint32_t kBiSize = 40;
const uint16_t kBiPlanes = 1;
const uint32_t kBiCompression =0;
const uint32_t kBiSizeImage = 0;
const uint32_t kBiXPelsPerMeter = 0;
const uint32_t kBiYPelsPerMeter = 0;
const uint32_t kBiClrUsed = 0;
const uint32_t kBiClrImportant = 0;

struct Color{
    uint8_t red;
    uint8_t green;
    uint8_t blue;

    void Write(std::ofstream& os) const;
};

// Represents a 24-bit BI_RGB bitmap with a BITMAPINFOHEADER.
class Bmp{

    uint32_t width_;
    uint32_t height_;
    std::vector<std::vector<Color>> pixels_;
    fs::path path_;

    void WriteHeader(std::ofstream& os) const;

    void WritePixels(std::ofstream& os) const;

public:

    explicit Bmp(uint32_t width, uint32_t height, const std::vector<std::vector<Color>>& pixels, const std::string& output_path_str );

    explicit Bmp(uint32_t width, uint32_t height, const std::string& output_path_str);

    explicit Bmp(const std::string& path_to_file);

    bool Write() const;

    void SetPath(const std::string& new_path);
    std::string Path() const;
    uint32_t Width() const;
    uint32_t Height() const;
    // Row zero is stored first in the BMP pixel array.
    Color& Pixel(const uint32_t x, const uint32_t y);

};

}