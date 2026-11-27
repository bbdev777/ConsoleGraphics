#pragma once

#include <algorithm>
#include <math.h>
#include <vector>
#include <random>

namespace Blur
{
    class BlurModel
    {
    public:
        BlurModel()
        {
        }

        virtual ~BlurModel()
        {
        }

        virtual void SetBounds(int rightBound, int lowerBound)
        {
            this->rightBound = std::max(0, rightBound);
            this->lowerBound = std::max(0, lowerBound - blurDirection);

            kernel = LoadKernel();

            const size_t size = static_cast<size_t>(this->rightBound) * static_cast<size_t>(this->lowerBound);

            buffers[0].assign(size, 0);
            buffers[1].assign(size, 0);

            fromBufferNum = 0;
            toBufferNum = 1;
            iterationCount = 0;
        }

        const std::vector<int>& GetData() const
        {
            return buffers[toBufferNum];
        }

        virtual void Animate() = 0;
    protected:

        struct KernelItem
        {
            int x = 0;
            int y = 0;
        };

        std::vector<KernelItem>     kernel;

        std::vector<KernelItem>    LoadKernel()
        {
             std::vector<KernelItem> temp = {
                { 1,  1},
                { 0,  1},
                {-1,  1},

                {-1,  0},
                { 0,  0},
                { 1,  0},

                { 1, -1},
                { 0, -1},
                {-1, -1},
            };

            return temp;
        }

        void    SpreadData()
        {
            if (rightBound <= 0 || lowerBound <= 0)
                return;

            for (int i = 0; i < lowerBound; i++)
            {
                const int toRow = i + blurDirection;

                if (toRow < 0 || toRow >= lowerBound)
                    continue;

                for (int j = 0; j < rightBound; j++)
                {
                    double sum = 0.0;
                    double count = 0.0;

                    for (size_t k = 0, c = kernel.size(); k < c; k++)
                    {
                        const int x = j + kernel[k].x;
                        const int y = i + kernel[k].y;

                        if (x < 0 || x >= rightBound || y < 0 || y >= lowerBound)
                            continue;

                        sum += buffers[fromBufferNum][static_cast<size_t>(y) * rightBound + x];
                        count++;
                    }

                    count += blurCoefficient;

                    if (count <= 0.0)
                        continue;

                    const int value = static_cast<int>(round(sum / count));

                    buffers[toBufferNum][static_cast<size_t>(toRow) * rightBound + j] = value;
                }
            }
        }

        int blurDirection = 0;
        int blurCoefficient = 1;

        int iterationCount = 0;
        int rightBound = 0;
        int lowerBound = 0;

        int fromBufferNum = 0;
        int toBufferNum = 1;

        std::vector<int> buffers[2];
    };
}
