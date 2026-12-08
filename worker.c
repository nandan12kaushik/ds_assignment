#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define N 4
#define BLOCK 2

int main(int argc, char *argv[])
{
    if (argc < 3)
        return 1;

    int worker = atoi(argv[1]);

    HANDLE hMap = OpenFileMappingA(
        FILE_MAP_ALL_ACCESS,
        FALSE,
        argv[2]
    );

    if (!hMap)
        return 1;

    int (*data)[N] = MapViewOfFile(
        hMap,
        FILE_MAP_ALL_ACCESS,
        0, 0, 0
    );

    if (!data)
    {
        CloseHandle(hMap);
        return 1;
    }

    int (*A)[N] = data;
    int (*B)[N] = data + N;
    int (*C)[N] = data + 2 * N;

    // Determine assigned quadrant
    int startRow = (worker / 2) * BLOCK;
    int startCol = (worker % 2) * BLOCK;

    printf("Worker %d (PID: %lu) calculating quadrant\n",
           worker + 1, GetCurrentProcessId());

    // Calculate assigned block
    for (int i = startRow; i < startRow + BLOCK; i++)
    {
        for (int j = startCol; j < startCol + BLOCK; j++)
        {
            C[i][j] = 0;

            for (int k = 0; k < N; k++)
            {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    UnmapViewOfFile(data);
    CloseHandle(hMap);

    return 0;
}