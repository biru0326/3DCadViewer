
#include "CadViewer/Application.h"

#include <iostream>
#include <exception>

int main()
{
    try
    {
        CadViewer::Application application;

        application.Run();
    }
    catch (const std::exception& exception)
    {
        std::cerr << "CadViewer Error: "
            << exception.what() << '\n';

        return -1;
    }

    return 0;
}
