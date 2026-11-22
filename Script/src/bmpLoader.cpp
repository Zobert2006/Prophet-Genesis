#include "bmpLoader.hpp"
#include <fstream>
#include <stdexcept>
#include <iostream>

BMPPACK loadBMP(std::string filePath)
{

    std::ifstream file(filePath, std::ios::binary);
    if(!file.is_open())
    {
        throw std::runtime_error("FILE BMP NON TROVATO A QUESTO PERCORSO");
    }
    

    BITMAPFILEHEADER bmpFH;

    file.read(reinterpret_cast<char*>(&bmpFH.bfType), sizeof(bmpFH.bfType));
    file.read(reinterpret_cast<char*>(&bmpFH.bfSize), sizeof(bmpFH.bfSize));
    file.read(reinterpret_cast<char*>(&bmpFH.bfReserved1), sizeof(bmpFH.bfReserved1));
    file.read(reinterpret_cast<char*>(&bmpFH.bfReserved2), sizeof(bmpFH.bfReserved2));
    file.read(reinterpret_cast<char*>(&bmpFH.bfOffBits), sizeof(bmpFH.bfOffBits));
    

    
    BMPPACK bmpPack;
    bmpPack.bmpFheader = bmpFH;
    return bmpPack;

}

