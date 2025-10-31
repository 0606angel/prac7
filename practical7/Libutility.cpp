module;
// Global module fragment
#include <cstdlib>

export module LibUtility;

export struct UJPixel
{
    int intRed;
    int intGreen;
    int intBlue;
    
    bool operator==(const UJPixel& other) const
    {
        return intRed == other.intRed && 
               intGreen == other.intGreen && 
               intBlue == other.intBlue;
    }
};

export enum ExitCode
{
    SUCCESS,
    ERROR_RANGE,
    ERROR_ARGS,
    ERROR_CONV
};