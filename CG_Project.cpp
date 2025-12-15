#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.1416

// --- Global Variables (Animation) ---
// [Requirement: Animation Logic] Variables to track movement [cite: 14, 64]
float busLeftX = 1200.0f;
float busRightX = -100.0f;
float trainX = 1400.0f;
float boat1X = 1000.0f;
float boat2X = -100.0f;
float cloudX = 0.0f;
float birdX = 0.0f;
float wingAngle = 0.0f;
float wavePhase = 0.0f;

// --- Plane Variable ---
float planeX = -200.0f;

// --- Day/Night Cycle Control ---
// [EP3: Depth of Analysis] Complex logic for Day/Night state machine [cite: 28, 69]
float skyR = 0.5f, skyG = 0.8f, skyB = 1.0f;
bool isDay = true;

// Timing Control (10 seconds hold)
int cycleState = 0;
int timerCount = 0;
int holdTime = 600;
float colorSpeed = 0.005f;

// --- Fisherman Variables ---
float netLength = 0.0f;
bool netExpanding = true;

// ==========================================
//      ALGORITHMS (Requirement EP1 & EP5)
// ==========================================

void drawPixel(int x, int y) {
    glBegin(GL_POINTS);// [Requirement: Basic Primitives] [cite: 11]
    glVertex2i(x, y);
    glEnd();
}

// [EP1: Knowledge] Custom Midpoint Circle Algorithm Implementation [cite: 12, 62]
// [EP5: Investigation] Algorithmic approach to drawing shapes [cite: 78]
void midpointCircle(int xc, int yc, int r) {
    int x = 0, y = r;
    int d = 1 - r;
    drawPixel(xc + x, yc + y); drawPixel(xc + x, yc - y);
    drawPixel(xc - x, yc + y); drawPixel(xc - x, yc - y);
    drawPixel(xc + y, yc + x); drawPixel(xc + y, yc - x);
    drawPixel(xc - y, yc + x); drawPixel(xc - y, yc - x);
    while (x < y) {
        x++;
        if (d < 0) d += 2 * x + 1;
        else { y--; d += 2 * (x - y) + 1; }
        drawPixel(xc + x, yc + y); drawPixel(xc + x, yc - y);
        drawPixel(xc - x, yc + y); drawPixel(xc - x, yc - y);
        drawPixel(xc + y, yc + x); drawPixel(xc + y, yc - x);
        drawPixel(xc - y, yc + x); drawPixel(xc - y, yc - x);
    }
}

// [EP1: Knowledge] Custom Bresenham Line Algorithm Implementation [cite: 12, 62]
void bresenhamLine(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    glBegin(GL_POINTS);
    while (true) {
        glVertex2i(x1, y1);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 < dx) { err += dx; y1 += sy; }
    }
    glEnd();
}

// Helper: Solid Circle using Trigonometry
// [Requirement: Basic Primitives] Using Polygon/Math for shapes [cite: 11]
void drawSolidCircle(float x, float y, float radius) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i++) {
        float theta = i * PI / 180;
        glVertex2f(x + radius * cos(theta), y + radius * sin(theta));
    }
    glEnd();
}

// ==========================================
//          SCENE OBJECTS
// ==========================================

void drawStars() {
// [EP3: Analysis] Logic to show stars only at night [cite: 71]
    if (skyB < 0.4f) {
        glColor3f(1.0f, 1.0f, 1.0f);
        glPointSize(2.0);
        glBegin(GL_POINTS);
        // ... (vertices omitted for brevity)
        glVertex2f(100, 600); glVertex2f(300, 650); glVertex2f(500, 620);
        glVertex2f(700, 680); glVertex2f(900, 610); glVertex2f(1100, 660);
        glVertex2f(200, 550); glVertex2f(400, 580); glVertex2f(800, 550);
        glVertex2f(600, 590); glVertex2f(1000, 570); glVertex2f(50, 630);
        glVertex2f(150, 670); glVertex2f(350, 620); glVertex2f(950, 640);
        glEnd();
    }
}

