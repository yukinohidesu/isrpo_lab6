#include "BMPInterface.h"
#include "Watermark.h"
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: watermark_test <output.bmp>\n";
        return 1;
    }

    if (!fs::exists("tests/original.bmp") || !fs::exists("tests/watermark.bmp") ||
        !fs::exists("tests/expected.bmp")) {
        std::cerr << "Missing test images. Run the test from the project root.\n";
        return 1;
    }

    bmp::Bmp image("tests/original.bmp");
    bmp::Bmp mark("tests/watermark.bmp");
    if (bmp::ApplyWatermark(mark, image)) {
        std::cerr << "Oversized watermark was accepted\n";
        return 1;
    }

    if (!bmp::ApplyWatermark(image, mark)) {
        std::cerr << "Watermark is too large\n";
        return 1;
    }

    image.SetPath(fs::absolute(argv[1]).string());
    if (!image.Write()) {
        return 1;
    }

    bmp::Bmp result(argv[1]);
    bmp::Bmp expected("tests/expected.bmp");
    if (result.Width() != expected.Width() || result.Height() != expected.Height()) {
        std::cerr << "Wrong image size\n";
        return 1;
    }

    for (uint32_t y = 0; y < result.Height(); ++y) {
        for (uint32_t x = 0; x < result.Width(); ++x) {
            const auto& pixel = result.Pixel(x, y);
            const auto& ref = expected.Pixel(x, y);
            if (pixel.red != ref.red || pixel.green != ref.green || pixel.blue != ref.blue) {
                std::cerr << "Wrong color at " << x << ", " << y << '\n';
                return 1;
            }
        }
    }
}
