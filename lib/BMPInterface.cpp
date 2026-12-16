#include <fstream>
#include <cstdint>
#include <vector>
#include <string>
#include <iostream>
#include <filesystem>
#include <system_error>
#include "BMPInterface.h"

namespace {

// BMP header fields are stored least-significant byte first.
void Write2B(std::ofstream& os, uint16_t num) {
    os.put(num & 0xFF);
    os.put((num >> 8) & 0xFF);
}

void Write4B(std::ofstream& os, uint32_t num) {
  os.put(num & 0xFF);
  os.put((num >> 8) & 0xFF);
  os.put((num >> 16) & 0xFF);
  os.put((num >> 24) & 0xFF);
}

uint32_t Read4B(std::ifstream& is){
    uint32_t ans =0;
    for(int i =0; i< 4; ++i){
        ans += is.get() * (1<<(8*i));
    }
    return ans;
}

uint8_t SkipBytes(std::ifstream& is, uint64_t k){
    uint8_t readed;
    for(uint64_t i = 0;i<k;++i){
        readed = is.get();
    }
    return readed;
}

}

namespace bmp{

void Color::Write(std::ofstream& os) const{
    // Each 24-bit pixel is stored in RGB byte order.
    os.put(blue);
    os.put(green);
    os.put(red);
}

void Bmp::WriteHeader(std::ofstream& os) const{
    // BITMAPFILEHEADER stores the file size and pixel data offset.
    Write2B(os, kBfType);
    uint32_t row_size = ((kBiBitCount * width_ + 31) / 32) * 4;
    uint32_t data_size = row_size * height_;
    Write4B(os, data_size + kBitOffset);
    Write4B(os, 0);
    Write4B(os, kBitOffset);

    // BITMAPINFOHEADER describes the image dimensions and pixel format.
    Write4B(os, kBiSize);
    Write4B(os, width_);
    Write4B(os, height_);
    Write2B(os, kBiPlanes);
    Write2B(os, kBiBitCount);
    Write4B(os, kBiCompression);
    Write4B(os, kBiSizeImage);
    Write4B(os, kBiXPelsPerMeter);
    Write4B(os, kBiYPelsPerMeter);
    Write4B(os, kBiClrUsed);
    Write4B(os, kBiClrImportant);
}

void Bmp::WritePixels(std::ofstream& os) const{
    for(uint32_t y = 0; y<height_; ++y){
        for(uint32_t x =0; x<width_; ++x){
            pixels_[y][x].Write(os);
        }
        // Pad each row to a multiple of four bytes.
        uint64_t leftover_x = width_ * 3;
        while(leftover_x%4 !=0){
            os.put(0);
            ++leftover_x;
        }
    }
}


Bmp::Bmp(uint32_t width, uint32_t height, const std::vector<std::vector<Color>>& pixels, const std::string& output_path_str ): width_(width), height_(height), pixels_(height), path_(output_path_str){
    if(pixels.size() < height_){
        std::cerr<<"Wrong size of pixel array\n";
        return;
    }
    for(uint32_t i =0; i<height_; ++i){
        pixels_[i] = pixels[i];
        pixels_[i].shrink_to_fit();
        if(pixels_[i].size() != width_){
            std::cerr<<"Image has bad pixels array, result is undefined\n";
        }
    }
}

Bmp::Bmp(uint32_t width, uint32_t height, const std::string& output_path_str): width_(width), height_(height), pixels_(height), path_(output_path_str){
    for(uint32_t i =0; i< height_; ++i){
        pixels_[i] = std::vector<Color>(width_);
    }
}

Bmp::Bmp(const std::string& path_to_file): path_(path_to_file){
    std::ifstream is(path_to_file, std::ios::binary);
    if(!is){
        std::cerr<<"Error while reading image: "<<path_to_file<<"\n";
        return;
    }
    // Read bfOffBits at byte 10, then skip biSize to reach the dimensions.
    SkipBytes(is, 10);
    uint32_t image_offset = Read4B(is);
    SkipBytes(is, 4);
    width_ = Read4B(is);
    height_ = Read4B(is);
    // The stream is at byte 26. bfOffBits is relative to the file start.
    SkipBytes(is, image_offset - (10+4+4+4+4));
    uint64_t row_padding = (4 - (width_ * 3) % 4) % 4;
    pixels_ = std::vector<std::vector<Color>>(height_);
    // Keep rows in file order. A positive BMP height means bottom row first.
    for(uint32_t y =0; y< height_; ++y){
        pixels_[y] = std::vector<Color>(width_);
        for(uint32_t x =0; x<width_; ++x){
            Color& pixel = pixels_[y][x];
            pixel.blue = is.get();
            pixel.green = is.get();
            pixel.red = is.get();
        }
        SkipBytes(is, row_padding);
    }
}

bool Bmp::Write() const{
    std::error_code ec;
    if(fs::exists(path_, ec)){
        std::cerr<<"File: "<<path_.filename()<<" already exists\n";
        return false;
    }
    fs::path output_folder = path_;
    output_folder.remove_filename();
    fs::create_directories(output_folder, ec);
    if(ec){
        std::cerr<<"Error: "<<ec.message()<<"\n";
        return false;
    }
    std::ofstream os(path_, std::ios::binary);
    if(!os){
        std::cerr<<"Error while creating output path\n";
        return false;
    }

    WriteHeader(os);
    WritePixels(os);
    return true;
}

void Bmp::SetPath(const std::string& new_path){
    path_ = new_path;
}
std::string Bmp::Path() const{
    return path_;
}
uint32_t Bmp::Width() const{
    return width_;
}
uint32_t Bmp::Height() const{
    return height_;
}
Color& Bmp::Pixel(const uint32_t x, const uint32_t y){
    return pixels_[y][x];
}

}