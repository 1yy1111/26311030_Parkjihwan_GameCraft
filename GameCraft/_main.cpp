#include "App.h"

int main()
{
    App app{};

    int result = app.Init();

    if (0 > result)
    {
        return result;
    }

    return app.Run();
}