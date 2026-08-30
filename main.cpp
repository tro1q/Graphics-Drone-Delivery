#include <windows.h>
#include <GL/glut.h>
#include <math.h>

float animTime = 0.0f;
float cloudX = 0.0f;
float rainY = 0.0f;  //rain animation
bool isRaining = false;  // change weather
float floodLevel = -60.0f;
float droneX = -120.0f;     // from left side
float droneY = 75.0f;       // in the sky
float packageDrop = 0.0f;   // fallen boxxoo
bool droneFlying = false;   // Is the drone currently flying?
bool packageDeli = false; // is package in terrese
bool isNight = false;
bool isFlooding = false;
//  Circle
void drawCircle(float cx, float cy, float rad, int seg) {
    int i;
    glBegin(GL_POLYGON);
    for (i = 0; i < seg; i++) {
        float angle = 2.0f * 3.1416f * i / seg;
        glVertex2f(cx + rad * cos(angle), cy + rad * sin(angle));
    }
    glEnd();
}
// SHADOWWWWWW
void drawShadow(float x, float y, float width) {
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

// Ground
void drawGround(float x, float y, float width, float height) {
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

//  River
void drawRiver(float x, float y) {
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

//  Cloud
void drawCloud(float x, float y) {
    if(isRaining){
         glColor3f(0.4f, 0.4f, 0.45f);

    }else
         {glColor3f(1.0f, 1.0f, 1.0f);
    }

  if (isNight) {
        // night cloud
        glColor3f(0.3f, 0.35f, 0.45f);
    } else {
        glColor3f(1.0f, 1.0f, 1.0f);  //Bright cloud
    }

    drawCircle(x, y, 5.0f, 20);
    drawCircle(x + 6.0f, y + 2.0f, 6.5f, 20);
    drawCircle(x + 12.0f, y, 5.0f, 20);
}

//  Grass
void drawGrass(float x, float y) {
    glColor3f(0.25f, 0.5f, 0.15f);
    glBegin(GL_LINES);
        glVertex2f(x, y);
        glVertex2f(x - 1.5f, y + 3.0f);
        glVertex2f(x, y);
        glVertex2f(x, y + 3.5f);
        glVertex2f(x, y);
        glVertex2f(x + 1.5f, y + 3.0f);
    glEnd();
}

// Background mountain
void drawMountain(float width, float height) {
    glBegin(GL_TRIANGLES);
        // LEFT HALF
        glColor3f(0.5f, 0.6f, 0.5f);
        glVertex2f(-width / 2.0f, 0.0f);
        glVertex2f( 0.0f, 0.0f);
        glVertex2f( 0.0f, height);

        // RIGHT HALF
        glColor3f(0.3f, 0.4f, 0.3f);
        glVertex2f( 0.0f, 0.0f);
        glVertex2f( width / 2.0f, 0.0f);
        glVertex2f( 0.0f, height);
    glEnd();
}

//  Small green base for mountian
void drawFoothill(float width, float height) {
    glColor3f(0.25f, 0.6f, 0.15f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-width / 2.0f, 0.0f);
        glVertex2f( width / 2.0f, 0.0f);
        glVertex2f( 0.0f, height);
    glEnd();
}

//  Tree
void drawTree(float x, float y, float scale) {
    glPushMatrix();


    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);


    // Trunk
    glColor3f(0.4f, 0.25f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f, 0.0f);
        glVertex2f( 2.0f, 0.0f);
        glVertex2f( 2.0f, 15.0f);
        glVertex2f(-2.0f, 15.0f);
    glEnd();

    // Leaves
    glColor3f(0.15f, 0.5f, 0.2f);
    glBegin(GL_TRIANGLES);
        // Bottom triangle
        glVertex2f(-8.0f, 10.0f);
        glVertex2f( 8.0f, 10.0f);
        glVertex2f( 0.0f, 25.0f);
        // Middle triangle
        glVertex2f(-7.0f, 18.0f);
        glVertex2f( 7.0f, 18.0f);
        glVertex2f( 0.0f, 32.0f);
        // Top triangle
        glVertex2f(-6.0f, 25.0f);
        glVertex2f( 6.0f, 25.0f);
        glVertex2f( 0.0f, 40.0f);
    glEnd();

    glPopMatrix();
}

//Round Tree
void drawRoundTree(float x, float y, float scale) {
    glPushMatrix();


    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);


    glColor3f(0.40f, 0.25f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(-3.0f, 0.0f);
         glVertex2f( 3.0f, 0.0f);
        glVertex2f( 3.0f, 22.0f);
         glVertex2f(-3.0f, 22.0f);
    glEnd();

    glColor3f(0.20f, 0.60f, 0.25f);
    // Bottom-Left
    glBegin(GL_QUADS);
        glVertex2f(-18.0f, 16.0f);
        glVertex2f(-2.0f, 16.0f);

        glVertex2f(-2.0f, 32.0f);
         glVertex2f(-18.0f, 32.0f);
    glEnd();

    // Bottom-Right
    glBegin(GL_QUADS);
        glVertex2f( 2.0f, 16.0f);
        glVertex2f(18.0f, 16.0f);

        glVertex2f(18.0f, 32.0f);
         glVertex2f( 2.0f, 32.0f);
    glEnd();

    // Center
    glBegin(GL_QUADS);
        glVertex2f(-12.0f, 22.0f);
        glVertex2f(12.0f, 22.0f);

        glVertex2f(12.0f, 40.0f);
        glVertex2f(-12.0f, 40.0f);
    glEnd();

    // Top
    glBegin(GL_TRIANGLES);
        glVertex2f(-8.0f, 40.0f);
        glVertex2f( 8.0f, 40.0f);
        glVertex2f( 0.0f, 48.0f);
    glEnd();

    glPopMatrix();
}

//  TubeWell
void drawTubeWell(float x, float y) {
    glPushMatrix();


    glTranslatef(x, y, 0.0f);

    // Base
    glColor3f(0.6f, 0.6f, 0.6f);
    glBegin(GL_QUADS);
        glVertex2f(-4.0f, 0.0f);
         glVertex2f( 4.0f, 0.0f);

        glVertex2f( 4.0f, 2.0f);
         glVertex2f(-4.0f, 2.0f);
    glEnd();

    // Main Pipe
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(-1.5f, 2.0f);
         glVertex2f( 1.5f, 2.0f);

        glVertex2f( 1.5f, 10.0f);
         glVertex2f(-1.5f, 10.0f);
    glEnd();

    // Handle
    glColor3f(0.1f, 0.1f, 0.1f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(0.0f, 9.0f);
         glVertex2f(-8.0f, 13.0f);
    glEnd();
    glLineWidth(1.0f);


    glBegin(GL_QUADS);
        glVertex2f(1.0f, 6.0f);
         glVertex2f(5.0f, 5.0f);

        glVertex2f(5.0f, 3.0f);
        glVertex2f(1.0f, 4.0f);
    glEnd();

    glPopMatrix();
}


//  Standard House
void drawVillageHouse(float x, float y, float scale) {
    glPushMatrix();


    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);

    // House Base
    glColor3f(0.45f, 0.35f, 0.25f);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f, 0.0f);
         glVertex2f(22.0f, 0.0f);

        glVertex2f(22.0f, 4.0f);
         glVertex2f(-2.0f, 4.0f);
    glEnd();

    // Main Body
    glColor3f(0.85f, 0.75f, 0.6f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 4.0f);
        glVertex2f(20.0f, 4.0f);

        glVertex2f(20.0f, 18.0f);
         glVertex2f(0.0f, 18.0f);
    glEnd();

    // Roof
    glColor3f(0.7f, 0.5f, 0.2f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-3.0f, 18.0f);
        glVertex2f(23.0f, 18.0f);
        glVertex2f(10.0f, 28.0f);
    glEnd();

    // Door
    glColor3f(0.3f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(8.0f, 4.0f);
        glVertex2f(12.0f, 4.0f);

        glVertex2f(12.0f, 12.0f);
        glVertex2f(8.0f, 12.0f);
    glEnd();

    // Window
      glColor3f(0.45f, 0.30f, 0.15f);

    glBegin(GL_QUADS);
        glVertex2f(2.0f, 8.0f);
         glVertex2f(6.0f, 8.0f);

        glVertex2f(6.0f, 12.0f);
         glVertex2f(2.0f, 12.0f);
    glEnd();

    glPopMatrix();
}

//  Toilet
void drawVillage_toilet(float x, float y, float scale) {
    glPushMatrix();


    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);

    // Base
    glColor3f(0.45f, 0.35f, 0.25f);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f, 0.0f);
         glVertex2f(18.0f, 0.0f);

        glVertex2f(18.0f, 4.0f);
         glVertex2f(-2.0f, 4.0f);
    glEnd();

    // Main Body
    glColor3f(0.80f, 0.70f, 0.55f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 4.0f);
         glVertex2f(16.0f, 4.0f);

        glVertex2f(16.0f, 26.0f);
        glVertex2f(0.0f, 26.0f);
    glEnd();

    // Chimney
    glColor3f(0.6f, 0.3f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(10.0f, 26.0f);
        glVertex2f(14.0f, 26.0f);

        glVertex2f(14.0f, 42.0f);
        glVertex2f(10.0f, 42.0f);
    glEnd();

    // Roof
    glColor3f(0.75f, 0.55f, 0.25f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-3.0f, 26.0f);
        glVertex2f(19.0f, 26.0f);
        glVertex2f(8.0f, 36.0f);
    glEnd();

    // Door
    glColor3f(0.3f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(6.0f, 4.0f);
         glVertex2f(10.0f, 4.0f);

        glVertex2f(10.0f, 12.0f);
         glVertex2f(6.0f, 12.0f);
    glEnd();

    glPopMatrix();
}

//  Wide House
void drawVillageHouseF(float x, float y, float scale) {
    glPushMatrix();

    // Move to the (x,y) location and scale it
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);

    // House Base
    glColor3f(0.40f, 0.30f, 0.20f);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f, 0.0f);
        glVertex2f(32.0f, 0.0f);

        glVertex2f(32.0f, 4.0f);
         glVertex2f(-2.0f, 4.0f);
    glEnd();

    // Main House Body
    glColor3f(0.90f, 0.80f, 0.65f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 4.0f);
         glVertex2f(30.0f, 4.0f);

        glVertex2f(30.0f, 18.0f);
        glVertex2f(0.0f, 18.0f);
    glEnd();

    // Roof
    glColor3f(0.65f, 0.45f, 0.15f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-4.0f, 18.0f);
        glVertex2f(34.0f, 18.0f);
        glVertex2f(15.0f, 27.0f);
    glEnd();

    // Door
    glColor3f(0.3f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(13.0f, 4.0f);
         glVertex2f(17.0f, 4.0f);

        glVertex2f(17.0f, 12.0f);
        glVertex2f(13.0f, 12.0f);
    glEnd();

    glPopMatrix();
}

//  Angled House Right
void drawAngledHouseRight(float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);

    glColor3f(0.5f, 0.3f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f, -2.0f);
        glVertex2f(47.0f, -2.0f);

        glVertex2f(47.0f, 0.0f);
         glVertex2f(-2.0f, 0.0f);
    glEnd();

    glColor3f(0.85f, 0.75f, 0.60f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.0f);
        glVertex2f(25.0f, 0.0f);

        glVertex2f(25.0f, 15.0f);
        glVertex2f(0.0f, 15.0f);
    glEnd();

    glColor3f(0.95f, 0.90f, 0.75f);
    glBegin(GL_QUADS);
        glVertex2f(25.0f, 0.0f);
         glVertex2f(45.0f, 0.0f);

        glVertex2f(45.0f, 15.0f);
         glVertex2f(25.0f, 15.0f);
    glEnd();

    glColor3f(0.5f, 0.3f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(9.0f, 0.0f);
         glVertex2f(17.0f, 0.0f);

        glVertex2f(17.0f, 10.0f);
         glVertex2f(9.0f, 10.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(33.0f, 4.0f);
        glVertex2f(40.0f, 4.0f);

        glVertex2f(40.0f, 9.0f);
         glVertex2f(33.0f, 9.0f);
    glEnd();

    glColor3f(0.7f, 0.45f, 0.25f);
    glBegin(GL_QUADS);
        glVertex2f(-5.0f, 15.0f);
        glVertex2f( 20.0f, 15.0f);

        glVertex2f( 35.0f, 28.0f);
         glVertex2f( 10.0f, 28.0f);
    glEnd();

    glBegin(GL_TRIANGLES);
        glVertex2f( 20.0f, 15.0f);
         glVertex2f( 50.0f, 15.0f);
          glVertex2f( 35.0f, 28.0f);
    glEnd();
    glPopMatrix();
}

//  Angled House Left
void drawAngledHouseLeft(float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);

    glColor3f(0.5f, 0.3f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f, -2.0f);
         glVertex2f(47.0f, -2.0f);

        glVertex2f(47.0f, 0.0f);
         glVertex2f(-2.0f, 0.0f);
    glEnd();

    glColor3f(0.95f, 0.90f, 0.75f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.0f);
        glVertex2f(20.0f, 0.0f);

        glVertex2f(20.0f, 15.0f);
        glVertex2f(0.0f, 15.0f);
    glEnd();

    glColor3f(0.85f, 0.75f, 0.60f);
    glBegin(GL_QUADS);
        glVertex2f(20.0f, 0.0f);
        glVertex2f(45.0f, 0.0f);

        glVertex2f(45.0f, 15.0f);
         glVertex2f(20.0f, 15.0f);
    glEnd();

    glColor3f(0.5f, 0.3f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(5.0f, 4.0f);
         glVertex2f(12.0f, 4.0f);

        glVertex2f(12.0f, 9.0f);
        glVertex2f(5.0f, 9.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(28.0f, 0.0f);
         glVertex2f(36.0f, 0.0f);

        glVertex2f(36.0f, 10.0f);
        glVertex2f(28.0f, 10.0f);
    glEnd();

    glColor3f(0.7f, 0.45f, 0.25f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-5.0f, 15.0f);
         glVertex2f( 25.0f, 15.0f);
          glVertex2f( 10.0f, 28.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f( 10.0f, 28.0f);
        glVertex2f( 25.0f, 15.0f);

        glVertex2f( 50.0f, 15.0f);
         glVertex2f( 35.0f, 28.0f);
    glEnd();
    glPopMatrix();
}

// Riverside House
void drawRiversideHouse(float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);

    glColor3f(0.35f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(2.0f, -15.0f);
        glVertex2f(5.0f, -15.0f);

        glVertex2f(5.0f,  0.0f);
        glVertex2f(2.0f,  0.0f);

        glVertex2f(35.0f, -15.0f);
        glVertex2f(38.0f, -15.0f);

        glVertex2f(38.0f,  0.0f);
         glVertex2f(35.0f,  0.0f);
    glEnd();

    glColor3f(0.55f, 0.35f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.0f);
          glVertex2f(40.0f, 0.0f);

        glVertex2f(40.0f, 3.0f);
         glVertex2f(0.0f, 3.0f);
    glEnd();

    glColor3f(0.80f, 0.68f, 0.50f);
    glBegin(GL_QUADS);
        glVertex2f(5.0f, 3.0f);
        glVertex2f(35.0f, 3.0f);

        glVertex2f(35.0f, 20.0f);
        glVertex2f(5.0f, 20.0f);
    glEnd();

    glColor3f(0.35f, 0.2f, 0.10f);
    glBegin(GL_QUADS);
        glVertex2f(12.0f, 3.0f);
         glVertex2f(18.0f, 3.0f);

        glVertex2f(18.0f, 13.0f);
         glVertex2f(12.0f, 13.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(24.0f, 10.0f);
         glVertex2f(30.0f, 10.0f);

        glVertex2f(30.0f, 15.0f);
          glVertex2f(24.0f, 15.0f);
    glEnd();

    glColor3f(0.45f, 0.25f, 0.12f);
    glBegin(GL_TRIANGLES);
        glVertex2f(2.0f, 20.0f);
        glVertex2f(38.0f, 20.0f);
        glVertex2f(20.0f, 33.0f);
    glEnd();
    glPopMatrix();
}

//  Paddy Storage
void drawPaddyStorage(float x, float y, float scale) {
    glPushMatrix();


    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);

    // Legs
    glColor3f(0.3f, 0.2f, 0.1f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(3.0f, 0.0f);
         glVertex2f(3.0f, 6.0f);

        glVertex2f(7.0f, 0.0f);
         glVertex2f(7.0f, 6.0f);

        glVertex2f(12.0f, 0.0f);
         glVertex2f(12.0f, 6.0f);
    glEnd();


    // Main Body
    glColor3f(0.75f, 0.65f, 0.35f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 6.0f);
         glVertex2f(15.0f, 6.0f);

        glVertex2f(15.0f, 20.0f);
         glVertex2f(0.0f, 20.0f);
    glEnd();

    // Roof
    glColor3f(0.65f, 0.45f, 0.2f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-2.0f, 20.0f);
        glVertex2f(17.0f, 20.0f);
        glVertex2f(7.5f, 28.0f); // Peak
    glEnd();

    glPopMatrix();
}


//  drawFlag

void drawFlag(float x, float y, float scale, float waveX, float waveY) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);


    glColor3f(0.6f, 0.6f, 0.6f);
    glBegin(GL_QUADS);
        // Bottom step
        glVertex2f(-12.5f, -4.0f);
        glVertex2f(12.5f, -4.0f);
        glVertex2f(12.5f,  0.0f);
        glVertex2f(-12.5f,  0.0f);
        // Top step
        glVertex2f(-9.5f,  0.0f);
        glVertex2f(9.5f,  0.0f);
        glVertex2f(9.5f,  2.0f);
        glVertex2f(-9.5f,  2.0f);
    glEnd();

    //  3 Poles
    glColor3f(0.8f, 0.8f, 0.8f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
        // Left Pole (Empty)
        glVertex2f(-6.5f, 2.0f); glVertex2f(-6.5f, 25.0f);
        // Right Pole (Empty)
        glVertex2f(6.5f, 2.0f); glVertex2f(6.5f, 25.0f);
        // Center Pole (Taller for the flag!)
        glVertex2f(0.0f, 2.0f); glVertex2f(0.0f, 32.0f);
    glEnd();
    glLineWidth(1.0f); // Reset line thickness

    // 3. The Green Cloth (Shifted up to match the taller pole)
    glColor3f(0.0f, 0.42f, 0.24f);
    glBegin(GL_POLYGON);
        glVertex2f(0.0f, 32.0f);                  // Top-left
        glVertex2f(10.0f + waveX, 30.0f + waveY); // Top-right (WAVING)
        glVertex2f(10.0f + waveX, 24.0f + waveY); // Bottom-right (WAVING)
        glVertex2f(0.0f, 22.0f);                  // Bottom-left
    glEnd();

    // 4. The Red Circle (Shifted up)
    glColor3f(0.86f, 0.08f, 0.24f);
    drawCircle(4.5f + (waveX * 0.3f), 27.0f + (waveY * 0.3f), 2.0f, 30);

    glPopMatrix();
}

//  3-Story School
void drawSchool(float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);

    glColor3f(0.85f, 0.80f, 0.70f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.0f);
         glVertex2f(30.0f, 0.0f);
        glVertex2f(30.0f, 25.0f);
         glVertex2f(0.0f, 25.0f);
    glEnd();

    glColor3f(0.9f, 0.85f, 0.75f);
    glBegin(GL_QUADS);
        glVertex2f(30.0f, 0.0f);
         glVertex2f(85.0f, 0.0f);
        glVertex2f(85.0f, 50.0f);
        glVertex2f(30.0f, 50.0f);
    glEnd();

    glColor3f(0.35f, 0.35f, 0.4f);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f, 25.0f);
         glVertex2f(32.0f, 25.0f);
        glVertex2f(32.0f, 28.0f);
         glVertex2f(-2.0f, 28.0f);
    glEnd();

    glColor3f(0.3f, 0.3f, 0.35f);
    glBegin(GL_QUADS);
        glVertex2f(28.0f, 50.0f);
        glVertex2f(87.0f, 50.0f);
        glVertex2f(87.0f, 53.0f);
        glVertex2f(28.0f, 53.0f);
    glEnd();

    glColor3f(0.85f, 0.8f, 0.7f);
    glBegin(GL_QUADS);
        glVertex2f(32.0f, 53.0f);
        glVertex2f(48.0f, 53.0f);
        glVertex2f(48.0f, 68.0f);
         glVertex2f(32.0f, 68.0f);
    glEnd();

    glColor3f(0.25f, 0.25f, 0.3f);
    glBegin(GL_QUADS);
        glVertex2f(30.0f, 68.0f);
        glVertex2f(50.0f, 68.0f);
        glVertex2f(50.0f, 71.0f);
        glVertex2f(30.0f, 71.0f);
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

//  Fences around the school
void drawFence(float x, float y, float scale, float angle) {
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

        // Base of the post
        glBegin(GL_QUADS);
            glVertex2f(px - 2.0f, 0.0f);  glVertex2f(px + 2.0f, 0.0f);
            glVertex2f(px + 2.0f, 18.0f); glVertex2f(px - 2.0f, 18.0f);
        glEnd();
    }
    glPopMatrix();
}

//  Boat
void drawBoat(float x, float y) {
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

//without roof boat

void drawSimpleBoat(float x, float y) {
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
        glVertex2f(-15.0f, 0.0f);
        glVertex2f(-20.0f, -2.5f);
        glVertex2f(-25.0f, 1.0f);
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

//  Road
void drawRoad() {
    glColor3f(0.55f, 0.45f, 0.35f);
    glBegin(GL_QUAD_STRIP);
        // Start at the river
        glVertex2f(-10.0f, -60.0f);
        glVertex2f( 30.0f, -60.0f);

        // The sharp corner
        glVertex2f(-40.0f, -31.0f);
        glVertex2f(-15.0f, -31.0f);

        // Top right
        glVertex2f( 70.0f,  15.0f);
        glVertex2f( 95.0f,  15.0f);
    glEnd();
}

// Animated Rain Effect
void drawRain() {
    glColor4f(0.7f, 0.8f, 0.9f, 0.4f); // Semi-transparent whitish-blue
    glLineWidth(1.0f);
    glBegin(GL_LINES);


    for (float i = -120.0f; i < 120.0f; i += 6.0f) {

        float offset = (int)i % 12 == 0 ? 0.0f : 10.0f;

        for (float j = -120.0f; j < 120.0f; j += 20.0f) {
            glVertex2f(i, j + rainY + offset);
            glVertex2f(i - 1.5f, j + rainY + offset - 8.0f); // Longer, sharper drops
        }
    }

    glEnd();
}

void drawFlood() {
    if (floodLevel > -60.0f) {
        float highWater = floodLevel;

        float schoolWater = floodLevel;
        if (schoolWater > -5.0f) { schoolWater = -5.0f; }

        glColor4f(0.1f, 0.45f, 0.65f, 0.75f);


        glBegin(GL_QUADS);
            glVertex2f(-100.0f, -100.0f);
            glVertex2f(  20.0f, -100.0f);
            glVertex2f(  20.0f, highWater);
            glVertex2f(-100.0f, highWater);
        glEnd();


        glBegin(GL_QUADS);
            glVertex2f( 85.0f, -100.0f);
            glVertex2f( 100.0f, -100.0f);
            glVertex2f( 100.0f, highWater);
            glVertex2f( 85.0f, highWater);
        glEnd();


        glBegin(GL_QUADS);
            glVertex2f( 20.0f, -100.0f);
            glVertex2f( 85.0f, -100.0f);
            glVertex2f( 85.0f, schoolWater);
            glVertex2f( 20.0f, schoolWater);
        glEnd();


        glColor4f(0.6f, 0.8f, 0.9f, 0.9f);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
            glVertex2f(-100.0f, highWater); glVertex2f( 20.0f, highWater);    // Left
            glVertex2f( 20.0f, schoolWater); glVertex2f( 85.0f, schoolWater); // Front
            glVertex2f( 85.0f, highWater);  glVertex2f( 100.0f, highWater);   // Right
        glEnd();
        glLineWidth(1.0f);
    }
}


void drawFloodBehindSchool() {

    if (floodLevel > -5.0f) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glColor4f(0.1f, 0.45f, 0.65f, 0.75f);
        glBegin(GL_QUADS);
            glVertex2f(17.0f, -5.0f);
            glVertex2f(85.0f, -5.0f);
            glVertex2f(85.0f, floodLevel);
            glVertex2f(17.0f, floodLevel);
        glEnd();

        glDisable(GL_BLEND);
    }
}

//DRONE___________________
void drawDrone(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);


    glColor3f(0.25f, 0.25f, 0.28f);
    glBegin(GL_QUADS);
        glVertex2f(-8.5f, -0.4f);
         glVertex2f(8.5f, -0.4f);
        glVertex2f(8.5f,  0.4f);
         glVertex2f(-8.5f, 0.4f);
    glEnd();


    glColor3f(0.12f, 0.12f, 0.15f);
    glLineWidth(2.5f);
    glBegin(GL_LINES);
        glVertex2f(-8.5f, 0.4f);
         glVertex2f(-8.5f, 1.6f);
        glVertex2f( 8.5f, 0.4f);
         glVertex2f( 8.5f, 1.6f);
    glEnd();
    glLineWidth(1.0f);

    //  Propellers
    glColor3f(0.95f, 0.25f, 0.25f);
    glBegin(GL_QUADS);
        // Left Propeller
        glVertex2f(-12.5f, 1.6f);
         glVertex2f(-4.5f, 1.6f);
        glVertex2f(-4.5f,  2.0f);
         glVertex2f(-12.5f, 2.0f);
        // Right Propeller
        glVertex2f(4.5f, 1.6f);
         glVertex2f(12.5f, 1.6f);
        glVertex2f(12.5f, 2.0f);
         glVertex2f(4.5f, 2.0f);
    glEnd();

    //  Drone Body
    glColor3f(0.18f, 0.18f, 0.22f);
    glBegin(GL_QUADS);
        glVertex2f(-3.0f, -1.4f); glVertex2f(3.0f, -1.4f);
        glVertex2f(3.0f,  1.4f);  glVertex2f(-3.0f, 1.4f);
    glEnd();

    //  LED
    glColor3f(1.0f, 0.1f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(-8.5f, -0.8f);
        glVertex2f(-7.5f, -0.8f);
        glVertex2f(-7.5f, -0.4f);
        glVertex2f(-8.5f, -0.4f);
    glEnd();

    // Right Light
    glColor3f(0.1f, 1.0f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(7.5f, -0.8f);
         glVertex2f(8.5f, -0.8f);
        glVertex2f(8.5f, -0.4f);
        glVertex2f(7.5f, -0.4f);
    glEnd();

    glPopMatrix();
}

// 2. FOOD PACKAGE
void drawFoodPackage(float x, float y) {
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



// Swaps
void drawSunOrMoon() {
    if (!isRaining) {
        if (isNight) {
            // Draw Moon
            glColor3f(0.85f, 0.85f, 0.9f);
            drawCircle(-90.0f, 85.0f, 6.0f, 90);
        } else {
            // Draw Sun
            glColor3f(1.0f, 0.85f, 0.0f);
            drawCircle(-90.0f, 89.0f, 6.5f, 90);
        }
    }
}


void drawNightMode() {
    if (isNight) {
        glColor4f(0.0f, 0.0f, 0.05f, 0.6f);
        glBegin(GL_QUADS);
            glVertex2f(-100.0f, -100.0f);
            glVertex2f( 100.0f, -100.0f);
            glVertex2f( 100.0f,  100.0f);
            glVertex2f(-100.0f,  100.0f);
        glEnd();
    }

}

//Update func

void update(int value) {
    animTime += 0.15f;
    cloudX -= 0.05f;
    if (cloudX < -150.0f) { cloudX = 150.0f; }


    if (isRaining) {
        rainY -= 2.0f;
        if (rainY < -15.0f) { rainY = 0.0f; }
    }


    if (isFlooding) {

        if (floodLevel < 40.0f) {
            floodLevel += 0.1f;
        }
    } else {

        if (floodLevel > -60.0f) {
            floodLevel -= 0.1f;
        }
    }

    // ---------------------


    if (droneFlying) {
        if (droneX < 50.0f && !packageDeli) {
            droneX += 0.8f;
        }

        else if (droneX >= 50.0f && !packageDeli) {


            if (packageDrop > -48.0f) {
                packageDrop -= 0.5f; // Box is falling
            } else {
                packageDeli = true; // Box has landed!
            }

        }
        else if (packageDeli) {
            droneX += 1.0f;
            if (droneX > 150.0f) {
                droneFlying = false;
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(25, update, 0);
}


void display() {

glClearColor(0.48f, 0.75f, 0.94f, 1.0f);



    glClear(GL_COLOR_BUFFER_BIT);


    drawGround(0.0f, 40.0f, 200.0f, 100.0f);
    drawRiver(0.0f, 0.0f);


    drawRoad();
drawTree(40.0f, 10.0f, 0.6f);

//SUN or moon
drawSunOrMoon();





//Tree nehind the cloud
 drawTree(63.0f, 57.0f, 0.3f);

//behind the mountain cloud
  drawCloud(64.0f + cloudX, 70.0f);



  // house behind mountain

  drawVillageHouse(23.4f, 50.0f, 0.2f);


  //behind mountain tree

   drawTree(-90.0f, 60.0f, 0.3f);
   drawTree(-26.0f, 55.0f, 0.3f);
    drawTree(33.0f, 57.0f, 0.3f);

    //mountain-s1
    glPushMatrix();
    glTranslatef(-10.0f, 40.0f, 0.0f);
    drawMountain(50.0f, 40.0f);

    glPopMatrix();

     //mountain-s2
    glPushMatrix();
    glTranslatef(0.0f, 40.0f, 0.0f);
    drawMountain(70.0f, 40.0f);
      drawFoothill(40.0f, 7.0f);
    glPopMatrix();

     //mountain-l3
    glPushMatrix();
    glTranslatef(-40.0f, 40.0f, 0.0f);
    drawMountain(50.0f, 40.0f);
      drawFoothill(40.0f, 7.0f);
    glPopMatrix();

     //mountain-l4
    glPushMatrix();
    glTranslatef(-80.0f, 40.0f, 0.0f);
    drawMountain(50.0f, 40.0f);

    glPopMatrix();

       //mountain-l5
    glPushMatrix();
    glTranslatef(-97.0f, 40.0f, 0.0f);
    drawMountain(40.0f, 30.0f);
    glPopMatrix();


     //mountain-r6
    glPushMatrix();
    glTranslatef(40.0f, 40.0f, 0.0f);
    drawMountain(40.0f, 30.0f);
    drawFoothill(40.0f, 7.0f);

    glPopMatrix();
// house behind the right most hill
     drawVillageHouse(42.4f, 40.0f, 0.3f);

      //mountain-r7
    glPushMatrix();
    glTranslatef(80.0f, 40.0f, 0.0f);
    drawMountain(70.0f, 40.0f);
    drawFoothill(40.0f, 7.0f);
    glPopMatrix();

    // downhill details

  drawShadow(40.0f, 10.0f, 6.0f); //shadow
    //tree-1
    drawTree(90.0f, 6.0f, 0.9f);
    //tree-2
    drawTree(97.0f, 7.6f, 0.6f);

drawGrass(-0.0f, 0.0f);
drawGrass(-10.0f, -30.0f);

     drawGrass(-20.0f, -15.0f);
    drawGrass(10.0f, -5.0f);
    drawGrass(45.0f, -25.0f);
    drawGrass(60.0f, -10.0f);
    drawGrass(-50.0f, 10.0f);
    drawGrass(-25.0f, 25.0f);
    drawGrass(-70.0f, -20.0f);
    drawGrass(50.0f, 15.0f);
    drawGrass(75.0f, -30.0f);
    drawGrass(-35.0f, -35.0f);
      drawGrass(-50.0f, -40.0f);
        drawGrass(-57.0f, -48.0f);
        drawGrass(-66.0f, -50.0f);
        drawGrass(-78.0f, -42.0f);
        drawGrass(-94.0f, -37.0f);
            drawGrass(-94.0f, -10.0f);

// Right side (around school and top fields)
    drawGrass(25.0f, 10.0f);
    drawGrass(35.0f, -5.0f);
    drawGrass(70.0f, 30.0f);
    drawGrass(85.0f, 20.0f);
    drawGrass(95.0f, 5.0f);

    // Right side lower (near the river and right fences)
    drawGrass(35.0f, -45.0f);
    drawGrass(50.0f, -50.0f);
    drawGrass(65.0f, -40.0f);
    drawGrass(85.0f, -48.0f);
    drawGrass(92.0f, -25.0f);

    // Center & Left side (around houses and left trees)
    drawGrass(-30.0f, 5.0f);
    drawGrass(-15.0f, 15.0f);
    drawGrass(-85.0f, -55.0f);
    drawGrass(-75.0f, -28.0f);
    drawGrass(-5.0f, -15.0f);




// Normal Trees on left
drawShadow(-95.0f, 25.0f, 8.0f);//shadow
    drawTree(-95.0f, 25.0f, 0.5f);
   // drawTree(-85.0f, 30.0f, 0.6f);
   // drawTree(-75.0f, 25.0f, 0.5f);
    //drawTree(-65.0f, 30.0f, 0.6f);
    drawShadow(-55.0f, 25.0f, 8.0f);//shadow
    drawTree(-55.0f, 25.0f, 0.5f);

     drawShadow(-45.0f, 30.0f, 7.0f);//shadow
    drawTree(-45.0f, 30.0f, 0.6f); // right of the left ones

    // 4 Round Trees on left
    drawShadow(-90.0f, 32.0f, 8.0f);//shadow
    drawRoundTree(-90.0f, 32.0f, 0.55f);
   // drawRoundTree(-78.0f, 28.0f, 0.55f);
   // drawRoundTree(-66.0f, 32.0f, 0.55f);
   // drawRoundTree(-54.0f, 28.0f, 0.55f);


 // 4 Round Trees on left
   // drawRoundTree(-90.0f, 32.0f, 0.55f);
    drawShadow(-78.0f, 28.0f, 8.0f);//shadow
    drawRoundTree(-78.0f, 28.0f, 0.55f);
     drawShadow(-66.0f, 32.0f, 8.0f);//shadow
    drawRoundTree(-66.0f, 32.0f, 0.55f);
     drawShadow(-54.0f, 28.0f, 8.0f);//shadow
    drawRoundTree(-54.0f, 28.0f, 0.55f);

  drawShadow(-80.0f, 10.0f, 6.0f);//shadow
  drawTree(-80.0f, 10.0f, 1.0f);
  drawRoundTree(-60.0f, 30.0f, 0.5f);

   drawShadow(-70.0f, 30.0f, 10.0f);//shadow
      drawTree(-70.0f, 30.0f, 0.6f);// left middle small one

    //farone paddyStorage
    drawPaddyStorage(-10.0f, 30.0f, 0.3f);

    //leftone paddyStorage
     drawPaddyStorage(-48.0f, -6.0f, 0.7f);

    drawVillage_toilet(-90.0f, -10.0f, 0.6f);
     drawVillage_toilet(-15.0f, 26.0f, 0.3f);

    drawVillageHouseF(-30.0f, -10.0f, 0.8f);

    //Behind the school flood
    drawFloodBehindSchool();
    //School func
    drawSchool(20.0f, -20.0f, 0.75f);



    //Fenches

  // down to river
    drawFence(-10.0f, -33.0f, 0.3f, -34.0f);
    drawFence( 1.2f, -40.5f, 0.3f, -34.0f);
    drawFence( 12.4f, -48.0f, 0.3f, -34.0f);
    drawFence( 20.0f, -53.0f, 0.3f, -34.0f); // Touches the river

    // Curve fence
    drawFence(-10.0f, -33.0f, 0.3f, 25.0f);
    drawFence( 2.2f, -27.3f, 0.3f, 10.0f);

    //  Horizontal Field Fence

    drawFence( 15.5f, -25.0f, 0.3f, 0.0f);
    drawFence( 29.0f, -25.0f, 0.3f, 0.0f);
    drawFence( 42.5f, -25.0f, 0.3f, 0.0f);
    drawFence( 56.0f, -25.0f, 0.3f, 0.0f);
    drawFence( 69.5f, -25.0f, 0.3f, 0.0f); //school end fence
      drawFence( 84.0f, 2.4f, 0.4f, 0.0f); //behind school fence

      //Near(linear to river)
       drawFence( 29.0f, -60.0f, 0.3f, 0.0f);
       drawFence( 42.5f, -60.0f, 0.3f, 0.0f);
        drawFence( 56.0f, -60.0f, 0.3f, 0.0f);
        drawFence( 69.5f, -60.0f, 0.3f, 0.0f);
      drawFence( 84.0f, -60.0f, 0.3f, 0.0f);

        // --- FLAG ANIMATION ---
    float flagWindX = sin(animTime) * 1.2f;
    float flagWindY = cos(animTime) * 0.5f;

    // Draw the flag independently anywhere on the map!
    drawFlag(70.0f, -28.0f, 1.0f, flagWindX, flagWindY);

    drawAngledHouseLeft(-40.0f, 20.0f, 0.5f);
     drawAngledHouseLeft(-10.0f, 20.0f, 0.4f);
//windowHouse
     drawVillageHouse(11.0f, 21.0f, 0.5f);

      drawAngledHouseRight(-4.0f, 5.0f, 0.5f);
      drawRiversideHouse(-40.0f, -56.0f, 0.6f);

    drawBoat(0.0f, -61.0f);
    drawSimpleBoat(-0.3f, -65.0f);

    //Tubewell

    drawTubeWell(-60.0f, -10.0f);
    drawCloud(0.0f+cloudX, 80.0f);
     drawCloud(-60.0f+cloudX, 90.0f);

     //drone
    // ---> DRONE AND PACKAGE LOGIC <---

// ---> DRONE LOGIC IN DISPLAY <---
if (droneFlying || packageDeli) {
        float packageX = droneX;

        if (droneFlying) {
            drawDrone(droneX, droneY);
        }

        if (packageDrop < 0.0f) {
            packageX = 50.0f;
        }

        drawFoodPackage(packageX, droneY + packageDrop);
    }


    // transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


    drawFlood();


    drawNightMode();


    if(isRaining) {
        glColor4f(0.0f, 0.0f, 0.1f, 0.35f);
        glBegin(GL_QUADS);
            glVertex2f(-100.0f, -100.0f);
            glVertex2f( 100.0f, -100.0f);
            glVertex2f( 100.0f,  100.0f);
            glVertex2f(-100.0f,  100.0f);
        glEnd();

        drawRain();
    }


    glDisable(GL_BLEND);


    glutSwapBuffers();
}






void init() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-100.0, 100.0, -100.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


void keyboard(unsigned char key, int x, int y) {

    if (key == 'r' || key == 'R') {
        isRaining = !isRaining;
    }

    else if (key == 'f' || key == 'F') {
        isFlooding = !isFlooding;
    }

    else if (key == 'n' || key == 'N') {
        isNight = true;
    }

    else if (key == 'd' || key == 'D') {
        isNight = false;
    }
}

/
void mouse(int button, int state, int x, int y) {

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {

        droneFlying = true;
        droneX = -120.0f;
        packageDrop = 0.0f;
        packageDeli = false;
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 600);
    glutCreateWindow("Scene 3 ");

    init();

    glutDisplayFunc(display);
glutTimerFunc(25, update, 0);
glutKeyboardFunc(keyboard);
glutMouseFunc(mouse);
    glutMainLoop();
    return 0;
}
