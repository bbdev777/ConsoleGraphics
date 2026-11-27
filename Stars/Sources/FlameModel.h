#pragma once

#include <algorithm>
#include <math.h>
#include <utility>
#include <vector>
#include <random>

#include "BlurModel.h"

namespace Blur
{
    class FlameModel : public BlurModel
    {
    public:
        FlameModel()
        {
            blurDirection = -3;
            blurCoefficient = 6;

            randomEngine.seed(std::random_device{}());
        }

        void Animate() final
        {
            if (rightBound <= 0 || lowerBound <= 0)
                return;

            if (iterationCount > 0)
                std::swap(fromBufferNum, toBufferNum);

            for (size_t i = 0, c = buffers[toBufferNum].size(); i < c; i++)
            {
               buffers[toBufferNum][i] = 0;
            }

            const int seedsCount = std::max(1, rightBound / 6);
            const int minWidth = std::max(1, rightBound / 70);
            const int minHeight = std::max(1, lowerBound / 35);

            for (int i = 0; i < seedsCount; i++)
            {
                const int offset = RandInt(0, rightBound - 1);
                const int w = RandInt(0, 4) + minWidth;
                const int h = RandInt(0, 9) + minHeight;

                PutFlameBasement(offset - w / 2, lowerBound - h, w, h);
            }

            SpreadData();

            iterationCount++;
        }

    protected:

        int RandInt(int minValue, int maxValue)
        {
            if (maxValue <= minValue)
                return minValue;

            std::uniform_int_distribution<int> distribution(minValue, maxValue);

            return distribution(randomEngine);
        }

        void PutFlameBasement(int x, int y, int w, int h)
        {
            const int left = std::max(0, x);
            const int right = std::min(rightBound, x + w);
            const int top = std::max(0, y);
            const int bottom = std::min(lowerBound, y + h);

            for (int i = top; i < bottom; i++)
            {
                for (int j = left; j < right; j++)
                {
                    buffers[fromBufferNum][static_cast<size_t>(i) * rightBound + j] = 11;
                }
            }
        }

        std::mt19937    randomEngine;
    };
}
