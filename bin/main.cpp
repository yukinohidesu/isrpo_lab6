#include "BMPInterface.h"
#include "Watermark.h"

#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <original.bmp> <watermark.bmp> <output.bmp>\n";
        return 1;
    }
    
    try {
        bmp::Bmp image(argv[1]);
        bmp::Bmp mark(argv[2]);

        if (!bmp::ApplyWatermark(image, mark)) {
            std::cerr << "Watermark is too large for the image\n";
            return 1;
        }

        image.SetPath(argv[3]);
        if (!image.Write()) {
            std::cerr << "Failed to write " << argv[3] << '\n';
            return 1;
        }

        std::cout << "Saved to " << argv[3] << '\n';
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

}