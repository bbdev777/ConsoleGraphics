
#include <vector>

#include "ConsoleApp.h"
#include "FlameModel.h"


namespace
{
    const int   palette[] = {F_BLACK, F_ORANGE, F_RED, F_RED, F_RED, F_YELLOW, F_YELLOW, F_YELLOW, F_WHITE, F_WHITE, F_WHITE, F_WHITE};

    struct KernelOffsets
    {
        int     x = 0;
        int     y = 0;
    };

    const std::vector<KernelOffsets>  kernel
    {
        { 0,  1},
        {-1,  0},
        { 1,  0},
        { 0, -1},
    };
}

int     GetColor(int x, int y, int width, int height, const std::vector<int>& data);
void    PutFlameToDisplay(ConsoleGraphics::Display &display, const Blur::FlameModel &model);

int main()
{
    ConsoleGraphics::ConsoleApp application;
    Blur::FlameModel   flameModel;

    flameModel.SetBounds(application.GetDisplay().GetWidth(), application.GetDisplay().GetHeight());

    application.GetDisplay().SetOnScreenSizeChanged([&](int width, int height)
    {
         flameModel.SetBounds(width, height); 
    });

    return application.Run([&](double, ConsoleGraphics::Display &display)
    {
        flameModel.Animate();

        PutFlameToDisplay(display, flameModel);
    },    
    30,
    false);
}

int     GetColor(int x, int y, int width, int height, const std::vector<int>& data)
{
    const int   offset = y * width + x;
    int         flags = 0;

    for (const KernelOffsets& kernelItem: kernel)
    {
        const int neighbourX = x + kernelItem.x;
        const int neighbourY = y + kernelItem.y;

        if (neighbourX < 0 || neighbourX >= width || neighbourY < 0 || neighbourY >= height)
            continue;

        const int index = neighbourY * width + neighbourX;

        if (data[index] > 0)
            flags |= 2;
        else if (data[index] == 0)
            flags |= 1;
    }

    return flags == 3 ? F_BLUE : palette[data[offset]];
}

void PutFlameToDisplay(ConsoleGraphics::Display &display, const Blur::FlameModel &model)
{
    const std::vector<int>&   data = model.GetData();
    const int                 width = display.GetWidth();
    const int                 height = display.GetHeight();

    if (width <= 0 || height <= 0)
        return;

    if (data.size() < static_cast<size_t>(width) * height)
        return;

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            const int index = y * width + x;

            display.SetCharAt(index, ' ', GetColor(x, y, width, height, data), 3);
        }
    }
}
