#include <GL/glut.h>
#include <cmath>

// Global scaling control
float scaleFactor = 1.0f;
bool autoScale = true;
float scaleDir = 0.008f;  // Speed of auto scaling

// Draw a filled circle (for sun, football, wheels)
void drawCircle(float cx, float cy, float r, int segments = 50) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; i++) {
        float angle = i * 2.0f * 3.14159f / segments;
        glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
    }
    glEnd();
}

// 1. Draw Sun with rays
void drawSun(float x, float y, float size) {
    float s = size * scaleFactor;

    // Sun body (yellow)
    glColor3f(1.0f, 0.9f, 0.0f);
    drawCircle(x, y, s);

    // Sun rays
    glColor3f(1.0f, 0.7f, 0.0f);
    for (int i = 0; i < 12; i++) {
        float angle = i * 30.0f * 3.14159f / 180.0f;
        float x1 = x + s * cos(angle);
        float y1 = y + s * sin(angle);
        float x2 = x + (s + 0.08f) * cos(angle);
        float y2 = y + (s + 0.08f) * sin(angle);
        glBegin(GL_LINES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glEnd();
    }
}

// 2. Draw Football (Soccer Ball) - Hexagon pattern
void drawFootball(float x, float y, float size) {
    float s = size * scaleFactor;

    // Main circle (white)
    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircle(x, y, s);

    // Black pentagon in center
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 5; i++) {
        float angle = i * 72.0f * 3.14159f / 180.0f + 0.785f;
        glVertex2f(x + s * 0.4f * cos(angle), y + s * 0.4f * sin(angle));
    }
    glEnd();

    // Some hexagons
    glColor3f(0.0f, 0.0f, 0.0f);
    float hex[6][2] = {
        {0, 0.6f}, {0.52f, 0.3f}, {0.52f, -0.3f},
        {0, -0.6f}, {-0.52f, -0.3f}, {-0.52f, 0.3f}
    };
    for (int i = 0; i < 6; i++) {
        float hx = x + hex[i][0] * s;
        float hy = y + hex[i][1] * s;
        glBegin(GL_LINE_LOOP);
        for (int j = 0; j < 6; j++) {
            float ang = j * 60.0f * 3.14159f / 180.0f;
            glVertex2f(hx + s * 0.25f * cos(ang), hy + s * 0.25f * sin(ang));
        }
        glEnd();
    }
}

// 3. Draw Car
void drawCar(float x, float y, float size) {
    float s = size * scaleFactor;

    // Car body (red)
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.3f*s, y - 0.1f*s);
    glVertex2f(x + 0.3f*s, y - 0.1f*s);
    glVertex2f(x + 0.25f*s, y + 0.05f*s);
    glVertex2f(x - 0.25f*s, y + 0.05f*s);
    glEnd();

    // Car roof (blue)
    glColor3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.18f*s, y + 0.05f*s);
    glVertex2f(x + 0.18f*s, y + 0.05f*s);
    glVertex2f(x + 0.12f*s, y + 0.18f*s);
    glVertex2f(x - 0.12f*s, y + 0.18f*s);
    glEnd();

    // Wheels
    glColor3f(0.1f, 0.1f, 0.1f);
    drawCircle(x - 0.18f*s, y - 0.12f*s, 0.08f*s);
    drawCircle(x + 0.18f*s, y - 0.12f*s, 0.08f*s);

    // Wheel hubs
    glColor3f(0.7f, 0.7f, 0.7f);
    drawCircle(x - 0.18f*s, y - 0.12f*s, 0.04f*s);
    drawCircle(x + 0.18f*s, y - 0.12f*s, 0.04f*s);
}

// 4. Draw Tree
void drawTree(float x, float y, float size) {
    float s = size * scaleFactor;

    // Trunk
    glColor3f(0.6f, 0.3f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.04f*s, y);
    glVertex2f(x + 0.04f*s, y);
    glVertex2f(x + 0.04f*s, y + 0.25f*s);
    glVertex2f(x - 0.04f*s, y + 0.25f*s);
    glEnd();

    // Leaves (3 layers)
    glColor3f(0.0f, 0.7f, 0.0f);
    drawCircle(x, y + 0.35f*s, 0.12f*s);
    drawCircle(x - 0.07f*s, y + 0.28f*s, 0.1f*s);
    drawCircle(x + 0.07f*s, y + 0.28f*s, 0.1f*s);
    drawCircle(x, y + 0.45f*s, 0.11f*s);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(0.5f, 0.8f, 1.0f, 1.0f);  // Sky blue background

    // Draw 4 objects with scaling
    drawSun(-0.6f, 0.6f, 0.25f);         // Top-left
    drawFootball(0.6f, 0.6f, 0.2f);       // Top-right
    drawCar(-0.6f, -0.4f, 0.8f);          // Bottom-left
    drawTree(0.6f, -0.5f, 0.7f);          // Bottom-right

    // Instructions
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(-0.95f, 0.9f);
    const char* text = "2D Scaling: Sun, Football, Car, Tree";
    for (int i = 0; text[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);

    glRasterPos2f(-0.95f, 0.8f);
    text = "Press: + / - to Scale | A = Auto Pulse";
    for (int i = 0; text[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);

    glutSwapBuffers();
}

void timer(int v) {
    if (autoScale) {
        scaleFactor += scaleDir;
        if (scaleFactor > 1.8f || scaleFactor < 0.4f) {
            scaleDir = -scaleDir;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(30, timer, 0);
}

void keyboard(unsigned char key, int x, int y) {
    if (key == '+' || key == '=') scaleFactor += 0.1f;
    if (key == '-' || key == '_') scaleFactor -= 0.1f;
    if (key == 'a' || key == 'A') autoScale = !autoScale;

    if (scaleFactor < 0.3f) scaleFactor = 0.3f;
    if (scaleFactor > 2.5f) scaleFactor = 2.5f;
}

void init() {
    gluOrtho2D(-1, 1, -1, 1);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1000, 700);
    glutCreateWindow("2D Scaling Transformation: Sun, Football, Car, Tree");

    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(30, timer, 0);
    glutMainLoop();
    return 0;
}