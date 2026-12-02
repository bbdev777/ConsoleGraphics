#pragma once

#include <vector>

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

            int size =  this->rightBound * this->lowerBound;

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

        static inline void CheckCell(const int* src, int& sum, int& count,
                                     int i, int j, int dy, int dx, int w, int bufferSize)
        {
            int idx = (i + dy) * w + (j + dx);
            if (idx >= 0 && idx < bufferSize)
                sum += src[idx], count++;
        }

        void    SpreadData()
        {
            const int* src = buffers[fromBufferNum].data();
            int* dst = buffers[toBufferNum].data();
            const int w = rightBound;
            const int h = lowerBound;
            const int bufferSize = w * h;

            for (int i = 0; i < h; i++)
            {
                for (int j = 0; j < w; j++)
                {
                    int sum = 0;
                    int count = 0;

                    // Unrolled 3x3 kernel — 9 проверок вместо цикла
                    CheckCell(src, sum, count, i, j, -1, -1, w, bufferSize);
                    CheckCell(src, sum, count, i, j, -1,  0, w, bufferSize);
                    CheckCell(src, sum, count, i, j, -1,  1, w, bufferSize);
                    CheckCell(src, sum, count, i, j,  0, -1, w, bufferSize);
                                          //  center skipped
                    CheckCell(src, sum, count, i, j,  0,  1, w, bufferSize);
                    CheckCell(src, sum, count, i, j,  1, -1, w, bufferSize);
                    CheckCell(src, sum, count, i, j,  1,  0, w, bufferSize);
                    CheckCell(src, sum, count, i, j,  1,  1, w, bufferSize);

                    int divisor = count + blurCoefficient;
                    int result = (sum + divisor / 2) / divisor;

                    int dstIdx = (i + blurDirection) * w + j;
                    if (dstIdx >= 0 && dstIdx < bufferSize)
                        dst[dstIdx] = result;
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
