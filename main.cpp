#include <GL/glut.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
// Window size
#define WIDTH 100
#define HEIGHT 80

#include <cmath>
#include <ctime>
#include <cstdlib>
#include <algorithm>
//for sound
#include <windows.h>
#include <mmsystem.h>
//#pragma comment(lib, "winmm.lib")




// ---- Fractal Tree Function ----
int treeMode = 0;
// 0 = fruits, 1 = plain leaves, 2 = flowers

void drawLeaf(float x, float y) {
    // filled green
    glColor3f(0, 0.8f, 0);
    glPushMatrix();
    glTranslatef(x, y, 0);
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= 30; ++i) {
        float theta = 2.0f * M_PI * i / 30.0f;
        glVertex2f(2 * cos(theta), 1 * sin(theta));
    }
    glEnd();
    glPopMatrix();

    // outline dark green
    glColor3f(0, 0.5f, 0);
    glLineWidth(0.5f);
    glPushMatrix();
    glTranslatef(x, y, 0);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i <= 30; ++i) {
        float theta = 2.0f * M_PI * i / 30.0f;
        glVertex2f(2 * cos(theta), 1 * sin(theta));
    }
    glEnd();
    glPopMatrix();
}


void drawFractalTree(float x, float y) {
    struct Tree {
        float len, angle, reduction, hue, fruitProb;
        unsigned long seed;

        Tree() {
            len = 10.0f;      // smaller tree for scene scale
            angle = 0.6f;
            reduction = 0.8f;
            seed = time(NULL);
            hue = rand() % 60;
            fruitProb = 5.0f;
        }

        void setColorHSB(float h, float s, float b) {
            float c = b * s;
            float x = c * (1 - fabs(fmod(h / 60.0, 2) - 1));
            float m = b - c;
            float r, g, bl;
            if (h < 60) { r = c; g = x; bl = 0; }
            else if (h < 120) { r = x; g = c; bl = 0; }
            else if (h < 180) { r = 0; g = c; bl = x; }
            else if (h < 240) { r = 0; g = x; bl = c; }
            else if (h < 300) { r = x; g = 0; bl = c; }
            else { r = c; g = 0; bl = x; }
            glColor3f(r + m, g + m, bl + m);
        }


        void circle(float radius) {
            glBegin(GL_TRIANGLE_FAN);
            for (int i = 0; i <= 30; ++i) {
                float theta = 2.0f * M_PI * i / 30.0f;
                glVertex2f(radius * cos(theta), radius * sin(theta));
            }
            glEnd();
        }
        //for flower

        void flower() {
            // center (yellow)
            glColor3ub(255, 215, 0);
            glPushMatrix();
            circle(.5);
            glPopMatrix();

            // petals (soft pink)
            glColor3ub(255, 105, 180);
            for (int i = 0; i < 5; ++i) {
                glPushMatrix();
                glRotatef(i * 72.0f, 0, 0, 1);

                glTranslatef(1.0f, 0, 0);
                circle(0.5);
                glPopMatrix();
            }
        }

        void ellipse(float rx, float ry) {
            glBegin(GL_TRIANGLE_FAN);
            for (int i = 0; i <= 30; ++i) {
                float theta = 2.0f * M_PI * i / 30.0f;
                glVertex2f(rx * cos(theta), ry * sin(theta));
            }
            glEnd();
        }

//for fruit
        void fruit() {
            setColorHSB(0, 1, 1);
            glPushMatrix();
            glTranslatef(2, 0, 0);
            circle(1.5);
            glPopMatrix();
        }

        void leaf() {
            // filled leaf
            setColorHSB(120.0f, 1.0f, 0.6f);
            glPushMatrix();
            glTranslatef(2, 0, 0);
            ellipse(2, 1);
            glPopMatrix();

            // outline
            setColorHSB(120.0f, 1.0f, 0.392f);
            glLineWidth(0.5f);
            glPushMatrix();
            glTranslatef(2, 0, 0);
            glBegin(GL_LINE_LOOP);
            for (int i = 0; i <= 30; ++i) {
                float theta = 2.0f * M_PI * i / 30.0f;
                glVertex2f(2 * cos(theta), 1 * sin(theta));
            }
            glEnd();
            glPopMatrix();
        }

        void line(float x1, float y1, float x2, float y2) {
            glBegin(GL_LINES);
            glVertex2f(x1, y1);
            glVertex2f(x2, y2);
            glEnd();
        }

        // Updated branch function
        void branch(float l, int depth, int mode) {
            if (l < 1.5 || depth > 10) {
                switch(mode) {
                    case 0: // fruits
                        if ((rand() % 100) < fruitProb) fruit();
                        else leaf();
                        break;
                    case 1: // plain leaf
                        leaf();
                        break;
                    case 2: // plain leaf
                        leaf();
                        break;
                    case 3: // winter tree
                        break;
                    case 4: // flowers
                        if ((rand() % 100) < fruitProb) flower();
                        else leaf();
                        break;
                }
                return;
            }

            glPushMatrix();
            float angRand = angle * (.8f + (rand() % 100) / 150.0f);
            setColorHSB(hue, 1.0f - 0.1f * depth, 0.4f);
            glLineWidth(std::max(0.5f, l * 1.0f));

            line(0, 0, l, 0);
            glTranslatef(l, 0, 0);
            glRotatef(angRand * 180.0f / M_PI, 0, 0, 1);
            branch(l * reduction, depth + 1,mode);
            glPopMatrix();

            glPushMatrix();
            angRand = -angle * ((rand() % 200) / 100.0f);
            setColorHSB(hue, 1.0f - 0.1f * depth, 0.4f);
            glLineWidth(std::max(0.5f, l * 0.1f));
            line(0, 0, l, 0);

            glTranslatef(l, 0, 0);
            glRotatef(angRand * 180.0f / M_PI, 0, 0, 1);
            branch(l * reduction, depth + 1,mode);
            glPopMatrix();
        }

        void trunk() {
            glLineWidth(25.0f);
            glColor3ub(112, 10, 10);
            line(0, 0, len/2, 0);
            glTranslatef(len/2, 0, 0);

            glLineWidth(20.0f);        // slightly thinner than trunk
            line(0, 0, (len/2) * reduction, 0);
            glTranslatef((len/2) * reduction, 0, 0);

            glLineWidth(15.0f);        // slightly thinner than trunk
            line(0, 0, (len/2) * reduction, 0);
            glTranslatef((len/2)* reduction, 0, 0);
        }

       void display(float x, float y) {
            srand(seed);
            glPushMatrix();
            glTranslatef(x, y, 0);
            glRotatef(90, 0, 0, 1);
            trunk();
            branch(len * reduction, 1, treeMode);  // global treeMode
            glPopMatrix();
        }

    };

    Tree t;
    t.display(x, y);
}