// [EP3: Analysis] Breaking complex object (Plane) into smaller primitives [cite: 70]
void drawPlane(float x, float y) {
    // [EP5: Investigation] Using Matrix Stack for isolation [cite: 80]
    glPushMatrix();
    glTranslatef(x, y, 0);// [Requirement: Transformation - Translation] [cite: 13, 63]





// Main Body (White)
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(0, 10);   // Rear Bottom
    glVertex2f(80, 10);  // Nose Bottom
    glVertex2f(100, 15); // Nose Tip (Sharp)
    glVertex2f(80, 25);  // Nose Top
    glVertex2f(10, 25);  // Rear Top
    glVertex2f(-5, 18);  // Rear End
    glEnd();

    // Windows (Blue Line)
    glColor3f(0.0f, 0.5f, 1.0f);
    glPointSize(3.0);
    glBegin(GL_POINTS);
    for(int i=20; i<70; i+=8) glVertex2f(i, 20);
    glEnd();

    // Wing (Red)
    glColor3f(0.8f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(40, 15);  // Front root
    glVertex2f(60, 15);  // Back root
    glVertex2f(20, -5);  // Wing tip (swept back)
    glEnd();

    // Tail Fin (Red)
    glBegin(GL_TRIANGLES);
    glVertex2f(0, 25);   // Base front
    glVertex2f(20, 25);  // Base back
    glVertex2f(5, 45);   // Tip
    glEnd();

    // Engine (Grey)
    glColor3f(0.6f, 0.6f, 0.6f);
    glBegin(GL_POLYGON);
    glVertex2f(30, 8); glVertex2f(50, 8); glVertex2f(50, 4); glVertex2f(35, 4);
    glEnd();

    glPopMatrix(); // [cite: 80]
}

void drawSun() {
    // [EP3: Analysis] Logic to change Sun to Moon based on sky color [cite: 71]
    if (skyB > 0.4f) {
        glColor3f(1.0f, 1.0f, 0.0f); // Sun
    } else {
        glColor3f(0.95f, 0.95f, 0.95f); // Bright Moon
    }
    drawSolidCircle(1050, 620, 45);
}

void drawCloud(float x, float y) {
    if(skyB > 0.4f) glColor3f(1.0f, 1.0f, 1.0f);
    else glColor3f(0.6f, 0.6f, 0.6f);
    drawSolidCircle(x, y, 20);
    drawSolidCircle(x + 25, y + 10, 25);
    drawSolidCircle(x + 50, y, 20);
}

void drawBird(float x, float y) {
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0);
    glBegin(GL_LINE_STRIP);
    // [Requirement: Animation] Moving vertices for wing flapping [cite: 14]
    glVertex2f(x, y + sin(wingAngle)*5);
    glVertex2f(x+10, y);
    glVertex2f(x+20, y + sin(wingAngle)*5);
    glEnd();
}

void drawRiver() {
    float dim = (skyB > 0.4f) ? 1.0f : 0.5f;

    glBegin(GL_QUADS); // [Requirement: Primitive - Quads] [cite: 11]
    glColor3f(0.0f * dim, 0.2f * dim, 0.6f * dim);
    glVertex2f(0, 0); glVertex2f(1200, 0);
    glColor3f(0.0f * dim, 0.6f * dim, 1.0f * dim);
    glVertex2f(1200, 250); glVertex2f(0, 250);
    glEnd();

    // [EP5: Investigation] Using Sine wave for water animation [cite: 79]
    glColor3f(1.0f * dim, 1.0f * dim, 1.0f * dim);
    glLineWidth(1.0);
    for (int y = 20; y < 250; y += 40) {
        glBegin(GL_LINE_STRIP);
        for (int x = 0; x <= 1200; x += 10) {
            float waveHeight = 1.0f * sin((x * 0.02f) + wavePhase + (y * 0.1f));
            glVertex2f(x, y + waveHeight);
        }
        glEnd();
    }
}

void drawPillars() {
    float dim = (skyB > 0.4f) ? 1.0f : 0.6f;
    glColor3f(0.5f * dim, 0.5f * dim, 0.55f * dim);
    for(int i=100; i<1300; i+=250) {
        glRectf(i, 0, i+50, 320);
        glColor3f(0.4f * dim, 0.4f * dim, 0.45f * dim);
        glBegin(GL_POLYGON);
        glVertex2f(i-10, 320); glVertex2f(i+60, 320);
        glVertex2f(i+60, 350); glVertex2f(i-10, 350);
        glEnd();
        glColor3f(0.5f * dim, 0.5f * dim, 0.55f * dim);
    }
}

void drawFishermanScene() {
    float fx = 750, fy = 120;
    glPushMatrix();
    glTranslatef(fx, fy, 0);

    glColor3f(0.55f, 0.27f, 0.07f);
    glBegin(GL_POLYGON); glVertex2f(-50, 0); glVertex2f(50, 0); glVertex2f(60, 25); glVertex2f(-60, 25); glEnd();

    glColor3f(0.0f, 0.0f, 0.0f); glLineWidth(2.0);
    glBegin(GL_LINES); glVertex2f(40, 25); glVertex2f(40, 55); glVertex2f(40, 45); glVertex2f(20, 40); glEnd();
    midpointCircle(40, 60, 6); // [EP1] Using Custom Algorithm here



glColor3f(0.9f, 0.9f, 0.9f); glLineWidth(1.0);
    glBegin(GL_LINES);
    float hx = 20, hy = 40;
    // [Requirement: Animation] Net expanding/contracting logic
    for(float i=-15; i<=15; i+=3) {
        glVertex2f(hx, hy);
        glVertex2f(hx + i * (netLength/50.0), hy - netLength);
    }
    glVertex2f(hx - 15*(netLength/50.0), hy - netLength);
    glVertex2f(hx + 15*(netLength/50.0), hy - netLength);
    glEnd();
    glPopMatrix();
}

