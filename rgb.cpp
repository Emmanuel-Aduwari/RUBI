#include <signal.h>
#include <stdio.h>
#include <string>
#include "libpixyusb2.h"

Pixy2        pixy;
static bool  run_flag = true;

void handle_SIGINT(int unused)
{
    run_flag = false;
}

// RGB → cube color classification
char classifyColor(uint8_t r, uint8_t g, uint8_t b)
{
    if (r>180 && g>180 && b>180) return 'W'; // White
    if (r>150 && g<120 && b<120) return 'R'; // Red
    if (r<120 && g>150 && b<120) return 'G'; // Green
    if (r<120 && g<120 && b>150) return 'B'; // Blue
    if (r>180 && g>150 && b<100)  return 'Y'; // Yellow
    if (r>180 && g>120 && b<50)  return 'O'; // Orange
    return '?';
}

// Hardcoded tile coordinates (x,y) for 3 faces, excluding centers
struct Tile { uint16_t x; uint16_t y; };

Tile face1[8] = {
    {98,41}, {131,33}, {173,30},
    {116,52},          {195,38},
    {147,70}, {187,60}, {221,53}
};

Tile face2[8] = {
    {200,50}, {250,50}, {300,50},
    {200,100},          {300,100},
    {200,150}, {250,150}, {300,150}
};

Tile face3[8] = {
    {50,200}, {100,200}, {150,200},
    {50,250},          {150,250},
    {50,300}, {100,300}, {150,300}
};

// Helper function: average a small 3x3 region around a tile
void getAverageRGB(Tile tile, uint8_t &avgR, uint8_t &avgG, uint8_t &avgB)
{
    int sumR=0, sumG=0, sumB=0;
    int count=0;
    for(int dx=-1; dx<=1; dx++)
    {
        for(int dy=-1; dy<=1; dy++)
        {
            uint8_t r,g,b;
            pixy.video.getRGB(tile.x+dx, tile.y+dy, &r,&g,&b);
            sumR += r; sumG += g; sumB += b;
            count++;
        }
    }
    avgR = sumR / count;
    avgG = sumG / count;
    avgB = sumB / count;
}

int main()
{
    int  Result;
    uint8_t r, g, b;

    signal (SIGINT, handle_SIGINT);

    printf ("=============================================================\n");
    printf ("= PIXY2 Get RGB values demo (24 tiles, 3 faces, no centers) =\n");
    printf ("=============================================================\n");

    printf ("Connecting to Pixy2...");

    // Initialize Pixy2 Connection
    Result = pixy.init();
    if (Result < 0)
    {
        printf ("Error\n");
        printf ("pixy.init() returned %d\n", Result);
        return Result;
    }
    printf ("Success\n");

    // Get Pixy2 Version information
    Result = pixy.getVersion();
    if (Result < 0)
    {
        printf ("pixy.getVersion() returned %d\n", Result);
        return Result;
    }
    pixy.version->print();

    while(run_flag)
    {
        std::string cubeStr = "";

        // Loop over all faces
        Tile* faces[3] = {face1, face2, face3};
        for(int f=0; f<3; f++)
        {
            for(int i=0; i<8; i++)
            {
                getAverageRGB(faces[f][i], r, g, b);

                // Log raw RGB for debugging/calibration
                printf("Face %d Tile %d raw RGB: %d,%d,%d\n", f+1, i+1, r,g,b);

                cubeStr += classifyColor(r,g,b);
            }
        }

        printf("Cube tiles (24, no centers): %s\n", cubeStr.c_str());
    }

    printf ("PIXY2 RGB Demo Exit\n");
}

