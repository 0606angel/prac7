module;
// Global module fragment - includes go here
#include <vector>
#include <stdexcept>
#include <sstream>
#include <iostream>

export module UJImage;

import LibUtility;

export class UJImage
{
private:
    int width;
    int height;
    std::vector<UJPixel> pixels;

public:
    UJImage() : width(0), height(0) {}
    
    UJImage(int w, int h, UJPixel defaultPixel = {0, 0, 0}) 
        : width(w), height(h), pixels(w * h, defaultPixel) {}
    
    UJImage(const UJImage& other) 
        : width(other.width), height(other.height), pixels(other.pixels) {}
    
    UJImage& operator=(const UJImage& other)
    {
        if (this != &other)
        {
            width = other.width;
            height = other.height;
            pixels = other.pixels;
        }
        return *this;
    }
    
    bool operator==(const UJImage& other) const
    {
        if (width != other.width || height != other.height)
            return false;
            
        for (size_t i = 0; i < pixels.size(); i++)
        {
            if (!(pixels[i] == other.pixels[i]))
                return false;
        }
        return true;
    }
    
    UJPixel& operator()(int row, int col)
    {
        if (row < 0 || row >= height || col < 0 || col >= width)
            throw std::out_of_range("Pixel index out of range");
        return pixels[row * width + col];
    }
    
    const UJPixel& operator()(int row, int col) const
    {
        if (row < 0 || row >= height || col < 0 || col >= width)
            throw std::out_of_range("Pixel index out of range");
        return pixels[row * width + col];
    }
    
    UJPixel& operator[](int index)
    {
        if (index < 0 || index >= width * height)
            throw std::out_of_range("Pixel index out of range");
        return pixels[index];
    }
    
    const UJPixel& operator[](int index) const
    {
        if (index < 0 || index >= width * height)
            throw std::out_of_range("Pixel index out of range");
        return pixels[index];
    }
    
    // Fixed post-decrement operator - returns old value, modifies current object
    UJImage operator--(int)
    {
        UJImage temp(*this); // Create copy of current state
        
        // Modify current object
        for (auto& pixel : pixels)
        {
            pixel.intRed = (pixel.intRed - 1 + 256) % 256;
            pixel.intGreen = (pixel.intGreen - 1 + 256) % 256;
            pixel.intBlue = (pixel.intBlue - 1 + 256) % 256;
        }
        
        return temp; // Return the original value
    }
    
    UJImage operator+(const UJImage& other) const
    {
        if (width != other.width || height != other.height)
            throw std::invalid_argument("Images must have same dimensions for addition");
        
        UJImage result(width, height);
        for (int i = 0; i < width * height; i++)
        {
            result.pixels[i].intRed = (pixels[i].intRed + other.pixels[i].intRed) % 256;
            result.pixels[i].intGreen = (pixels[i].intGreen + other.pixels[i].intGreen) % 256;
            result.pixels[i].intBlue = (pixels[i].intBlue + other.pixels[i].intBlue) % 256;
        }
        return result;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const UJImage& image)
    {
        os << "P3\n" << image.width << " " << image.height << "\n255\n";
        
        for (int i = 0; i < image.width * image.height; i++)
        {
            os << image.pixels[i].intRed << " " 
               << image.pixels[i].intGreen << " " 
               << image.pixels[i].intBlue << " ";
        }
        
        return os;
    }
    
    int getWidth() const { return width; }
    int getHeight() const { return height; }
};