#include <iostream>
#include "bmpLoader.hpp"

int main() {
    //std::cout << "Prophet Genesis - Engine bootstrap OK\n";
    
    BMPPACK bmpPack;
    
    try
    {
        bmpPack = loadBMP("Resources/sprite/animation/prophet_test.bmp");
        std::cout << static_cast<char>(bmpPack.bmpFheader.bfType & 0xFF)
                  << static_cast<char>(bmpPack.bmpFheader.bfType >> 8) << " ";
        std::cout << bmpPack.bmpFheader.bfSize << " ";
        std::cout << bmpPack.bmpFheader.bfReserved1 << " ";
        std::cout << bmpPack.bmpFheader.bfReserved2 << " ";
        std::cout << bmpPack.bmpFheader.bfOffBits << "\n";
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << "\n";
    }

    return 0;
    
    
    
}
