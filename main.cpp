#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

// GLOBAL CONTROL FOR SCENE SWITCHING
int currentScene = 2; // Starts at Scene 2, press 'T' to switch to Scene 3

// ==========================================
// SCENE 2 GLOBAL VARIABLES (Scaled to 100x grid)
// ==========================================
int isDay = 1;
float sunX = -75.0f;

float cloudOffset = 0.0f;

float car1X = -75.0f;
float car2X =  5.0f;
float busX  =  42.0f;
float vehicleY = -37.0f;

float carHeight = 5.8f;
float busHeight = 8.5f;

float floodTop = -37.0f;
float floodMin  = -37.0f;
float floodMax  = -10.0f;
float floodRiseSpeed = 0.005f;
int   floodDirection = 1;

int rainOn = 0;
const int dropCount = 500;
float rainX[dropCount];
float rainY[dropCount];
float rainSpeed[dropCount];
float rainLength[dropCount];

#define DRONE_HIDDEN     0
#define DRONE_APPROACH   1
#define DRONE_HOVER      2
#define DRONE_DESCENDING 3
#define DRONE_STOPPED    4
#define DRONE_LANDED     5
#define DRONE_ASCENDING  6
#define DRONE_LEAVING    7
#define DRONE_GONE       8

float droneX = -130.0f;
float droneY =  55.0f;
int   droneState = DRONE_HIDDEN;
int   droneStepTimer = 0;
int   descentRequested = 0;
int   stopRequested     = 0;

float droneStartX = -130.0f;
float droneHoverX  = -30.0f;
float droneHoverY  =  55.0f;
float droneSpeed   =  0.20f;

float rooftopX = 17.0f;
float rooftopY = -2.0f;
float landingY =  2.0f;
float droneScale = 1.0f;
int   droneStepFrames = 3;
float droneStepAmount = 2.0f;

int landPauseTimer  = 0;
int landPauseFrames = 120;

int   packageActive  = 0;
int   packageLanded  = 0;
int   packageDropped = 0;
float packageX = 0.0f;
float packageY = 0.0f;
float packageFallSpeed = 0.18f;

void drawCircleS2(float cx, float cy, float radius, int segments)
{
    glBegin(GL_POLYGON);
    for (int i = 0; i < segments; i++)
    {
        float angle = 2.0f * 3.1415926f * i / segments;
        float x = cx + radius * cos(angle);
        float y = cy + radius * sin(angle);
        glVertex2f(x, y);
    }
    glEnd();
}

void drawSkyS2()
{
    if (isDay)
        glColor3f(0.34f, 0.48f, 0.56f);
    else
        glColor3f(0.035f, 0.045f, 0.09f);

    glBegin(GL_QUADS);
        glVertex2f(-100.0f,  100.0f);
        glVertex2f( 100.0f,  100.0f);
        glVertex2f( 100.0f, -35.0f);
        glVertex2f(-100.0f, -35.0f);
    glEnd();

    if (!isDay)
    {
        glColor3f(0.65f, 0.65f, 0.62f);
        glPointSize(2.0f);
        glBegin(GL_POINTS);
            glVertex2f(-80.0f, 85.0f);
            glVertex2f(-55.0f, 67.0f);
            glVertex2f(-30.0f, 90.0f);
            glVertex2f(-5.0f, 73.0f);
            glVertex2f( 22.0f, 87.0f);
            glVertex2f( 48.0f, 68.0f);
            glVertex2f( 76.0f, 91.0f);
            glVertex2f( 90.0f, 61.0f);
        glEnd();
    }
}

void drawSunMoonS2()
{
    if (isDay)
    {
        glColor3f(0.82f, 0.68f, 0.18f);
        drawCircleS2(sunX, 75.0f, 9.0f, 30);
    }
    else
    {
        glColor3f(0.72f, 0.72f, 0.76f);
        drawCircleS2(sunX, 75.0f, 8.0f, 30);
    }
}

void drawLargeCloudS2(float x, float y)
{
    glColor3f(0.48f, 0.49f, 0.50f);
    drawCircleS2(x,         y,         9.5f, 30);
    drawCircleS2(x + 9.0f,  y + 2.5f, 12.0f, 30);
    drawCircleS2(x + 20.0f, y + 3.5f, 13.5f, 30);
    drawCircleS2(x + 32.0f, y + 1.5f, 11.5f, 30);
    drawCircleS2(x + 42.0f, y,          9.0f, 30);

    glColor3f(0.52f, 0.53f, 0.54f);
    drawCircleS2(x + 7.5f,  y + 7.5f,  8.5f, 30);
    drawCircleS2(x + 18.0f, y + 9.5f, 10.5f, 30);
    drawCircleS2(x + 29.0f, y + 7.5f,  9.0f, 30);

    glColor3f(0.43f, 0.44f, 0.45f);
    drawCircleS2(x + 6.0f,  y - 3.5f,  6.5f, 25);
    drawCircleS2(x + 17.0f, y - 4.5f,  7.5f, 25);
    drawCircleS2(x + 29.0f, y - 3.5f,  7.5f, 25);
    drawCircleS2(x + 39.0f, y - 2.5f,  6.0f, 25);
}

void drawSmallCloudS2(float x, float y, float scale)
{
    glColor3f(0.50f, 0.51f, 0.52f);
    drawCircleS2(x, y, 4.5f * scale, 25);
    drawCircleS2(x + 5.5f * scale, y + 1.5f * scale, 6.5f * scale, 25);
    drawCircleS2(x + 11.5f * scale, y, 4.5f * scale, 25);

    glColor3f(0.54f, 0.55f, 0.56f);
    drawCircleS2(x + 5.5f * scale, y + 4.5f * scale, 4.5f * scale, 25);
}

void drawFloodedAreaS2()
{
    if (isDay)
        glColor3f(0.14f, 0.34f, 0.41f);
    else
        glColor3f(0.05f, 0.13f, 0.18f);

    glBegin(GL_QUADS);
        glVertex2f(-100.0f, floodTop);
        glVertex2f( 100.0f, floodTop);
        glVertex2f( 100.0f, -86.0f);
        glVertex2f(-100.0f, -86.0f);
    glEnd();

    if (isDay)
        glColor3f(0.25f, 0.50f, 0.56f);
    else
        glColor3f(0.10f, 0.23f, 0.28f);

    glBegin(GL_QUADS);
        glVertex2f(-100.0f, floodTop);
        glVertex2f( 100.0f, floodTop);
        glVertex2f( 100.0f, floodTop - 1.0f);
        glVertex2f(-100.0f, floodTop - 1.0f);
    glEnd();
}

