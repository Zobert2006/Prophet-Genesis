#include <iostream>
#include "bmpLoader.hpp"

int main() {
    //std::cout << "Prophet Genesis - Engine bootstrap OK\n";
    
    BMPPACK bmpPack;
    
    try
    {
        bmpPack = loadBMP("/Resources/sprite/animation/prophet_test.bmp");
        std::cout << static_cast<char>(bmpPack.bmpFheader.bfType & 0xFF)
                  << static_cast<char>(bmpPack.bmpFheader.bfType >> 8) << " ";
        std::cout << bmpPack.bmpFheader.bfSize << " ";
        std::cout << bmpPack.bmpFheader.bfReserved1 << " ";
        std::cout << bmpPack.bmpFheader.bfReserved2 << " ";
        std::cout << bmpPack.bmpFheader.bfOffBits << "\n";

        std::cout << bmpPack.bmpIheader.biSize << " ";
        std::cout << bmpPack.bmpIheader.biWidth << " ";
        std::cout << bmpPack.bmpIheader.biHeight << " ";
        std::cout << bmpPack.bmpIheader.biPlanes << " ";
        std::cout << bmpPack.bmpIheader.biBitCount << " ";
        std::cout << bmpPack.bmpIheader.biCompression << " ";
        std::cout << bmpPack.bmpIheader.biSizeImage << " ";
        std::cout << bmpPack.bmpIheader.biXPelsPerMeter << " ";
        std::cout << bmpPack.bmpIheader.biYPelsPerMeter << " ";
        std::cout << bmpPack.bmpIheader.biClrUsed << " ";
        std::cout << bmpPack.bmpIheader.biClrImportant << "\n";

        for(std::size_t i = 0; i < bmpPack.bmpPalette.size(); i++)
        {
            std::cout << "(" << (int) bmpPack.bmpPalette[i].b << "," << (int) bmpPack.bmpPalette[i].g << ","
                             << (int) bmpPack.bmpPalette[i].r << "," << (int) bmpPack.bmpPalette[i].a << ") ";
        }

        std::cout << "\n";
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << "\n";
    }

    return 0;
    
    
    
}
