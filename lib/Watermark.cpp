#include "Watermark.h"
#include "BMPInterface.h"

namespace bmp {

bool ApplyWatermark(Bmp& image, Bmp& watermark) {
    if (watermark.Width() > image.Width() || watermark.Height() > image.Height()) {
        return false;
    }

    // BMP rows start at the bottom, so only x needs an offset.
    uint32_t offset_x = image.Width() - watermark.Width();
    for (uint32_t y = 0; y < watermark.Height(); ++y) {
        for (uint32_t x = 0; x < watermark.Width(); ++x) {
            Color& pixel = image.Pixel(offset_x + x, y);
            const Color& mark = watermark.Pixel(x, y);

            pixel.red = (pixel.red + mark.red) / 2;
            pixel.green = (pixel.green + mark.green) / 2;
            pixel.blue = (pixel.blue + mark.blue) / 2;
        }
    }
    return true;
}

}