void drawBuilding1S2() { float x = -96.0f; float y = -35.0f; glColor3f(0.42f, 0.42f, 0.48f); glBegin(GL_QUADS); glVertex2f(x, y); glVertex2f(x + 10.0f, y); glVertex2f(x + 10.0f, y + 22.0f); glVertex2f(x, y + 22.0f); glEnd(); if (isDay) glColor3f(0.48f, 0.61f, 0.67f); else glColor3f(0.72f, 0.61f, 0.25f); glBegin(GL_QUADS); glVertex2f(x + 2.5f, y + 10.0f); glVertex2f(x + 7.5f, y + 10.0f); glVertex2f(x + 7.5f, y + 16.0f); glVertex2f(x + 2.5f, y + 16.0f); glEnd(); }
void drawBuilding2S2() { float x = -82.0f; float y = -35.0f; glColor3f(0.46f, 0.45f, 0.51f); glBegin(GL_QUADS); glVertex2f(x, y); glVertex2f(x + 11.0f, y); glVertex2f(x + 11.0f, y + 32.0f); glVertex2f(x, y + 32.0f); glEnd(); if (isDay) glColor3f(0.48f, 0.61f, 0.67f); else glColor3f(0.72f, 0.61f, 0.25f); glBegin(GL_QUADS); glVertex2f(x + 2.5f, y + 17.0f); glVertex2f(x + 8.5f, y + 17.0f); glVertex2f(x + 8.5f, y + 24.0f); glVertex2f(x + 2.5f, y + 24.0f); glEnd(); }
void drawBuilding3S2() { float x = -67.0f; float y = -35.0f; glColor3f(0.40f, 0.41f, 0.47f); glBegin(GL_QUADS); glVertex2f(x, y); glVertex2f(x + 9.0f, y); glVertex2f(x + 9.0f, y + 20.0f); glVertex2f(x, y + 20.0f); glEnd(); if (isDay) glColor3f(0.48f, 0.61f, 0.67f); else glColor3f(0.72f, 0.61f, 0.25f); glBegin(GL_QUADS); glVertex2f(x + 2.0f, y + 9.0f); glVertex2f(x + 7.0f, y + 9.0f); glVertex2f(x + 7.0f, y + 15.0f); glVertex2f(x + 2.0f, y + 15.0f); glEnd(); }
void drawBuilding4S2() { float x = -54.0f; float y = -35.0f; glColor3f(0.44f, 0.43f, 0.49f); glBegin(GL_QUADS); glVertex2f(x, y); glVertex2f(x + 10.0f, y); glVertex2f(x + 10.0f, y + 30.0f); glVertex2f(x, y + 30.0f); glEnd(); if (isDay) glColor3f(0.48f, 0.61f, 0.67f); else glColor3f(0.72f, 0.61f, 0.25f); glBegin(GL_QUADS); glVertex2f(x + 2.0f, y + 15.0f); glVertex2f(x + 8.0f, y + 15.0f); glVertex2f(x + 8.0f, y + 22.0f); glVertex2f(x + 2.0f, y + 22.0f); glEnd(); }
void drawMiddleBuildingS2() { glColor3f(0.36f, 0.37f, 0.43f); glBegin(GL_QUADS); glVertex2f(-4.0f, -35.0f); glVertex2f( 38.0f, -35.0f); glVertex2f( 38.0f, -5.0f); glVertex2f(-4.0f, -5.0f); glEnd(); glColor3f(0.22f, 0.23f, 0.27f); glBegin(GL_QUADS); glVertex2f(-6.0f, -5.0f); glVertex2f( 40.0f, -5.0f); glVertex2f( 40.0f, -2.0f); glVertex2f(-6.0f, -2.0f); glEnd(); if (isDay) glColor3f(0.45f, 0.61f, 0.68f); else glColor3f(0.75f, 0.63f, 0.25f); glBegin(GL_QUADS); glVertex2f(2.0f, -26.0f); glVertex2f(10.0f, -26.0f); glVertex2f(10.0f, -11.0f); glVertex2f(2.0f, -11.0f); glEnd(); glBegin(GL_QUADS); glVertex2f(14.0f, -26.0f); glVertex2f(22.0f, -26.0f); glVertex2f(22.0f, -11.0f); glVertex2f(14.0f, -11.0f); glEnd(); glBegin(GL_QUADS); glVertex2f(26.0f, -26.0f); glVertex2f(34.0f, -26.0f); glVertex2f(34.0f, -11.0f); glVertex2f(26.0f, -11.0f); glEnd(); glColor3f(0.18f, 0.13f, 0.10f); glBegin(GL_QUADS); glVertex2f(17.5f, -35.0f); glVertex2f(23.5f, -35.0f); glVertex2f(23.5f, -25.0f); glVertex2f(17.5f, -25.0f); glEnd(); }
void drawBuilding5S2() { float x = 49.0f; float y = -35.0f; glColor3f(0.41f, 0.42f, 0.48f); glBegin(GL_QUADS); glVertex2f(x, y); glVertex2f(x + 9.0f, y); glVertex2f(x + 9.0f, y + 24.0f); glVertex2f(x, y + 24.0f); glEnd(); if (isDay) glColor3f(0.48f, 0.61f, 0.67f); else glColor3f(0.72f, 0.61f, 0.25f); glBegin(GL_QUADS); glVertex2f(x + 2.0f, y + 10.0f); glVertex2f(x + 7.0f, y + 10.0f); glVertex2f(x + 7.0f, y + 16.0f); glVertex2f(x + 2.0f, y + 16.0f); glEnd(); }
void drawBuilding6S2() { float x = 62.0f; float y = -35.0f; glColor3f(0.45f, 0.45f, 0.51f); glBegin(GL_QUADS); glVertex2f(x, y); glVertex2f(x + 11.0f, y); glVertex2f(x + 11.0f, y + 36.0f); glVertex2f(x, y + 36.0f); glEnd(); if (isDay) glColor3f(0.48f, 0.61f, 0.67f); else glColor3f(0.72f, 0.61f, 0.25f); glBegin(GL_QUADS); glVertex2f(x + 2.5f, y + 9.0f); glVertex2f(x + 8.5f, y + 9.0f); glVertex2f(x + 8.5f, y + 16.0f); glVertex2f(x + 2.5f, y + 16.0f); glEnd(); glBegin(GL_QUADS); glVertex2f(x + 2.5f, y + 23.0f); glVertex2f(x + 8.5f, y + 23.0f); glVertex2f(x + 8.5f, y + 30.0f); glVertex2f(x + 2.5f, y + 30.0f); glEnd(); }
void drawBuilding7S2() { float x = 77.0f; float y = -35.0f; glColor3f(0.40f, 0.41f, 0.47f); glBegin(GL_QUADS); glVertex2f(x, y); glVertex2f(x + 8.0f, y); glVertex2f(x + 8.0f, y + 27.0f); glVertex2f(x, y + 27.0f); glEnd(); if (isDay) glColor3f(0.48f, 0.61f, 0.67f); else glColor3f(0.72f, 0.61f, 0.25f); glBegin(GL_QUADS); glVertex2f(x + 1.8f, y + 11.0f); glVertex2f(x + 6.2f, y + 11.0f); glVertex2f(x + 6.2f, y + 17.0f); glVertex2f(x + 1.8f, y + 17.0f); glEnd(); }
void drawBuilding8S2() { float x = 88.0f; float y = -35.0f; glColor3f(0.44f, 0.44f, 0.50f); glBegin(GL_QUADS); glVertex2f(x, y); glVertex2f(x + 8.0f, y); glVertex2f(x + 8.0f, y + 18.0f); glVertex2f(x, y + 18.0f); glEnd(); if (isDay) glColor3f(0.48f, 0.61f, 0.67f); else glColor3f(0.72f, 0.61f, 0.25f); glBegin(GL_QUADS); glVertex2f(x + 1.8f, y + 7.0f); glVertex2f(x + 6.2f, y + 7.0f); glVertex2f(x + 6.2f, y + 13.0f); glVertex2f(x + 1.8f, y + 13.0f); glEnd(); }

void drawCityBuildingsS2()
{
    drawBuilding1S2(); drawBuilding2S2(); drawBuilding3S2(); drawBuilding4S2();
    drawMiddleBuildingS2();
    drawBuilding5S2(); drawBuilding6S2(); drawBuilding7S2(); drawBuilding8S2();
}

void drawTreeS2(float x, float y, float scale)
{
    if (isDay) glColor3f(0.30f, 0.18f, 0.10f); else glColor3f(0.13f, 0.07f, 0.03f);
    glBegin(GL_QUADS);
        glVertex2f(x - 2.0f * scale, y); glVertex2f(x + 2.0f * scale, y);
        glVertex2f(x + 2.0f * scale, y + 15.0f * scale); glVertex2f(x - 2.0f * scale, y + 15.0f * scale);
    glEnd();

    if (isDay) glColor3f(0.10f, 0.34f, 0.13f); else glColor3f(0.03f, 0.16f, 0.06f);
    glBegin(GL_TRIANGLES);
        glVertex2f(x - 8.0f * scale, y + 10.0f * scale); glVertex2f(x + 8.0f * scale, y + 10.0f * scale); glVertex2f(x, y + 25.0f * scale);
        glVertex2f(x - 7.0f * scale, y + 18.0f * scale); glVertex2f(x + 7.0f * scale, y + 18.0f * scale); glVertex2f(x, y + 32.0f * scale);
        glVertex2f(x - 6.0f * scale, y + 25.0f * scale); glVertex2f(x + 6.0f * scale, y + 25.0f * scale); glVertex2f(x, y + 40.0f * scale);
    glEnd();
}

void drawRoundTreeS2(float x, float y, float scale)
{
    glColor3f(0.30f, 0.18f, 0.10f);
    glBegin(GL_QUADS);
        glVertex2f(x - 3.0f * scale, y); glVertex2f(x + 3.0f * scale, y);
        glVertex2f(x + 3.0f * scale, y + 22.0f * scale); glVertex2f(x - 3.0f * scale, y + 22.0f * scale);
    glEnd();

    if (isDay) glColor3f(0.13f, 0.40f, 0.17f); else glColor3f(0.04f, 0.18f, 0.07f);
    glBegin(GL_QUADS);
        glVertex2f(x - 18.0f * scale, y + 16.0f * scale); glVertex2f(x - 2.0f * scale, y + 16.0f * scale);
        glVertex2f(x - 2.0f * scale, y + 32.0f * scale); glVertex2f(x - 18.0f * scale, y + 32.0f * scale);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(x + 2.0f * scale, y + 16.0f * scale); glVertex2f(x + 18.0f * scale, y + 16.0f * scale);
        glVertex2f(x + 18.0f * scale, y + 32.0f * scale); glVertex2f(x + 2.0f * scale, y + 32.0f * scale);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(x - 12.0f * scale, y + 22.0f * scale); glVertex2f(x + 12.0f * scale, y + 22.0f * scale);
        glVertex2f(x + 12.0f * scale, y + 40.0f * scale); glVertex2f(x - 12.0f * scale, y + 40.0f * scale);
    glEnd();
    glBegin(GL_TRIANGLES);
        glVertex2f(x - 8.0f * scale, y + 40.0f * scale); glVertex2f(x + 8.0f * scale, y + 40.0f * scale); glVertex2f(x, y + 48.0f * scale);
    glEnd();
}

