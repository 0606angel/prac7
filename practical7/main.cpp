import <iostream>;
import LibUtility;
import UJImage;

void compare(const UJImage& objImageLHS, const UJImage& objImageRHS)
{
    if (objImageLHS == objImageRHS)
    {
        std::cout << "The images are similar" << std::endl;
    }
    else
    {
        std::cout << "The images are NOT similar" << std::endl;
    }
}

int main()
{
    try {
        // Create images
        UJImage objImage_1;
        UJImage objImage_2(450, 450, {250, 150, 50});

        // Comparison Operator
        compare(objImage_1, objImage_2);

        // Assignment Operator
        objImage_1 = objImage_2;
        // Comparison Operator
        compare(objImage_1, objImage_2);

        // [] Index Operator
        std::cout << objImage_1[9030].intRed << " " << objImage_1[9030].intGreen << std::endl;
        std::cout << objImage_1[13520].intRed << " " << objImage_1[13520].intGreen << std::endl;
        
        // () Operator
        objImage_1(20, 30) = {1, 1, 1};
        objImage_1[9030] = {5, 5, 5};
        
        std::cout << objImage_1(20, 30).intRed << " " << objImage_1(20, 30).intGreen << std::endl;
        std::cout << objImage_1(30, 20).intRed << " " << objImage_1(30, 20).intGreen << std::endl;

        // Assignment Operator
        objImage_1 = objImage_2;
        
        // Post-decrement Operator
        compare(objImage_1--, objImage_2);
        
        // Comparison Operator
        compare(objImage_1, objImage_2);
        
        // + Operator
        UJImage objImage_3 = objImage_1 + objImage_2;

        // << Insertion Operator
        std::cout << objImage_3 << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return ERROR_RANGE;
    }

    return SUCCESS;
}