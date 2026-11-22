#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct BITMAPFILEHEADER //14B - Primo blocco
{
    std::uint16_t bfType; 
    std::uint32_t bfSize;
    std::uint16_t bfReserved1;
    std::uint16_t bfReserved2;
    std::uint32_t bfOffBits;
};

struct BITMAPINFOHEADER //40B - Secondo blocco
{
    std::uint32_t biSize;
    std::int32_t biWidth;
    std::int32_t biHeight;
    std::uint16_t biPlanes;
    std::uint16_t biBitCount;
    std::uint32_t biCompression;
    std::uint32_t biSizeImage;
    std::int32_t biXPelsPerMeter;
    std::int32_t biYPelsPerMeter;
    std::uint32_t biClrUsed;
    std::uint32_t biClrImportant;
};

struct BMPCOLOR
{
    std::uint8_t b;
    std::uint8_t g;
    std::uint8_t r;
    std::uint8_t a;
};

struct BMPPACK //56B - Primo + Secondo. (in realtà 54B ma ci sono 2B di padding nel I°)
{
    BITMAPFILEHEADER bmpFheader;
    BITMAPINFOHEADER bmpIheader;
    std::vector<BMPCOLOR> bmpPalette;
};

BMPPACK loadBMP(std::string);