void drawLongLampPostS2(float x, float y)
{
    glColor3f(0.15f, 0.15f, 0.17f);
    glBegin(GL_QUADS);
        glVertex2f(x - 0.6f, y); glVertex2f(x + 0.6f, y);
        glVertex2f(x + 0.6f, y + 23.0f); glVertex2f(x - 0.6f, y + 23.0f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(x, y + 21.0f); glVertex2f(x + 4.5f, y + 21.0f);
        glVertex2f(x + 4.5f, y + 22.0f); glVertex2f(x, y + 22.0f);
    glEnd();
    glColor3f(0.25f, 0.25f, 0.28f);
    glBegin(GL_QUADS);
        glVertex2f(x + 3.0f, y + 20.0f); glVertex2f(x + 6.0f, y + 20.0f);
        glVertex2f(x + 6.0f, y + 22.5f); glVertex2f(x + 3.0f, y + 22.5f);
    glEnd();
    if (isDay)
    {
        glColor3f(0.62f, 0.62f, 0.52f);
        drawCircleS2(x + 4.5f, y + 19.5f, 1.2f, 15);
    }
    else
    {
        glColor3f(0.82f, 0.76f, 0.32f);
        drawCircleS2(x + 4.5f, y + 19.5f, 1.8f, 15);
        glColor3f(0.75f, 0.70f, 0.30f);
        glBegin(GL_TRIANGLES);
            glVertex2f(x + 4.5f, y + 19.0f); glVertex2f(x - 2.5f, y); glVertex2f(x + 12.0f, y);
        glEnd();
    }
}

void drawCarS2(float x, float y, float r, float g, float b)
{
    glColor3f(r * 0.75f, g * 0.75f, b * 0.75f);
    glBegin(GL_QUADS);
        glVertex2f(x, y); glVertex2f(x + 15.0f, y);
        glVertex2f(x + 15.0f, y + 2.5f); glVertex2f(x, y + 2.5f);
    glEnd();
    glBegin(GL_POLYGON);
        glVertex2f(x + 2.5f, y + 2.5f); glVertex2f(x + 11.5f, y + 2.5f);
        glVertex2f(x + 9.5f, y + 5.8f); glVertex2f(x + 4.5f, y + 5.8f);
    glEnd();
    glColor3f(0.55f, 0.67f, 0.72f);
    glBegin(GL_QUADS);
        glVertex2f(x + 4.5f, y + 2.8f); glVertex2f(x + 9.5f, y + 2.8f);
        glVertex2f(x + 8.5f, y + 5.2f); glVertex2f(x + 5.2f, y + 5.2f);
    glEnd();
    glColor3f(0.78f, 0.72f, 0.40f);
    drawCircleS2(x + 14.5f, y + 1.2f, 0.5f, 10);
    glColor3f(0.65f, 0.10f, 0.10f);
    drawCircleS2(x + 0.5f, y + 1.2f, 0.5f, 10);
}

void drawBusS2(float x, float y)
{
    glColor3f(0.65f, 0.51f, 0.06f);
    glBegin(GL_QUADS);
        glVertex2f(x, y); glVertex2f(x + 30.0f, y);
        glVertex2f(x + 30.0f, y + 7.5f); glVertex2f(x, y + 7.5f);
    glEnd();
    glColor3f(0.53f, 0.40f, 0.04f);
    glBegin(GL_QUADS);
        glVertex2f(x, y + 7.5f); glVertex2f(x + 30.0f, y + 7.5f);
        glVertex2f(x + 30.0f, y + 8.5f); glVertex2f(x, y + 8.5f);
    glEnd();
    glColor3f(0.48f, 0.64f, 0.70f);
    glBegin(GL_QUADS);
        glVertex2f(x + 22.5f, y + 3.5f); glVertex2f(x + 27.5f, y + 3.5f);
        glVertex2f(x + 26.5f, y + 6.8f); glVertex2f(x + 22.5f, y + 6.8f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(x + 3.5f, y + 3.5f); glVertex2f(x + 8.0f, y + 3.5f);
        glVertex2f(x + 8.0f, y + 6.8f); glVertex2f(x + 3.5f, y + 6.8f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(x + 9.0f, y + 3.5f); glVertex2f(x + 13.5f, y + 3.5f);
        glVertex2f(x + 13.5f, y + 6.8f); glVertex2f(x + 9.0f, y + 6.8f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(x + 14.5f, y + 3.5f); glVertex2f(x + 19.0f, y + 3.5f);
        glVertex2f(x + 19.0f, y + 6.8f); glVertex2f(x + 14.5f, y + 6.8f);
    glEnd();
    glColor3f(0.46f, 0.35f, 0.05f);
    glBegin(GL_QUADS);
        glVertex2f(x + 19.5f, y); glVertex2f(x + 22.5f, y);
        glVertex2f(x + 22.5f, y + 7.0f); glVertex2f(x + 19.5f, y + 7.0f);
    glEnd();
    glColor3f(0.78f, 0.72f, 0.40f);
    drawCircleS2(x + 29.5f, y + 2.5f, 0.6f, 10);
    glColor3f(0.65f, 0.10f, 0.10f);
    drawCircleS2(x + 0.5f, y + 2.5f, 0.6f, 10);
}

void initRainS2()
{
    srand((unsigned int)time(NULL));
    for (int i = 0; i < dropCount; i++)
    {
        rainX[i]      = ((float)(rand() % 2000) / 10.0f) - 100.0f;
        rainY[i]      = ((float)(rand() % 2000) / 10.0f) - 100.0f;
        rainSpeed[i]  = ((float)(rand() % 5 + 5)) * 0.4f;
        rainLength[i] = ((float)(rand() % 10 + 10)) * 0.6f;
    }
}

void drawRainS2()
{
    if (isDay) glColor3f(0.55f, 0.65f, 0.72f); else glColor3f(0.35f, 0.42f, 0.50f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    for (int i = 0; i < dropCount; i++)
    {
        glVertex2f(rainX[i], rainY[i]);
        glVertex2f(rainX[i], rainY[i] - rainLength[i]);
    }
    glEnd();
}

void drawRectS2(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
        glVertex2f(x1, y1); glVertex2f(x2, y1);
        glVertex2f(x2, y2); glVertex2f(x1, y2);
    glEnd();
}

void drawDroneS2(float x, float y)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(droneScale, droneScale, 1.0f);

    glColor3f(0.18f, 0.18f, 0.22f);
    drawRectS2(-3.0f, -1.4f, 3.0f, 1.4f);

    glColor3f(0.25f, 0.25f, 0.28f);
    drawRectS2(-8.5f, -0.4f, 8.5f, 0.4f);

    glColor3f(0.76f, 0.58f, 0.35f);
    drawRectS2(-1.8f, -3.8f, 1.8f, -1.4f);

    glColor3f(0.12f, 0.12f, 0.15f);
    glLineWidth(2.5f);
    glBegin(GL_LINES);
        glVertex2f(-8.5f, 0.4f); glVertex2f(-8.5f, 1.6f);
        glVertex2f(8.5f, 0.4f); glVertex2f(8.5f, 1.6f);
    glEnd();

    glColor3f(0.95f, 0.25f, 0.25f);
    drawRectS2(-12.5f, 1.6f, -4.5f, 2.0f);
    drawRectS2(4.5f, 1.6f, 12.5f, 2.0f);
    glPopMatrix();
}

void initDroneS2()
{
    droneX = droneStartX;
    droneY = droneHoverY;
    droneState = DRONE_HIDDEN;
    droneStepTimer = 0;
    landPauseTimer = 0;
}

void updateDroneS2()
{
    if (droneState == DRONE_HIDDEN)
    {
        if (floodTop >= vehicleY + carHeight && floodTop >= vehicleY + busHeight)
            droneState = DRONE_APPROACH;
    }
    else if (droneState == DRONE_APPROACH)
    {
        droneX += droneSpeed;
        if (droneX >= droneHoverX)
        {
            droneX = droneHoverX;
            droneState = DRONE_HOVER;
        }
    }
    else if (droneState == DRONE_HOVER)
    {
        if (descentRequested)
        {
            descentRequested = 0;
            droneState = DRONE_DESCENDING;
            droneStepTimer = 0;
        }
    }
    else if (droneState == DRONE_DESCENDING)
    {
        if (stopRequested)
        {
            stopRequested = 0;
            droneState = DRONE_STOPPED;
        }
        else
        {
            droneStepTimer++;
            if (droneStepTimer >= droneStepFrames)
            {
                droneStepTimer = 0;
                if (droneX < rooftopX) droneX += droneStepAmount * 0.5f;
                else if (droneX > rooftopX) droneX -= droneStepAmount * 0.5f;

                droneY -= droneStepAmount;
                if (droneY <= landingY)
                {
                    droneY = landingY;
                    droneX = rooftopX;
                    droneState = DRONE_LANDED;
                    landPauseTimer = 0;
                }
            }
        }
    }
    else if (droneState == DRONE_STOPPED)
    {
        if (descentRequested)
        {
            descentRequested = 0;
            droneState = DRONE_DESCENDING;
            droneStepTimer = 0;
        }
    }
    else if (droneState == DRONE_LANDED)
    {
        landPauseTimer++;
        if (landPauseTimer >= landPauseFrames)
        {
            droneStepTimer = 0;
            droneState = DRONE_ASCENDING;
        }
    }
    else if (droneState == DRONE_ASCENDING)
    {
        droneStepTimer++;
        if (droneStepTimer >= droneStepFrames)
        {
            droneStepTimer = 0;
            droneY += droneStepAmount;
            if (droneY >= droneHoverY)
            {
                droneY = droneHoverY;
                droneState = DRONE_LEAVING;
            }
        }
    }
    else if (droneState == DRONE_LEAVING)
    {
        droneX -= droneSpeed * 1.5f;
        if (droneX < -130.0f)
        {
            droneX = droneStartX;
            droneY = droneHoverY;
            droneState = DRONE_HIDDEN;
            droneStepTimer = 0;
            landPauseTimer = 0;
            descentRequested = 0;
            stopRequested = 0;
            packageActive = 0;
            packageLanded = 0;
            packageDropped = 0;
        }
    }
}

void dropPackageS2()
{
    if (droneState != DRONE_DESCENDING && droneState != DRONE_STOPPED && droneState != DRONE_LANDED)
        return;
    if (packageDropped)
        return;

    packageActive = 1;
    packageLanded = 0;
    packageDropped = 1;
    packageX = droneX;
    packageY = droneY - 2.0f;
}

void updatePackageS2()
{
    if (!packageActive || packageLanded)
        return;
    packageY -= packageFallSpeed;
    if (packageY <= rooftopY)
    {
        packageY = rooftopY;
        packageLanded = 1;
    }
}

void drawPackageS2()
{
    if (!packageActive)
        return;
    glColor3f(0.55f, 0.36f, 0.16f);
    drawRectS2(packageX - 1.2f, packageY, packageX + 1.2f, packageY + 2.0f);
}

void displayScene2()
{
    drawSkyS2();
    drawSunMoonS2();
    drawLargeCloudS2(-62.0f + cloudOffset, 70.0f);
    drawSmallCloudS2(-90.0f + cloudOffset, 79.0f, 0.85f);
    drawSmallCloudS2(0.0f + cloudOffset, 86.0f, 0.75f);
    drawSmallCloudS2(55.0f + cloudOffset, 72.0f, 0.90f);
    drawCityBuildingsS2();
    drawTreeS2(-90.0f, -35.0f, 0.65f);
    drawRoundTreeS2(-72.0f, -35.0f, 0.50f);
    drawTreeS2(-48.0f, -35.0f, 0.60f);
    drawRoundTreeS2(50.0f, -35.0f, 0.55f);
    drawTreeS2(70.0f, -35.0f, 0.65f);
    drawRoundTreeS2(90.0f, -35.0f, 0.52f);
    drawLongLampPostS2(-85.0f, -36.0f);
    drawLongLampPostS2(-35.0f, -36.0f);
    drawLongLampPostS2( 20.0f, -36.0f);
    drawLongLampPostS2( 78.0f, -36.0f);
    drawFloodedAreaS2();

    if (floodTop < vehicleY + carHeight)
        drawCarS2(car1X, vehicleY, 0.05f, 0.15f, 0.55f);

    if (floodTop < vehicleY + carHeight)
        drawCarS2(car2X, vehicleY, 0.05f, 0.55f, 0.18f);

    if (floodTop < vehicleY + busHeight)
        drawBusS2(busX, vehicleY);

    if (rainOn)
        drawRainS2();

    if (droneState != DRONE_HIDDEN && droneState != DRONE_GONE)
        drawDroneS2(droneX, droneY);

    drawPackageS2();
}

// ==========================================
// SCENE 3 GLOBAL VARIABLES & FUNCTIONS
// ==========================================
float animTime = 0.0f;
float cloudX3 = 0.0f;
float rainY3 = 0.0f;
bool isRaining3 = false;
float floodLevel3 = -60.0f;
float droneX3 = -120.0f;
float droneY3 = 75.0f;
float packageDrop3 = 0.0f;
bool droneFlying3 = false;
bool packageDeli3 = false;
bool isNight3 = false;
bool isFlooding3 = false;

void drawCircleS3(float cx, float cy, float rad, int seg) {
    int i;
    glBegin(GL_POLYGON);
    for (i = 0; i < seg; i++) {
        float angle = 2.0f * 3.1416f * i / seg;
        glVertex2f(cx + rad * cos(angle), cy + rad * sin(angle));
    }
    glEnd();
}

void drawShadowS3(float x, float y, float width) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glColor3f(0.2f, 0.5f, 0.1f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++) {
        float angle = 2.0f * 3.1416f * i / 20;
        glVertex2f(width * cos(angle), (width / 3.0f) * sin(angle));
    }
    glEnd();
    glPopMatrix();
}

void drawGroundS3(float x, float y, float width, float height) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glColor3f(0.3f, 0.7f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(-width / 2.0f,  0.0f);
        glVertex2f( width / 2.0f,  0.0f);
        glVertex2f( width / 2.0f, -height);
        glVertex2f(-width / 2.0f, -height);
    glEnd();
    glPopMatrix();
}

void drawRiverS3(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glColor3f(0.2f, 0.5f, 0.8f);
    glBegin(GL_QUADS);
        glVertex2f(-100.0f, -60.0f);
        glVertex2f( 100.0f, -60.0f);
        glVertex2f( 100.0f, -100.0f);
        glVertex2f(-100.0f, -100.0f);
    glEnd();
    glPopMatrix();
}

void drawCloudS3(float x, float y) {
    if (isNight3) {
        glColor3f(0.3f, 0.35f, 0.45f);
    } else if (isRaining3) {
        glColor3f(0.4f, 0.4f, 0.45f);
    } else {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    drawCircleS3(x, y, 5.0f, 20);
    drawCircleS3(x + 6.0f, y + 2.0f, 6.5f, 20);
    drawCircleS3(x + 12.0f, y, 5.0f, 20);
}

void drawGrassS3(float x, float y) {
    glColor3f(0.25f, 0.5f, 0.15f);
    glBegin(GL_LINES);
        glVertex2f(x, y); glVertex2f(x - 1.5f, y + 3.0f);
        glVertex2f(x, y); glVertex2f(x, y + 3.5f);
        glVertex2f(x, y); glVertex2f(x + 1.5f, y + 3.0f);
    glEnd();
}

void drawMountainS3(float width, float height) {
    glBegin(GL_TRIANGLES);
        glColor3f(0.5f, 0.6f, 0.5f);
        glVertex2f(-width / 2.0f, 0.0f); glVertex2f(0.0f, 0.0f); glVertex2f(0.0f, height);
        glColor3f(0.3f, 0.4f, 0.3f);
        glVertex2f(0.0f, 0.0f); glVertex2f(width / 2.0f, 0.0f); glVertex2f(0.0f, height);
    glEnd();
}

void drawFoothillS3(float width, float height) {
    glColor3f(0.25f, 0.6f, 0.15f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-width / 2.0f, 0.0f); glVertex2f(width / 2.0f, 0.0f); glVertex2f(0.0f, height);
    glEnd();
}

void drawTreeS3(float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    glColor3f(0.4f, 0.25f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f, 0.0f); glVertex2f(2.0f, 0.0f); glVertex2f(2.0f, 15.0f); glVertex2f(-2.0f, 15.0f);
    glEnd();
    glColor3f(0.15f, 0.5f, 0.2f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-8.0f, 10.0f); glVertex2f(8.0f, 10.0f); glVertex2f(0.0f, 25.0f);
        glVertex2f(-7.0f, 18.0f); glVertex2f(7.0f, 18.0f); glVertex2f(0.0f, 32.0f);
        glVertex2f(-6.0f, 25.0f); glVertex2f(6.0f, 25.0f); glVertex2f(0.0f, 40.0f);
    glEnd();
    glPopMatrix();
}

void drawRoundTreeS3(float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    glColor3f(0.40f, 0.25f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(-3.0f, 0.0f); glVertex2f(3.0f, 0.0f); glVertex2f(3.0f, 22.0f); glVertex2f(-3.0f, 22.0f);
    glEnd();
    glColor3f(0.20f, 0.60f, 0.25f);
    glBegin(GL_QUADS);
        glVertex2f(-18.0f, 16.0f); glVertex2f(-2.0f, 16.0f); glVertex2f(-2.0f, 32.0f); glVertex2f(-18.0f, 32.0f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(2.0f, 16.0f); glVertex2f(18.0f, 16.0f); glVertex2f(18.0f, 32.0f); glVertex2f(2.0f, 32.0f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(-12.0f, 22.0f); glVertex2f(12.0f, 22.0f); glVertex2f(12.0f, 40.0f); glVertex2f(-12.0f, 40.0f);
    glEnd();
    glBegin(GL_TRIANGLES);
        glVertex2f(-8.0f, 40.0f); glVertex2f(8.0f, 40.0f); glVertex2f(0.0f, 48.0f);
    glEnd();
    glPopMatrix();
}

void drawTubeWellS3(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glColor3f(0.6f, 0.6f, 0.6f);
    glBegin(GL_QUADS);
        glVertex2f(-4.0f, 0.0f); glVertex2f(4.0f, 0.0f); glVertex2f(4.0f, 2.0f); glVertex2f(-4.0f, 2.0f);
    glEnd();
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(-1.5f, 2.0f); glVertex2f(1.5f, 2.0f); glVertex2f(1.5f, 10.0f); glVertex2f(-1.5f, 10.0f);
    glEnd();
    glColor3f(0.1f, 0.1f, 0.1f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(0.0f, 9.0f); glVertex2f(-8.0f, 13.0f);
    glEnd();
    glLineWidth(1.0f);
    glBegin(GL_QUADS);
        glVertex2f(1.0f, 6.0f); glVertex2f(5.0f, 5.0f); glVertex2f(5.0f, 3.0f); glVertex2f(1.0f, 4.0f);
    glEnd();
    glPopMatrix();
}

void drawVillageHouseS3(float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    glColor3f(0.45f, 0.35f, 0.25f);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f, 0.0f); glVertex2f(22.0f, 0.0f); glVertex2f(22.0f, 4.0f); glVertex2f(-2.0f, 4.0f);
    glEnd();
    glColor3f(0.85f, 0.75f, 0.6f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 4.0f); glVertex2f(20.0f, 4.0f); glVertex2f(20.0f, 18.0f); glVertex2f(0.0f, 18.0f);
    glEnd();
    glColor3f(0.7f, 0.5f, 0.2f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-3.0f, 18.0f); glVertex2f(23.0f, 18.0f); glVertex2f(10.0f, 28.0f);
    glEnd();
    glColor3f(0.3f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(8.0f, 4.0f); glVertex2f(12.0f, 4.0f); glVertex2f(12.0f, 12.0f); glVertex2f(8.0f, 12.0f);
    glEnd();
    glColor3f(0.45f, 0.30f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(2.0f, 8.0f); glVertex2f(6.0f, 8.0f); glVertex2f(6.0f, 12.0f); glVertex2f(2.0f, 12.0f);
    glEnd();
    glPopMatrix();
}

void drawVillage_toiletS3(float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    glColor3f(0.45f, 0.35f, 0.25f);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f, 0.0f); glVertex2f(18.0f, 0.0f); glVertex2f(18.0f, 4.0f); glVertex2f(-2.0f, 4.0f);
    glEnd();
    glColor3f(0.80f, 0.70f, 0.55f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 4.0f); glVertex2f(16.0f, 4.0f); glVertex2f(16.0f, 26.0f); glVertex2f(0.0f, 26.0f);
    glEnd();
    glColor3f(0.6f, 0.3f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(10.0f, 26.0f); glVertex2f(14.0f, 26.0f); glVertex2f(14.0f, 42.0f); glVertex2f(10.0f, 42.0f);
    glEnd();
    glColor3f(0.75f, 0.55f, 0.25f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-3.0f, 26.0f); glVertex2f(19.0f, 26.0f); glVertex2f(8.0f, 36.0f);
    glEnd();
    glColor3f(0.3f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(6.0f, 4.0f); glVertex2f(10.0f, 4.0f); glVertex2f(10.0f, 12.0f); glVertex2f(6.0f, 12.0f);
    glEnd();
    glPopMatrix();
}

void drawVillageHouseFS3(float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    glColor3f(0.40f, 0.30f, 0.20f);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f, 0.0f); glVertex2f(32.0f, 0.0f); glVertex2f(32.0f, 4.0f); glVertex2f(-2.0f, 4.0f);
    glEnd();
    glColor3f(0.90f, 0.80f, 0.65f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 4.0f); glVertex2f(30.0f, 4.0f); glVertex2f(30.0f, 18.0f); glVertex2f(0.0f, 18.0f);
    glEnd();
    glColor3f(0.65f, 0.45f, 0.15f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-4.0f, 18.0f); glVertex2f(34.0f, 18.0f); glVertex2f(15.0f, 27.0f);
    glEnd();
    glColor3f(0.3f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(13.0f, 4.0f); glVertex2f(17.0f, 4.0f); glVertex2f(17.0f, 12.0f); glVertex2f(13.0f, 12.0f);
    glEnd();
    glPopMatrix();
}

void drawAngledHouseRightS3(float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    glColor3f(0.5f, 0.3f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f, -2.0f); glVertex2f(47.0f, -2.0f); glVertex2f(47.0f, 0.0f); glVertex2f(-2.0f, 0.0f);
    glEnd();
    glColor3f(0.85f, 0.75f, 0.60f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.0f); glVertex2f(25.0f, 0.0f); glVertex2f(25.0f, 15.0f); glVertex2f(0.0f, 15.0f);
    glEnd();
    glColor3f(0.95f, 0.90f, 0.75f);
    glBegin(GL_QUADS);
        glVertex2f(25.0f, 0.0f); glVertex2f(45.0f, 0.0f); glVertex2f(45.0f, 15.0f); glVertex2f(25.0f, 15.0f);
    glEnd();
    glColor3f(0.5f, 0.3f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(9.0f, 0.0f); glVertex2f(17.0f, 0.0f); glVertex2f(17.0f, 10.0f); glVertex2f(9.0f, 10.0f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(33.0f, 4.0f); glVertex2f(40.0f, 4.0f); glVertex2f(40.0f, 9.0f); glVertex2f(33.0f, 9.0f);
    glEnd();
    glColor3f(0.7f, 0.45f, 0.25f);
    glBegin(GL_QUADS);
        glVertex2f(-5.0f, 15.0f); glVertex2f(20.0f, 15.0f); glVertex2f(35.0f, 28.0f); glVertex2f(10.0f, 28.0f);
    glEnd();
    glBegin(GL_TRIANGLES);
        glVertex2f(20.0f, 15.0f); glVertex2f(50.0f, 15.0f); glVertex2f(35.0f, 28.0f);
    glEnd();
    glPopMatrix();
}

void drawAngledHouseLeftS3(float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    glColor3f(0.5f, 0.3f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f, -2.0f); glVertex2f(47.0f, -2.0f); glVertex2f(47.0f, 0.0f); glVertex2f(-2.0f, 0.0f);
    glEnd();
    glColor3f(0.95f, 0.90f, 0.75f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.0f); glVertex2f(20.0f, 0.0f); glVertex2f(20.0f, 15.0f); glVertex2f(0.0f, 15.0f);
    glEnd();
    glColor3f(0.85f, 0.75f, 0.60f);
    glBegin(GL_QUADS);
        glVertex2f(20.0f, 0.0f); glVertex2f(45.0f, 0.0f); glVertex2f(45.0f, 15.0f); glVertex2f(20.0f, 15.0f);
    glEnd();
    glColor3f(0.5f, 0.3f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(5.0f, 4.0f); glVertex2f(12.0f, 4.0f); glVertex2f(12.0f, 9.0f); glVertex2f(5.0f, 9.0f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(28.0f, 0.0f); glVertex2f(36.0f, 0.0f); glVertex2f(36.0f, 10.0f); glVertex2f(28.0f, 10.0f);
    glEnd();
    glColor3f(0.7f, 0.45f, 0.25f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-5.0f, 15.0f); glVertex2f(25.0f, 15.0f); glVertex2f(10.0f, 28.0f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(10.0f, 28.0f); glVertex2f(25.0f, 15.0f); glVertex2f(50.0f, 15.0f); glVertex2f(35.0f, 28.0f);
    glEnd();
    glPopMatrix();
}

void drawRiversideHouseS3(float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    glColor3f(0.35f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(2.0f, -15.0f); glVertex2f(5.0f, -15.0f); glVertex2f(5.0f, 0.0f); glVertex2f(2.0f, 0.0f);
        glVertex2f(35.0f, -15.0f); glVertex2f(38.0f, -15.0f); glVertex2f(38.0f, 0.0f); glVertex2f(35.0f, 0.0f);
    glEnd();
    glColor3f(0.55f, 0.35f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.0f); glVertex2f(40.0f, 0.0f); glVertex2f(40.0f, 3.0f); glVertex2f(0.0f, 3.0f);
    glEnd();
    glColor3f(0.80f, 0.68f, 0.50f);
    glBegin(GL_QUADS);
        glVertex2f(5.0f, 3.0f); glVertex2f(35.0f, 3.0f); glVertex2f(35.0f, 20.0f); glVertex2f(5.0f, 20.0f);
    glEnd();
    glColor3f(0.35f, 0.2f, 0.10f);
    glBegin(GL_QUADS);
        glVertex2f(12.0f, 3.0f); glVertex2f(18.0f, 3.0f); glVertex2f(18.0f, 13.0f); glVertex2f(12.0f, 13.0f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(24.0f, 10.0f); glVertex2f(30.0f, 10.0f); glVertex2f(30.0f, 15.0f); glVertex2f(24.0f, 15.0f);
    glEnd();
    glColor3f(0.45f, 0.25f, 0.12f);
    glBegin(GL_TRIANGLES);
        glVertex2f(2.0f, 20.0f); glVertex2f(38.0f, 20.0f); glVertex2f(20.0f, 33.0f);
    glEnd();
    glPopMatrix();
}

void drawPaddyStorageS3(float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    glColor3f(0.3f, 0.2f, 0.1f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(3.0f, 0.0f); glVertex2f(3.0f, 6.0f);
        glVertex2f(7.0f, 0.0f); glVertex2f(7.0f, 6.0f);
        glVertex2f(12.0f, 0.0f); glVertex2f(12.0f, 6.0f);
    glEnd();
    glColor3f(0.75f, 0.65f, 0.35f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 6.0f); glVertex2f(15.0f, 6.0f); glVertex2f(15.0f, 20.0f); glVertex2f(0.0f, 20.0f);
    glEnd();
    glColor3f(0.65f, 0.45f, 0.2f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-2.0f, 20.0f); glVertex2f(17.0f, 20.0f); glVertex2f(7.5f, 28.0f);
    glEnd();
    glPopMatrix();
}

void drawFlagS3(float x, float y, float scale, float waveX, float waveY) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    glColor3f(0.6f, 0.6f, 0.6f);
    glBegin(GL_QUADS);
        glVertex2f(-12.5f, -4.0f); glVertex2f(12.5f, -4.0f); glVertex2f(12.5f, 0.0f); glVertex2f(-12.5f, 0.0f);
        glVertex2f(-9.5f, 0.0f); glVertex2f(9.5f, 0.0f); glVertex2f(9.5f, 2.0f); glVertex2f(-9.5f, 2.0f);
    glEnd();
    glColor3f(0.8f, 0.8f, 0.8f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
        glVertex2f(-6.5f, 2.0f); glVertex2f(-6.5f, 25.0f);
        glVertex2f(6.5f, 2.0f); glVertex2f(6.5f, 25.0f);
        glVertex2f(0.0f, 2.0f); glVertex2f(0.0f, 32.0f);
    glEnd();
    glLineWidth(1.0f);
    glColor3f(0.0f, 0.42f, 0.24f);
    glBegin(GL_POLYGON);
        glVertex2f(0.0f, 32.0f); glVertex2f(10.0f + waveX, 30.0f + waveY);
        glVertex2f(10.0f + waveX, 24.0f + waveY); glVertex2f(0.0f, 22.0f);
    glEnd();
    glColor3f(0.86f, 0.08f, 0.24f);
    drawCircleS3(4.5f + (waveX * 0.3f), 27.0f + (waveY * 0.3f), 2.0f, 30);
    glPopMatrix();
}

void drawSchoolS3(float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    glColor3f(0.85f, 0.80f, 0.70f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.0f); glVertex2f(30.0f, 0.0f); glVertex2f(30.0f, 25.0f); glVertex2f(0.0f, 25.0f);
    glEnd();
    glColor3f(0.9f, 0.85f, 0.75f);
    glBegin(GL_QUADS);
        glVertex2f(30.0f, 0.0f); glVertex2f(85.0f, 0.0f); glVertex2f(85.0f, 50.0f); glVertex2f(30.0f, 50.0f);
    glEnd();
    glColor3f(0.35f, 0.35f, 0.4f);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f, 25.0f); glVertex2f(32.0f, 25.0f); glVertex2f(32.0f, 28.0f); glVertex2f(-2.0f, 28.0f);
    glEnd();
    glColor3f(0.3f, 0.3f, 0.35f);
    glBegin(GL_QUADS);
        glVertex2f(28.0f, 50.0f); glVertex2f(87.0f, 50.0f); glVertex2f(87.0f, 53.0f); glVertex2f(28.0f, 53.0f);
    glEnd();
    glColor3f(0.85f, 0.8f, 0.7f);
    glBegin(GL_QUADS);
        glVertex2f(32.0f, 53.0f); glVertex2f(48.0f, 53.0f); glVertex2f(48.0f, 68.0f); glVertex2f(32.0f, 68.0f);
    glEnd();
    glColor3f(0.25f, 0.25f, 0.3f);
    glBegin(GL_QUADS);
        glVertex2f(30.0f, 68.0f); glVertex2f(50.0f, 68.0f); glVertex2f(50.0f, 71.0f); glVertex2f(30.0f, 71.0f);
    glEnd();
    glColor3f(0.5f, 0.7f, 0.9f);
    for (int row = 0; row < 2; row++) {
        for (int col = 0; col < 2; col++) {
            float wx = 5.0f + (col * 10.0f);
            float wy = 5.0f + (row * 12.0f);
            glBegin(GL_QUADS);
                glVertex2f(wx, wy); glVertex2f(wx + 6.0f, wy);
                glVertex2f(wx + 6.0f, wy + 8.0f); glVertex2f(wx, wy + 8.0f);
            glEnd();
        }
    }
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 4; col++) {
            float wx = 35.0f + (col * 12.0f);
            float wy = 5.0f + (row * 14.0f);
            glBegin(GL_QUADS);
                glVertex2f(wx, wy); glVertex2f(wx + 7.0f, wy);
                glVertex2f(wx + 7.0f, wy + 9.0f); glVertex2f(wx, wy + 9.0f);
            glEnd();
        }
    }
    glPopMatrix();
}

void drawFenceS3(float x, float y, float scale, float angle) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glRotatef(angle, 0.0f, 0.0f, 1.0f);
    glScalef(scale, scale, 1.0f);
    glColor3f(0.55f, 0.35f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 12.0f);  glVertex2f(45.0f, 12.0f);
        glVertex2f(45.0f, 14.0f); glVertex2f(0.0f, 14.0f);
        glVertex2f(0.0f, 4.0f);  glVertex2f(45.0f, 4.0f);
        glVertex2f(45.0f, 6.0f); glVertex2f(0.0f, 6.0f);
    glEnd();
    float postX[3] = {5.0f, 22.5f, 40.0f};
    for(int i = 0; i < 3; i++) {
        float px = postX[i];
        glBegin(GL_QUADS);
            glVertex2f(px - 2.0f, 0.0f);  glVertex2f(px + 2.0f, 0.0f);
            glVertex2f(px + 2.0f, 18.0f); glVertex2f(px - 2.0f, 18.0f);
        glEnd();
    }
    glPopMatrix();
}

void drawBoatS3(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glColor3f(0.7f, 0.7f, 0.4f);
    glBegin(GL_QUADS);
        glVertex2f(-18.0f, -5.0f); glVertex2f(-16.0f, -5.0f);
        glVertex2f(-16.0f,  10.0f); glVertex2f(-18.0f,  10.0f);
    glEnd();
    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_LINES);
        glVertex2f(-17.0f, 3.0f); glVertex2f(-8.0f, 0.0f);
    glEnd();
    glColor3f(0.5f, 0.3f, 0.1f);
    glBegin(GL_POLYGON);
        glVertex2f(-12.0f, 0.0f);  glVertex2f(12.0f, 0.0f);
        glVertex2f( 7.0f, -4.0f); glVertex2f(-7.0f, -4.0f);
    glEnd();
    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_QUADS);
        glVertex2f(-5.0f, 0.0f);  glVertex2f(5.0f, 0.0f);
        glVertex2f( 5.0f, 7.0f); glVertex2f(-5.0f, 7.0f);
    glEnd();
    glPopMatrix();
}

void drawSimpleBoatS3(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glColor3f(0.25f, 0.15f, 0.05f);
    glBegin(GL_QUADS);
        glVertex2f(-26.0f, -4.0f); glVertex2f(-24.0f, -4.0f);
        glVertex2f(-24.0f,  3.0f); glVertex2f(-26.0f,  3.0f);
    glEnd();
    glColor3f(0.8f, 0.8f, 0.75f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_STRIP);
        glVertex2f(-15.0f, 0.0f); glVertex2f(-20.0f, -2.5f); glVertex2f(-25.0f, 1.0f);
    glEnd();
    glLineWidth(1.0f);
    glColor3f(0.45f, 0.25f, 0.1f);
    glBegin(GL_POLYGON);
        glVertex2f(-15.0f, 0.0f);  glVertex2f(15.0f, 0.0f);
        glVertex2f( 10.0f, -5.0f); glVertex2f(-10.0f, -5.0f);
    glEnd();
    glColor3f(0.2f, 0.1f, 0.05f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(5.0f, 0.0f); glVertex2f(12.0f, 6.0f);
    glEnd();
    glLineWidth(1.0f);
    glPopMatrix();
}

void drawRoadS3() {
    glColor3f(0.55f, 0.45f, 0.35f);
    glBegin(GL_QUAD_STRIP);
        glVertex2f(-10.0f, -60.0f); glVertex2f( 30.0f, -60.0f);
        glVertex2f(-40.0f, -31.0f); glVertex2f(-15.0f, -31.0f);
        glVertex2f( 70.0f,  15.0f); glVertex2f( 95.0f,  15.0f);
    glEnd();
}

void drawRainS3() {
    glColor4f(0.7f, 0.8f, 0.9f, 0.4f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for (float i = -120.0f; i < 120.0f; i += 6.0f) {
        float offset = (int)i % 12 == 0 ? 0.0f : 10.0f;
        for (float j = -120.0f; j < 120.0f; j += 20.0f) {
            glVertex2f(i, j + rainY3 + offset);
            glVertex2f(i - 1.5f, j + rainY3 + offset - 8.0f);
        }
    }
    glEnd();
}

void drawFloodS3() {
    if (floodLevel3 > -60.0f) {
        float highWater = floodLevel3;
        float schoolWater = floodLevel3;
        if (schoolWater > -5.0f) { schoolWater = -5.0f; }

        glColor4f(0.1f, 0.45f, 0.65f, 0.75f);
        glBegin(GL_QUADS);
            glVertex2f(-100.0f, -100.0f); glVertex2f(  20.0f, -100.0f);
            glVertex2f(  20.0f, highWater); glVertex2f(-100.0f, highWater);
        glEnd();
        glBegin(GL_QUADS);
            glVertex2f( 85.0f, -100.0f); glVertex2f( 100.0f, -100.0f);
            glVertex2f( 100.0f, highWater); glVertex2f( 85.0f, highWater);
        glEnd();
        glBegin(GL_QUADS);
            glVertex2f( 20.0f, -100.0f); glVertex2f( 85.0f, -100.0f);
            glVertex2f( 85.0f, schoolWater); glVertex2f( 20.0f, schoolWater);
        glEnd();
        glColor4f(0.6f, 0.8f, 0.9f, 0.9f);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
            glVertex2f(-100.0f, highWater); glVertex2f( 20.0f, highWater);
            glVertex2f( 20.0f, schoolWater); glVertex2f( 85.0f, schoolWater);
            glVertex2f( 85.0f, highWater);  glVertex2f( 100.0f, highWater);
        glEnd();
        glLineWidth(1.0f);
    }
}

void drawFloodBehindSchoolS3() {
    if (floodLevel3 > -5.0f) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.1f, 0.45f, 0.65f, 0.75f);
        glBegin(GL_QUADS);
            glVertex2f(17.0f, -5.0f); glVertex2f(85.0f, -5.0f);
            glVertex2f(85.0f, floodLevel3); glVertex2f(17.0f, floodLevel3);
        glEnd();
        glDisable(GL_BLEND);
    }
}

void drawDroneS3(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glColor3f(0.25f, 0.25f, 0.28f);
    glBegin(GL_QUADS);
        glVertex2f(-8.5f, -0.4f); glVertex2f(8.5f, -0.4f);
        glVertex2f(8.5f,  0.4f);  glVertex2f(-8.5f, 0.4f);
    glEnd();
    glColor3f(0.12f, 0.12f, 0.15f);
    glLineWidth(2.5f);
    glBegin(GL_LINES);
        glVertex2f(-8.5f, 0.4f); glVertex2f(-8.5f, 1.6f);
        glVertex2f( 8.5f, 0.4f); glVertex2f( 8.5f, 1.6f);
    glEnd();
    glLineWidth(1.0f);
    glColor3f(0.95f, 0.25f, 0.25f);
    glBegin(GL_QUADS);
        glVertex2f(-12.5f, 1.6f); glVertex2f(-4.5f, 1.6f);
        glVertex2f(-4.5f,  2.0f); glVertex2f(-12.5f, 2.0f);
        glVertex2f(4.5f, 1.6f);   glVertex2f(12.5f, 1.6f);
        glVertex2f(12.5f, 2.0f);  glVertex2f(4.5f, 2.0f);
    glEnd();
    glColor3f(0.18f, 0.18f, 0.22f);
    glBegin(GL_QUADS);
        glVertex2f(-3.0f, -1.4f); glVertex2f(3.0f, -1.4f);
        glVertex2f(3.0f,  1.4f);  glVertex2f(-3.0f, 1.4f);
    glEnd();
    glColor3f(1.0f, 0.1f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(-8.5f, -0.8f); glVertex2f(-7.5f, -0.8f);
        glVertex2f(-7.5f, -0.4f); glVertex2f(-8.5f, -0.4f);
    glEnd();
    glColor3f(0.1f, 1.0f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(7.5f, -0.8f); glVertex2f(8.5f, -0.8f);
        glVertex2f(8.5f, -0.4f); glVertex2f(7.5f, -0.4f);
    glEnd();
    glPopMatrix();
}

void drawFoodPackageS3(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glColor3f(0.76f, 0.58f, 0.35f);
    glBegin(GL_QUADS);
        glVertex2f(-2.5f, -4.9f); glVertex2f( 2.5f, -4.9f);
        glVertex2f( 2.5f, -1.4f); glVertex2f(-2.5f, -1.4f);
    glEnd();
    glColor3f(0.8f, 0.1f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(-0.5f, -4.3f); glVertex2f( 0.5f, -4.3f);
        glVertex2f( 0.5f, -1.9f); glVertex2f(-0.5f, -1.9f);
        glVertex2f(-1.7f, -3.6f); glVertex2f( 1.7f, -3.6f);
        glVertex2f( 1.7f, -2.6f); glVertex2f(-1.7f, -2.6f);
    glEnd();
    glPopMatrix();
}

void drawSunOrMoonS3() {
    if (!isRaining3) {
        if (isNight3) {
            glColor3f(0.85f, 0.85f, 0.9f);
            drawCircleS3(-90.0f, 85.0f, 6.0f, 90);
        } else {
            glColor3f(1.0f, 0.85f, 0.0f);
            drawCircleS3(-90.0f, 89.0f, 6.5f, 90);
        }
    }
}

void drawNightModeS3() {
    if (isNight3) {
        glColor4f(0.0f, 0.0f, 0.05f, 0.6f);
        glBegin(GL_QUADS);
            glVertex2f(-100.0f, -100.0f); glVertex2f( 100.0f, -100.0f);
            glVertex2f( 100.0f,  100.0f); glVertex2f(-100.0f,  100.0f);
        glEnd();
    }
}

void displayScene3() {
    glClearColor(0.48f, 0.75f, 0.94f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    drawGroundS3(0.0f, 40.0f, 200.0f, 100.0f);
    drawRiverS3(0.0f, 0.0f);
    drawRoadS3();
    drawTreeS3(40.0f, 10.0f, 0.6f);
    drawSunOrMoonS3();
    drawTreeS3(63.0f, 57.0f, 0.3f);
    drawCloudS3(64.0f + cloudX3, 70.0f);
    drawVillageHouseS3(23.4f, 50.0f, 0.2f);
    drawTreeS3(-90.0f, 60.0f, 0.3f);
    drawTreeS3(-26.0f, 55.0f, 0.3f);
    drawTreeS3(33.0f, 57.0f, 0.3f);

    glPushMatrix(); glTranslatef(-10.0f, 40.0f, 0.0f); drawMountainS3(50.0f, 40.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, 40.0f, 0.0f); drawMountainS3(70.0f, 40.0f); drawFoothillS3(40.0f, 7.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(-40.0f, 40.0f, 0.0f); drawMountainS3(50.0f, 40.0f); drawFoothillS3(40.0f, 7.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(-80.0f, 40.0f, 0.0f); drawMountainS3(50.0f, 40.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(-97.0f, 40.0f, 0.0f); drawMountainS3(40.0f, 30.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(40.0f, 40.0f, 0.0f); drawMountainS3(40.0f, 30.0f); drawFoothillS3(40.0f, 7.0f); glPopMatrix();

    drawVillageHouseS3(42.4f, 40.0f, 0.3f);

    glPushMatrix(); glTranslatef(80.0f, 40.0f, 0.0f); drawMountainS3(70.0f, 40.0f); drawFoothillS3(40.0f, 7.0f); glPopMatrix();

    drawShadowS3(40.0f, 10.0f, 6.0f);
    drawTreeS3(90.0f, 6.0f, 0.9f);
    drawTreeS3(97.0f, 7.6f, 0.6f);

    drawGrassS3(-0.0f, 0.0f); drawGrassS3(-10.0f, -30.0f); drawGrassS3(-20.0f, -15.0f);
    drawGrassS3(10.0f, -5.0f); drawGrassS3(45.0f, -25.0f); drawGrassS3(60.0f, -10.0f);
    drawGrassS3(-50.0f, 10.0f); drawGrassS3(-25.0f, 25.0f); drawGrassS3(-70.0f, -20.0f);
    drawGrassS3(50.0f, 15.0f); drawGrassS3(75.0f, -30.0f); drawGrassS3(-35.0f, -35.0f);
    drawGrassS3(-50.0f, -40.0f); drawGrassS3(-57.0f, -48.0f); drawGrassS3(-66.0f, -50.0f);
    drawGrassS3(-78.0f, -42.0f); drawGrassS3(-94.0f, -37.0f); drawGrassS3(-94.0f, -10.0f);

    drawGrassS3(25.0f, 10.0f); drawGrassS3(35.0f, -5.0f); drawGrassS3(70.0f, 30.0f);
    drawGrassS3(85.0f, 20.0f); drawGrassS3(95.0f, 5.0f);

    drawGrassS3(35.0f, -45.0f); drawGrassS3(50.0f, -50.0f); drawGrassS3(65.0f, -40.0f);
    drawGrassS3(85.0f, -48.0f); drawGrassS3(92.0f, -25.0f);

    drawGrassS3(-30.0f, 5.0f); drawGrassS3(-15.0f, 15.0f); drawGrassS3(-85.0f, -55.0f);
    drawGrassS3(-75.0f, -28.0f); drawGrassS3(-5.0f, -15.0f);

    drawShadowS3(-95.0f, 25.0f, 8.0f); drawTreeS3(-95.0f, 25.0f, 0.5f);
    drawShadowS3(-55.0f, 25.0f, 8.0f); drawTreeS3(-55.0f, 25.0f, 0.5f);
    drawShadowS3(-45.0f, 30.0f, 7.0f); drawTreeS3(-45.0f, 30.0f, 0.6f);

    drawShadowS3(-90.0f, 32.0f, 8.0f); drawRoundTreeS3(-90.0f, 32.0f, 0.55f);
    drawShadowS3(-78.0f, 28.0f, 8.0f); drawRoundTreeS3(-78.0f, 28.0f, 0.55f);
    drawShadowS3(-66.0f, 32.0f, 8.0f); drawRoundTreeS3(-66.0f, 32.0f, 0.55f);
    drawShadowS3(-54.0f, 28.0f, 8.0f); drawRoundTreeS3(-54.0f, 28.0f, 0.55f);

    drawShadowS3(-80.0f, 10.0f, 6.0f); drawTreeS3(-80.0f, 10.0f, 1.0f);
    drawRoundTreeS3(-60.0f, 30.0f, 0.5f);
    drawShadowS3(-70.0f, 30.0f, 10.0f); drawTreeS3(-70.0f, 30.0f, 0.6f);

    drawPaddyStorageS3(-10.0f, 30.0f, 0.3f);
    drawPaddyStorageS3(-48.0f, -6.0f, 0.7f);

    drawVillage_toiletS3(-90.0f, -10.0f, 0.6f);
    drawVillage_toiletS3(-15.0f, 26.0f, 0.3f);

    drawVillageHouseFS3(-30.0f, -10.0f, 0.8f);

    drawFloodBehindSchoolS3();
    drawSchoolS3(20.0f, -20.0f, 0.75f);

    drawFenceS3(-10.0f, -33.0f, 0.3f, -34.0f);
    drawFenceS3( 1.2f, -40.5f, 0.3f, -34.0f);
    drawFenceS3( 12.4f, -48.0f, 0.3f, -34.0f);
    drawFenceS3( 20.0f, -53.0f, 0.3f, -34.0f);

    drawFenceS3(-10.0f, -33.0f, 0.3f, 25.0f);
    drawFenceS3( 2.2f, -27.3f, 0.3f, 10.0f);

    drawFenceS3( 15.5f, -25.0f, 0.3f, 0.0f);
    drawFenceS3( 29.0f, -25.0f, 0.3f, 0.0f);
    drawFenceS3( 42.5f, -25.0f, 0.3f, 0.0f);
    drawFenceS3( 56.0f, -25.0f, 0.3f, 0.0f);
    drawFenceS3( 69.5f, -25.0f, 0.3f, 0.0f);
    drawFenceS3( 84.0f,  2.4f, 0.4f, 0.0f);

    drawFenceS3( 29.0f, -60.0f, 0.3f, 0.0f);
    drawFenceS3( 42.5f, -60.0f, 0.3f, 0.0f);
    drawFenceS3( 56.0f, -60.0f, 0.3f, 0.0f);
    drawFenceS3( 69.5f, -60.0f, 0.3f, 0.0f);
    drawFenceS3( 84.0f, -60.0f, 0.3f, 0.0f);

    float flagWindX = sin(animTime) * 1.2f;
    float flagWindY = cos(animTime) * 0.5f;

    drawFlagS3(70.0f, -28.0f, 1.0f, flagWindX, flagWindY);

    drawAngledHouseLeftS3(-40.0f, 20.0f, 0.5f);
    drawAngledHouseLeftS3(-10.0f, 20.0f, 0.4f);
    drawVillageHouseS3(11.0f, 21.0f, 0.5f);

    drawAngledHouseRightS3(-4.0f, 5.0f, 0.5f);
    drawRiversideHouseS3(-40.0f, -56.0f, 0.6f);

    drawBoatS3(0.0f, -61.0f);
    drawSimpleBoatS3(-0.3f, -65.0f);

    drawTubeWellS3(-60.0f, -10.0f);
    drawCloudS3(0.0f + cloudX3, 80.0f);
    drawCloudS3(-60.0f + cloudX3, 90.0f);

    if (droneFlying3 || packageDeli3) {
        float packageX3 = droneX3;
        if (droneFlying3) {
            drawDroneS3(droneX3, droneY3);
        }
        if (packageDrop3 < 0.0f) {
            packageX3 = 50.0f;
        }
        drawFoodPackageS3(packageX3, droneY3 + packageDrop3);
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    drawFloodS3();
    drawNightModeS3();

    if (isRaining3) {
        glColor4f(0.0f, 0.0f, 0.1f, 0.35f);
        glBegin(GL_QUADS);
            glVertex2f(-100.0f, -100.0f); glVertex2f( 100.0f, -100.0f);
            glVertex2f( 100.0f,  100.0f); glVertex2f(-100.0f,  100.0f);
        glEnd();
        drawRainS3();
    }
    glDisable(GL_BLEND);
}

// ==========================================
// CORE GLUT MANAGEMENT FUNCTIONS
// ==========================================
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    if (currentScene == 2)
    {
        displayScene2();
    }
    else if (currentScene == 3)
    {
        displayScene3();
    }

    glutSwapBuffers();
}

void update(int value)
{
    if (currentScene == 2)
    {
        cloudOffset += 0.05f;
        if (cloudOffset > 200.0f)
            cloudOffset = -100.0f;

        if (floodDirection == 1 && floodTop < floodMax)
            floodTop += floodRiseSpeed * 100.0f;
        else if (floodDirection == -1 && floodTop > floodMin)
            floodTop -= floodRiseSpeed * 100.0f;

        if (rainOn)
        {
            for (int i = 0; i < dropCount; i++)
            {
                rainY[i] -= rainSpeed[i];
                if (rainY[i] < -100.0f)
                {
                    rainY[i] = 100.0f + ((float)(rand() % 2000) / 100.0f);
                    rainX[i] = ((float)(rand() % 2000) / 10.0f) - 100.0f;
                    rainSpeed[i] = ((float)(rand() % 5 + 5)) * 0.4f;
                }
            }
        }
        updateDroneS2();
        updatePackageS2();
    }
    else if (currentScene == 3)
    {
        animTime += 0.15f;
        cloudX3 -= 0.05f;
        if (cloudX3 < -150.0f) { cloudX3 = 150.0f; }

        if (isRaining3) {
            rainY3 -= 2.0f;
            if (rainY3 < -15.0f) { rainY3 = 0.0f; }
        }

        if (isFlooding3) {
            if (floodLevel3 < 40.0f) {
                floodLevel3 += 0.1f;
            }
        } else {
            if (floodLevel3 > -60.0f) {
                floodLevel3 -= 0.1f;
            }
        }

        if (droneFlying3) {
            if (droneX3 < 50.0f && !packageDeli3) {
                droneX3 += 0.8f;
            } else if (droneX3 >= 50.0f && !packageDeli3) {
                if (packageDrop3 > -48.0f) {
                    packageDrop3 -= 0.5f;
                } else {
                    packageDeli3 = true;
                }
            } else if (packageDeli3) {
                droneX3 += 1.0f;
                if (droneX3 > 150.0f) {
                    droneFlying3 = false;
                }
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 't':
        case 'T':
            if (currentScene == 2) currentScene = 3;
            else currentScene = 2;
            break;

        case 'd':
        case 'D':
            if (currentScene == 2) isDay = 1;
            else if (currentScene == 3) isNight3 = false;
            break;

        case 'n':
        case 'N':
            if (currentScene == 2) isDay = 0;
            else if (currentScene == 3) isNight3 = true;
            break;

        case 'p':
        case 'P':
            if (currentScene == 2) dropPackageS2();
            break;

        case 'w':
        case 'W':
            if (currentScene == 2)
            {
                if (floodDirection == 0) floodDirection = 1;
                else floodDirection = -floodDirection;
            }
            break;

        case 'r':
        case 'R':
            if (currentScene == 2) rainOn = !rainOn;
            else if (currentScene == 3) isRaining3 = !isRaining3;
            break;

        case 'f':
        case 'F':
            if (currentScene == 3) isFlooding3 = !isFlooding3;
            break;
    }

    glutPostRedisplay();
}

void mouseFunc(int button, int state, int x, int y)
{
    if (state != GLUT_DOWN)
        return;

    if (currentScene == 2)
    {
        if (button == GLUT_LEFT_BUTTON)
        {
            if (droneState == DRONE_HOVER || droneState == DRONE_STOPPED)
                descentRequested = 1;
        }
        else if (button == GLUT_RIGHT_BUTTON)
        {
            if (droneState == DRONE_DESCENDING)
                stopRequested = 1;
        }
    }
    else if (currentScene == 3)
    {
        if (button == GLUT_LEFT_BUTTON)
        {
            droneFlying3 = true;
            droneX3 = -120.0f;
            packageDrop3 = 0.0f;
            packageDeli3 = false;
        }
    }

    glutPostRedisplay();
}

void init()
{
    glClearColor(0.8f, 0.8f, 0.8f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Unified 100-unit coordinate system for both scenes!
    gluOrtho2D(-100.0, 100.0, -100.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 600);
    glutCreateWindow("Merged Scenes - Flooded City & Village Simulation");

    init();
    initRainS2();
    initDroneS2();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouseFunc);
    glutTimerFunc(16, update, 0);
    glutMainLoop();

    return 0;
}