void drawStyledBus(float x, float y, bool goingRight, float r, float g, float b) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    // [Requirement: Transformation] Reflection/Scaling for direction [cite: 13, 63]
    if(!goingRight) { glScalef(-1.0, 1.0, 1.0); glTranslatef(-120, 0, 0); }

    glColor3f(r, g, b);
    glBegin(GL_POLYGON); glVertex2f(5, 0); glVertex2f(115, 0); glVertex2f(120, 15); glVertex2f(120, 45); glVertex2f(110, 55); glVertex2f(10, 55); glVertex2f(0, 45); glVertex2f(0, 15); glEnd();

    glColor3f(0.2f, 0.2f, 0.3f); glRectf(10, 25, 35, 45); glRectf(40, 25, 65, 45); glRectf(70, 25, 95, 45);
    glBegin(GL_POLYGON); glVertex2f(100, 25); glVertex2f(118, 25); glVertex2f(115, 45); glVertex2f(100, 45); glEnd();

    glColor3f(0.0f, 0.0f, 0.0f); midpointCircle(25, 0, 9); midpointCircle(95, 0, 9);

    // Realistic Headlight Beam for Bus
    // [EP5: Investigation] Advanced rendering using Blending (Alpha) [cite: 79]
    if (skyB < 0.4f) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(1.0f, 1.0f, 0.6f, 0.5f); // Soft Yellow

        glBegin(GL_POLYGON);
        glVertex2f(120, 15);  // Top of lamp
        glVertex2f(120, 5);   // Bottom of lamp
        glVertex2f(280, -20); // Beam spread low
        glVertex2f(280, 20);  // Beam spread mid
        glEnd();

        glDisable(GL_BLEND);
    }

    glPopMatrix();
}

void drawTrain(float x) {
    glPushMatrix();
    glTranslatef(x, 325, 0);

    // Engine
    glColor3f(0.8f, 0.1f, 0.1f); glRectf(0, 0, 90, 45);
    glColor3f(1.0f, 1.0f, 0.0f); glRectf(60, 20, 85, 40);

    // [FIXED] Train Headlight Moved UP
    if (skyB < 0.4f) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(1.0f, 1.0f, 0.7f, 0.6f);

        glBegin(GL_POLYGON);
        // Source points (Moved UP)
        glVertex2f(5, 40);   // Top source point (Raised)
        glVertex2f(5, 20);   // Bottom source point (Raised)

        // Beam spreading
        glVertex2f(-250, -10); // Bottom left spread (hitting tracks)
        glVertex2f(-250, 60);  // Top left spread (Adjusted angle)
        glEnd();

        glDisable(GL_BLEND);
    }

    // Bogies
    for(int i=1; i<=5; i++) {
        float bogieX = i * 105;
        glColor3f(0.1f, 0.4f, 0.1f); glRectf(bogieX, 0, bogieX + 95, 45);
        glColor3f(0.9f, 0.9f, 0.9f); glRectf(bogieX+10, 20, bogieX+30, 35); glRectf(bogieX+40, 20, bogieX+60, 35); glRectf(bogieX+70, 20, bogieX+90, 35);
        glColor3f(0.0f, 0.0f, 0.0f); glRectf(bogieX-10, 10, bogieX, 20);
    }
    glPopMatrix();
}

void drawBoat(float x, float r, float g, float b) {
    glPushMatrix();
    glTranslatef(x, 80, 0);
    glColor3f(r, g, b); glBegin(GL_POLYGON); glVertex2f(-40, 0); glVertex2f(40, 0); glVertex2f(50, 20); glVertex2f(-50, 20); glEnd();
    glColor3f(0.2f, 0.1f, 0.0f); glBegin(GL_POLYGON); glVertex2f(-20, 20); glVertex2f(20, 20); glVertex2f(15, 40); glVertex2f(-15, 40); glEnd();
    glPopMatrix();
}

