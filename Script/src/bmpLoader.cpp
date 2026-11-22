#include "bmpLoader.hpp"
#include <fstream>
#include <stdexcept>
#include <iostream>
#include <vector>

BMPPACK loadBMP(std::string filePath)
{  
    BMPPACK bmpPack;

    std::ifstream file(filePath, std::ios::binary);
    if(!file.is_open())
    {
        throw std::runtime_error("FILE BMP NON TROVATO A QUESTO PERCORSO: " + filePath);
    }
    
    BITMAPFILEHEADER bmpFH;

    file.read(reinterpret_cast<char*>(&bmpFH.bfType), sizeof(bmpFH.bfType));
    file.read(reinterpret_cast<char*>(&bmpFH.bfSize), sizeof(bmpFH.bfSize));
    file.read(reinterpret_cast<char*>(&bmpFH.bfReserved1), sizeof(bmpFH.bfReserved1));
    file.read(reinterpret_cast<char*>(&bmpFH.bfReserved2), sizeof(bmpFH.bfReserved2));
    file.read(reinterpret_cast<char*>(&bmpFH.bfOffBits), sizeof(bmpFH.bfOffBits));
    
    BITMAPINFOHEADER bmpIH;

    file.read(reinterpret_cast<char*>(&bmpIH.biSize), sizeof(bmpIH.biSize));
    file.read(reinterpret_cast<char*>(&bmpIH.biWidth), sizeof(bmpIH.biWidth));
    file.read(reinterpret_cast<char*>(&bmpIH.biHeight), sizeof(bmpIH.biHeight));
    file.read(reinterpret_cast<char*>(&bmpIH.biPlanes), sizeof(bmpIH.biPlanes));
    file.read(reinterpret_cast<char*>(&bmpIH.biBitCount), sizeof(bmpIH.biBitCount));
    file.read(reinterpret_cast<char*>(&bmpIH.biCompression), sizeof(bmpIH.biCompression));
    file.read(reinterpret_cast<char*>(&bmpIH.biSizeImage), sizeof(bmpIH.biSizeImage));
    file.read(reinterpret_cast<char*>(&bmpIH.biXPelsPerMeter), sizeof(bmpIH.biXPelsPerMeter));
    file.read(reinterpret_cast<char*>(&bmpIH.biYPelsPerMeter), sizeof(bmpIH.biYPelsPerMeter));
    file.read(reinterpret_cast<char*>(&bmpIH.biClrUsed), sizeof(bmpIH.biClrUsed));
    file.read(reinterpret_cast<char*>(&bmpIH.biClrImportant), sizeof(bmpIH.biClrImportant));

    std::vector<BMPCOLOR> bmpP;
    bmpP.resize(bmpIH.biClrUsed);

    for (std::size_t i = 0; i < bmpP.size(); i++){
        file.read(reinterpret_cast<char*>(&bmpP[i]), sizeof(BMPCOLOR));
    }
    

    //file.read

    
    bmpPack.bmpFheader = bmpFH;
    bmpPack.bmpIheader = bmpIH;
    bmpPack.bmpPalette = bmpP;
    return bmpPack;

}

