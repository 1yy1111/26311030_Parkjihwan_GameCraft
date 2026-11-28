#pragma once
#include <glc2d.h>
#include <string>

class GraphicEngine
{
public:
    struct GAME_WINDOW
    {
        int x{};
        int y{};

        int scnW{};
        int scnH{};

        std::string name{};

        bool bWindowed{ true };
        float scnScale{ 1.0f };
    };

    int Init(const GAME_WINDOW& gameWindow);
    void Destroy();

    int Run();

    static int Update();
    static int Render();

    void SetColor(unsigned long color);

private:
    bool m_isInitialized{};
};