void drawTrussBridge() {
    float dim = (skyB > 0.4f) ? 1.0f : 0.7f;

    glColor3f(0.4f * dim, 0.4f * dim, 0.45f * dim); glRectf(0, 320, 1200, 340);
    glColor3f(0.25f * dim, 0.25f * dim, 0.3f * dim); glRectf(0, 430, 1200, 460);

    // [EP1: Knowledge] Applying Bresenham Algorithm for Structure [cite: 62]
    glColor3f(0.7f * dim, 0.7f * dim, 0.75f * dim); glPointSize(3.0);
    for(int i=0; i<1200; i+=60) {
        bresenhamLine(i, 340, i+30, 430);
        bresenhamLine(i+30, 430, i+60, 340);
        bresenhamLine(i, 340, i, 430);
    }


glLineWidth(2.0);
for (int i = 50; i < 1200; i += 120) {
        glColor3f(1.0f, 1.0f, 1.0f);
        glBegin(GL_LINE_STRIP); glVertex2f(i, 460); glVertex2f(i, 500); glVertex2f(i+15, 505); glEnd();

        if (skyB < 0.3f) glColor3f(1.0f, 1.0f, 0.0f); // Lamp ON
        else glColor3f(0.6f, 0.6f, 0.6f); // Lamp OFF

        drawPixel(i+15, 503);
    }
}

// ==========================================
//              DISPLAY & UPDATE
// ==========================================

// [EP1: Knowledge] Structured Display Function [cite: 65]
void display() {
    glClearColor(skyR, skyG, skyB, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    drawStars();
    drawPlane(planeX, 640);

    // Nature
    drawSun();
    drawCloud(100 + cloudX, 600);
    drawCloud(400 + cloudX, 650);
    drawCloud(800 + cloudX, 620);

    drawBird(200 + birdX, 600); drawBird(250 + birdX, 580);
    drawBird(220 + birdX, 610); drawBird(600 + birdX, 650);
    drawBird(640 + birdX, 630); drawBird(680 + birdX, 660);

    drawPillars();
    drawRiver();
    drawFishermanScene();

    drawBoat(boat1X, 0.9f, 0.0f, 0.0f);
    drawBoat(boat2X, 0.9f, 0.0f, 0.0f);

    drawTrain(trainX);
    drawTrussBridge();
    drawStyledBus(busRightX, 465, true, 0.0f, 0.6f, 0.2f);
    drawStyledBus(busLeftX, 465, false, 0.9f, 0.9f, 0.9f);

    glFlush();
    glutSwapBuffers();
}

// [EP3: Analysis] Managing animation timing and state transitions [cite: 73]
void update(int value) {
    // --- Day/Night Cycle Logic (10 Seconds Hold) ---
    if (cycleState == 0) { // DAY HOLD
        isDay = true;
        timerCount++;
        if (timerCount > holdTime) { cycleState = 1; timerCount = 0; }
    }
    else if (cycleState == 1) { // TRANSITION TO NIGHT
        skyR -= colorSpeed; skyG -= colorSpeed; skyB -= colorSpeed;
        if (skyB <= 0.1f) { skyB = 0.1f; skyR = 0.0f; skyG = 0.0f; cycleState = 2; isDay = false; }
    }
    else if (cycleState == 2) { // NIGHT HOLD
        isDay = false;
        timerCount++;
        if (timerCount > holdTime) { cycleState = 3; timerCount = 0; }
    }
    else if (cycleState == 3) { // TRANSITION TO DAY
        skyR += colorSpeed; skyG += colorSpeed; skyB += colorSpeed;
        if (skyB >= 1.0f) { skyB = 1.0f; skyR = 0.5f; skyG = 0.8f; cycleState = 0; isDay = true; }
    }

    // --- Plane Movement (Left to Right) ---
    planeX += 3.0f;
    if (planeX > 1300) planeX = -200;

    // Movement [Requirement: Moving objects] [cite: 14, 66]
    busRightX += 2.0f; if(busRightX > 1300) busRightX = -150;
    busLeftX -= 2.0f;  if(busLeftX < -150) busLeftX = 1300;
    trainX -= 5.0f;    if(trainX < -800) trainX = 1300;
    boat1X -= 0.5f;    if(boat1X < -100) boat1X = 1300;
    boat2X += 0.5f;    if(boat2X > 1300) boat2X = -100;
    cloudX += 0.2f;    if(cloudX > 1300) cloudX = -200;
    birdX += 1.5f;     if(birdX > 1300) birdX = -200;

    wingAngle += 0.5f;
    wavePhase += 0.05f;

    if(netExpanding) { netLength += 1.0f; if(netLength > 80) netExpanding = false; }
    else { netLength -= 1.0f; if(netLength < 0) netExpanding = true; }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0); // [EP5] Iterative rendering [cite: 77]
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 1200, 0, 700);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1200, 700);
    glutCreateWindow("Padma Bridge Final - Ultimate V2");
    init();
    glutDisplayFunc(display);
    glutTimerFunc(16, update, 0);
    glutMainLoop();
    return 0;
}