void changeTreeMode(int value) {
    treeMode = (treeMode + 1) % 5;  // 0 = fruits, 1 = leaves, 2 = winter, 3 = flowers
    glutPostRedisplay();
    glutTimerFunc(12000, changeTreeMode, 0); // change every 10 seconds
}

// Animation & state variables
bool cloudOn = true;

bool newLeafOn = false;
bool dayActive = false;
bool birdMove = false;

int dayCount = 0;

// Cloud positions
float cloud1X = 0.0f;
float cloud2X = -30.0f;
float cloudy = 74.0f;


float Kashful = 0.0f;

void update(int value) {
    Kashful += 0.016f; // assuming 60 FPS ≈ 16 ms/frame
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void kash(float cx, float cy) {
    // Stem (light greenish-yellow)
    glColor3ub(34, 139, 34);
    glBegin(GL_LINES);
        glVertex2f(cx, cy - 3.0f);   // bottom stem start
        glVertex2f(cx, cy);          // top of stem
    glEnd();

    // White fluffy flower head
    glColor3ub(255, 255, 255);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i++) {
        float rad = i * 3.1416f / 180.0f;
        float x = 0.2f * cos(rad);  // width of ellipse
        float y = 2.2f * sin(rad);  // height of ellipse
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

void drawGrass() {
    glColor3ub(34, 139, 34); // dark green for grass
    glLineWidth(1.5f);

    for (float x = 0; x < 100; x += 1.0f) {
        float angle = (rand() % 20 - 10) / 10.0f;
        float height = 3.0f + (rand() % 3);

        // Draw grass blade
        glBegin(GL_LINES);
            glVertex2f(x, 0);
            glVertex2f(x + angle, height);
        glEnd();

        // Draw white flowers only between 22s and 32s
        if (Kashful >= 17.0f && Kashful <= 22.0f) {
            kash(x + angle, height);
        }
    }
}


// Function to draw filled circle
void circle_draw(float rx, float ry, float cx, float cy){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for(int i=0; i<=100; i++){
        float angle = 2.0f * 3.1416f * i/100;
        glVertex2f(cx + rx*cos(angle), cy + ry*sin(angle));
    }
    glEnd();
}

// Sun rays
void sunray_draw(float r, float cx, float cy, float len){
    glBegin(GL_LINES);
    for(int i=0; i<=30; i++){
        float theta = 2.0f * 3.1415926f * i / 30;
        glVertex2f(cx + r * cos(theta), cy + r * sin(theta));
        glVertex2f(cx + (r+len) * cos(theta), cy + (r+len) * sin(theta));
    }
    glEnd();
}





#include <cstdlib>

void drawCloud(float x, float y) {
    // Fixed offsets and sizes for consistent fluffy cloud
    float radius[]  = {4.0f, 5.0f, 3.8f, 0.2f, 3.0f};
    float offsetX[] = {0.0f, 3.0f, -3.0f, 1.5f, -1.5f};
    float offsetY[] = {0.0f, 1.5f, 1.5f, -1.0f, -1.0f};

    glColor3f(1.0f, 1.0f, 1.0f); // white color

    for (int i = 0; i < 5; ++i) {
        glPushMatrix();
        glTranslatef(x + offsetX[i], y + offsetY[i], 0.0f);

        glBegin(GL_TRIANGLE_FAN);
        for (int j = 0; j <= 30; ++j) {
            float theta = 2.0f * 3.1416f * j / 30;
            float cx = radius[i] * cos(theta);
            float cy = radius[i] * sin(theta);
            glVertex2f(cx, cy);
        }
        glEnd();

        glPopMatrix();
    }
}
        //---- Bird Variables ----

const int birdCount = 8;
float birdX[birdCount], birdY[birdCount];
bool birdActive[birdCount];
//seed drop
bool seedDrop[birdCount];
float seedX[birdCount], seedY[birdCount];

void seed_timer(int value) {
    for (int i = 0; i < birdCount; i++) {
        if (seedDrop[i]) {
            seedY[i] -= 0.5f; // fall speed
            if (seedY[i] < 0.0f) { // ground
                seedDrop[i] = false;
            }
        }
    }
    glutPostRedisplay();
    glutTimerFunc(30, seed_timer, 0);
}



void initBirds() {
    for (int i = 0; i < birdCount; i++) {
        birdX[i] = 65.0f + rand() % 3;
        birdY[i] = 55.0f + rand() % 5;
        birdActive[i] = true;
        seedDrop[i] = false;
        seedX[i] = birdX[i];
        seedY[i] = birdY[i] - 3.0f;
    }
}

void drawBird(float x, float y) {
    // Body
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_POLYGON);
        glVertex2f(x, y);
        glVertex2f(x + 1.5f, y + 0.3f);
        glVertex2f(x + 3.0f, y);
        glVertex2f(x + 1.5f, y - 0.3f);
    glEnd();

    // Left wing
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(x + 1.5f, y);
        glVertex2f(x + 0.3f, y + 1.0f);
        glVertex2f(x + 1.5f, y + 0.3f);
    glEnd();

    // Right wing
    glBegin(GL_TRIANGLES);
        glVertex2f(x + 1.5f, y);
        glVertex2f(x + 2.7f, y + 1.0f);
        glVertex2f(x + 1.5f, y + 0.3f);
    glEnd();
}

void bird_timer(int value) {
    for (int i = 0; i < birdCount; i++) {
        if (birdActive[i]) {
            birdX[i] -= 0.3f;

            // Drop seed once when near x = 55
            if (birdX[i] <= 55.0f && !seedDrop[i]) {
                seedDrop[i] = true;
                seedX[i] = birdX[i];
                seedY[i] = birdY[i] - 3.0f;
            }

            // Stop the bird when it leaves screen
            if (birdX[i] < -10.0f) {
                birdActive[i] = false;  // stop it completely
            }
        }
    }

    // Stop sound if no birds are active
    bool anyBirdActive = false;
    for (int i = 0; i < birdCount; i++) {
        if (birdActive[i]) {
            anyBirdActive = true;
            break;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(30, bird_timer, 0);
}

void cloud_timer(int value){

        cloud1X += 0.2f;
        cloud2X += 0.15f;

        if(cloud1X > 110.0f) cloud1X = -10.0f;
        if(cloud2X > 110.0f) cloud2X = -10.0f;

        glutPostRedisplay();
        glutTimerFunc(30, cloud_timer, 0);
}

            // ====== Rain Variables ======

const int totalDrops = 100;
float rainX[totalDrops], rainY[totalDrops];
float rainSpeed = 1.5f;
bool rainActive = false;

// Initialize rain positions
void initRain() {
    for (int i = 0; i < totalDrops; i++) {
        rainX[i] = rand() % WIDTH;           // full window width
        rainY[i] = HEIGHT + (rand() % 20);   // start slightly above screen
    }
}

// Rain update function
void rain_timer(int value) {
    if (rainActive) {
        for (int i = 0; i < totalDrops; i++) {
            rainY[i] -= rainSpeed + (rand() % 3) * 0.3f; // random small variation
            if (rainY[i] < 0) rainY[i] = HEIGHT + (rand() % 20);
        }
        glutPostRedisplay();
        glutTimerFunc(30, rain_timer, 0);
    }
}

// Rain draw function
void drawRain() {
    glColor3f(0.6f, 0.8f, 1.0f); // light blue
    glLineWidth(1.5f);            // slightly thicker lines
    glBegin(GL_LINES);
    for (int i = 0; i < totalDrops; i++) {
        glVertex2f(rainX[i], rainY[i]);
        glVertex2f(rainX[i], rainY[i] - 5.0f); // vertical streak
    }
    glEnd();
}

// Start rain
void startRain(int value) {
    rainActive = true;
    glutTimerFunc(0, rain_timer, 0); // start updates
}

// Stop rain
void stopRain(int value) {
    rainActive = false;
}

// Keyboard control
void keyboard(unsigned char key, int x, int y){
    switch(key){

        case 'o': case 'O':
            exit(0);
            break;
    }
}
            //=========night========


bool nightFadingIn = true;
bool nightActive = false;   // is night currently happening
float nightOverlay = 0.0f;  // darkness level
float nightSpeed = 0.5f;    // speed of darkening
float moonX = 80.0f, moonY = 70.0f, moonRadius = 5.0f;

// Star positions
const int starCount = 50;
float starX[starCount], starY[starCount];

void initStars() {
    for(int i = 0; i < starCount; i++) {
        starX[i] = rand() % 100;      // within window width
        starY[i] = 50 + rand() % 30;  // upper part of sky
    }
}
void drawNight() {
    // Dark overlay (slightly transparent)
    glColor4ub(0, 0, 50, (GLubyte)nightOverlay);
    glBegin(GL_QUADS);
        glVertex2f(0,0); glVertex2f(100,0);
        glVertex2f(100,80); glVertex2f(0,80);
    glEnd();

    // Moon
    glColor3ub(255, 255, 200);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(moonX, moonY);
        for(int i = 0; i <= 30; i++) {
            float theta = 2.0f * 3.1416f * i / 30;
            glVertex2f(moonX + moonRadius * cos(theta),
                       moonY + moonRadius * sin(theta));
        }
    glEnd();
    // Stars
    glColor3ub(255, 255, 255);
    glPointSize(3.0f);   //
    glBegin(GL_POINTS);
        for(int i = 0; i < starCount; i++)
            glVertex2f(starX[i], starY[i]);
    glEnd();
}



void night(int value) {
    if (nightFadingIn) {
        nightOverlay += 5.0f;
        if (nightOverlay >= 150.0f) {
            nightOverlay = 150.0f;
            nightFadingIn = false;
            glutTimerFunc(200, night, 0); // 1000 ms = 1 second
            return; // start fading out after fully dark
        }
    } else {
        nightOverlay -= 5.0f;
        if (nightOverlay <= 0.0f) {
            nightOverlay = 0.0f;
            nightActive = false;   // night finished
            return;                // stop the timer
        }
    }

    glutPostRedisplay();
    glutTimerFunc(30, night, 0);
}

void startNight() {
    if (!nightActive) {
        nightActive = true;
        nightFadingIn = true; // reset to fade in
        glutTimerFunc(0, night, 0);
    }
}





void house(){
    // House Main body part 1 (large)
    glBegin(GL_QUADS);
    glColor3ub(255, 255, 150);
    glVertex2f(20.0f, 20.0f);
    glVertex2f(45.0f, 22.5f);
    glVertex2f(45.0f, 35.0f);
    glVertex2f(20.0f, 35.0f);
    glEnd();

    // Main body part 2 (small side)
    glBegin(GL_QUADS);
    glColor3ub(255, 220, 100);
    glVertex2f(10.0f, 25.0f);
    glVertex2f(20.0f, 20.0f);
    glVertex2f(20.0f, 35.0f);
    glVertex2f(10.0f, 37.0f);
    glEnd();

    // Large roof (main house)
    glBegin(GL_QUADS);
    glColor3ub(181, 4, 4);
    glVertex2f(20.0f, 35.0f);
    glVertex2f(48.0f, 35.0f);
    glVertex2f(35.0f, 45.0f);
    glVertex2f(23.0f, 45.0f);
    glEnd();

    // Small roof / ceiling (side part)
    glBegin(GL_TRIANGLES);
    glColor3ub(181, 4, 4);
    glVertex2f(9.0f, 37.0f);
    glVertex2f(20.0f, 35.0f);
    glVertex2f(23.0f, 45.0f);
    glEnd();

    // Door
    glBegin(GL_QUADS);
    glColor3ub(181, 101, 29);
    glVertex2f(30.0f, 20.8f);
    glVertex2f(36.0f, 21.7f);
    glVertex2f(36.0f, 30.0f);
    glVertex2f(30.0f, 30.0f);
    glEnd();

    // Windows
    glBegin(GL_QUADS);
    glColor3ub(205, 133, 63);
    // Right window
    glVertex2f(39.0f, 27.0f);
    glVertex2f(43.0f, 27.0f);
    glVertex2f(43.0f, 32.0f);
    glVertex2f(39.0f, 32.0f);
    // Middle window
    glVertex2f(23.0f, 27.0f);
    glVertex2f(27.0f, 27.0f);
    glVertex2f(27.0f, 32.0f);
    glVertex2f(23.0f, 32.0f);
    // Left window (small)
    glVertex2f(13.0f, 29.0f);
    glVertex2f(17.0f, 28.0f);
    glVertex2f(17.0f, 32.0f);
    glVertex2f(13.0f, 33.0f);
    glEnd();
    drawFractalTree(63.0f, 20.0f);
}
//==========other plants=========

bool showBabyPlant = false;
bool showSmallTree1 = false;
bool showSmallTree2 = false;
void hideBabyPlant(int value);
void hideSmallTree1(int value);


// --- Baby Plant ---
void drawBabyPlant() {
    // Stem
    glColor3ub(181, 101, 29);
    glBegin(GL_QUADS);
        glVertex2f(40.0f, 20.0f);
        glVertex2f(40.5f, 20.0f);
        glVertex2f(40.5f, 25.0f);
        glVertex2f(40.0f, 25.0f);
    glEnd();

    // Leaves
    drawLeaf(39.0f, 25.5f);
    drawLeaf(42.0f, 25.0f);
}

void spawnBabyPlant(int value) {
    showBabyPlant = true;
    glutPostRedisplay();
}

void hideBabyPlant(int value) {
    showBabyPlant = false;
    glutPostRedisplay();
}

// --- Small Tree 1 ---
void spawnSmallTree1(int value) {
    showSmallTree1 = true;
    glutPostRedisplay();
    glutTimerFunc(14000, hideSmallTree1, 0); // hide after 12 seconds
}

void hideSmallTree1(int value) {
    showSmallTree1 = false;
    glutPostRedisplay();
}

// --- Small Tree 2 ---
void spawnSmallTree2(int value) {
    showSmallTree2 = true;
    glutPostRedisplay();
}
void field(){
    // Grass
    glColor3f(0.486f,0.988f,0.0f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f,0.0f);
    glVertex2f(100.0f,0.0f);
    glVertex2f(100.0f,25.0f);
    glVertex2f(0.0f,30.0f);
    glEnd();

    // Grass
    glColor3f(0.486f,0.988f,0.0f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f,48.0f);
    glVertex2f(100.0f,49.0f);
    glVertex2f(100.0f,45.0f);
    glVertex2f(0.0f,45.0f);
    glEnd();

    // Back grass
    glPushMatrix();
    glTranslatef(0.0f, 45.0f, 0.0f); // move grass upward
    glColor3ub(0, 120, 0);
    drawGrass();
    glPopMatrix();

    // near grass
    glPushMatrix();
    glTranslatef(65.0f, 25.0f, 0.0f); // move grass upward
    glColor3ub(0, 120, 0);
    drawGrass();
    glPopMatrix();
}
void drawRiver(){

    // Water
    glColor3f(0.4f, 0.698f, 1.0f);


    glBegin(GL_QUADS);
    glVertex2f(0.0f,30.0f);
    glVertex2f(100.0f,25.0f);
    glVertex2f(100.0f,45.0f);
    glVertex2f(0.0f,45.0f);
    glEnd();

}



// Initialize OpenGL
void init(){
    glClearColor(0.75f, 0.95f, 1.0f, 1.0f); // lighter sky blue
    initStars();  // generate star positions
}

// Resize window
void reshape(int w,int h){
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,100,0,80);
    glMatrixMode(GL_MODELVIEW);
}



// Display scene
void display(){

    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();


    drawRiver();
    field();
    // House here
    house();

    // Front grass
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.0f); // bottom area
    glColor3ub(34, 139, 34);
    drawGrass();
    glPopMatrix();

    // Sun
    glColor3ub(255,165,0);
    circle_draw(5,5,15,70);
    sunray_draw(6,15,70,10);

    // Clouds
    drawCloud(cloud1X, cloudy);
    drawCloud(cloud2X, cloudy);

    //bird
    for(int i = 0; i < birdCount; i++) {
    if(birdActive[i]) drawBird(birdX[i], birdY[i]);
    }
    // Draw falling seeds
    for (int i = 0; i < birdCount; i++) {
        if (seedDrop[i]) {
            glColor3f(0.6f, 0.3f, 0.0f); // brown seed
            glPointSize(5.0f);
            glBegin(GL_POINTS);
                glVertex2f(seedX[i], seedY[i]);
            glEnd();
        }
    }


        // --- baby plants ---
    if (showBabyPlant) {
        drawBabyPlant();
    }

    if (showSmallTree1) {
        glPushMatrix();
        glScalef(0.6f, 0.6f, 1.0f);  // smaller size
        drawFractalTree(65.0f, 25.0f);
        glPopMatrix();
    }

    if (showSmallTree2) {
        glPushMatrix();
        glScalef(0.9f, 0.9f, 1.0f);  // same small size
        drawFractalTree(55.0f, 20.0f);
        glPopMatrix();
    }


    if (rainActive) drawRain();
    if(nightOverlay > 0.0f) drawNight();

    glutSwapBuffers();
}
//sounds
float timeElapsed = 0.0f;


//======main========
int main(int argc,char** argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowPosition(100,50);
    glutInitWindowSize(850,650);
    glutCreateWindow("Plant Simulation");

    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(30, cloud_timer, 0);

    // Summer
    initBirds();
    glutTimerFunc(1000, [](int){
        glutTimerFunc(0, bird_timer, 0);
        glutTimerFunc(0, seed_timer, 0);


    }, 0);
    glutTimerFunc(10000, [](int){ startNight(); }, 0);

    // Rainy
    glutTimerFunc(12000, changeTreeMode, 0);
    initRain();
    glutTimerFunc(13000, startRain, 0);
    glutTimerFunc(0, rain_timer, 0);
    glutTimerFunc(17000, spawnBabyPlant, 0);
    glutTimerFunc(22000, hideBabyPlant, 0);
    glutTimerFunc(21000, [](int){ rainActive = false; }, 0);
    glutTimerFunc(22000, [](int){ startNight(); }, 0);

    PlaySound(TEXT("E:\\L3S1\\Computer Graphics\\myTree\\final.wav"), NULL, SND_ASYNC | SND_LOOP);
    // Autumn
    glutTimerFunc(23000, spawnSmallTree1, 0);
    glutTimerFunc(0, update, 0);
    glutTimerFunc(36000, [](int){ startNight(); }, 0);

    // Winter
    glutTimerFunc(36000, spawnSmallTree2, 0);
    glutTimerFunc(48000, [](int){ startNight(); }, 0);

    glutMainLoop();
    return 0;
}
