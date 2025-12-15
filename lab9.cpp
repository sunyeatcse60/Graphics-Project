#include <GL/glut.h>
#include <cmath>

void drawCircle(float cx, float cy, float r, int segments = 100) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; i++) {
        float angle = i * 2.0f * 3.14159f / segments;
        glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Sky (light blue)
    glColor3f(0.7f, 0.9f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-1, -1);
    glVertex2f(1, -1);
    glVertex2f(1, 1);
    glVertex2f(-1, 1);
    glEnd();

    // Grass ground (light green)
    glColor3f(0.6f, 0.9f, 0.6f);
    glBegin(GL_QUADS);
    glVertex2f(-1, -1);
    glVertex2f(1, -1);
    glVertex2f(1, -0.3f);
    glVertex2f(-1, -0.3f);
    glEnd();

    // Sun
    glColor3f(1.0f, 0.9f, 0.0f);   // Yellow
    drawCircle(0.7f, 0.7f, 0.15f);
    glColor3f(1.0f, 0.6f, 0.0f);   // Orange rays
    for (int i = 0; i < 12; i++) {
        float ang = i * 30 * 3.14159f / 180.0f;
        glBegin(GL_LINES);
        glVertex2f(0.7f, 0.7f);
        glVertex2f(0.7f + 0.25f * cos(ang), 0.7f + 0.25f * sin(ang));
        glEnd();
    }

    // House body (yellow)
    glColor3f(1.0f, 0.9f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-0.25f, -0.6f);
    glVertex2f(0.25f, -0.6f);
    glVertex2f(0.25f, 0.0f);
    glVertex2f(-0.25f, 0.0f);
    glEnd();

    // Roof (red triangle)
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.35f, 0.0f);
    glVertex2f(0.0f, 0.35f);
    glVertex2f(0.35f, 0.0f);
    glEnd();

    // Door (blue)
    glColor3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-0.08f, -0.6f);
    glVertex2f(0.08f, -0.6f);
    glVertex2f(0.08f, -0.2f);
    glVertex2f(-0.08f, -0.2f);
    glEnd();

    // Windows (blue)
    glColor3f(0.0f, 0.0f, 1.0f);
    // Left window
    glBegin(GL_QUADS);
    glVertex2f(-0.2f, -0.3f);
    glVertex2f(-0.1f, -0.3f);
    glVertex2f(-0.1f, -0.1f);
    glVertex2f(-0.2f, -0.1f);
    glEnd();
    // Right window
    glBegin(GL_QUADS);
    glVertex2f(0.1f, -0.3f);
    glVertex2f(0.2f, -0.3f);
    glVertex2f(0.2f, -0.1f);
    glVertex2f(0.1f, -0.1f);
    glEnd();

    // Pink path
    glColor3f(1.0f, 0.6f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(-0.08f, -0.6f);
    glVertex2f(0.08f, -0.6f);
    glVertex2f(0.06f, -1.0f);
    glVertex2f(-0.06f, -1.0f);
    glEnd();

    // Pond (blue oval)
    glColor3f(0.0f, 0.7f, 1.0f);
    drawCircle(-0.5f, -0.8f, 0.18f, 80);
    glColor3f(0.0f, 0.4f, 0.8f);
    drawCircle(-0.5f, -0.8f, 0.15f, 80);

    // Left tree
    // Trunk
    glColor3f(0.6f, 0.3f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-0.85f, -0.7f);
    glVertex2f(-0.78f, -0.7f);
    glVertex2f(-0.78f, -0.3f);
    glVertex2f(-0.85f, -0.3f);
    glEnd();
    // Leaves (3 circles)
    glColor3f(0.0f, 0.8f, 0.0f);
    drawCircle(-0.815f, -0.1f, 0.15f);
    drawCircle(-0.90f, -0.25f, 0.12f);
    drawCircle(-0.73f, -0.25f, 0.12f);

    // Right tree (Christmas tree style)
    glColor3f(0.6f, 0.3f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(0.75f, -0.8f);
    glVertex2f(0.81f, -0.8f);
    glVertex2f(0.81f, -0.5f);
    glVertex2f(0.75f, -0.5f);
    glEnd();

    glColor3f(0.0f, 0.7f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.65f, -0.6f);
    glVertex2f(0.78f, -0.35f);
    glVertex2f(0.91f, -0.6f);

    glVertex2f(0.68f, -0.45f);
    glVertex2f(0.78f, -0.2f);
    glVertex2f(0.88f, -0.45f);

    glVertex2f(0.71f, -0.3f);
    glVertex2f(0.78f, -0.1f);
    glVertex2f(0.85f, -0.3f);
    glEnd();

    glutSwapBuffers();
}

void init() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    gluOrtho2D(-1, 1, -1, 1);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 700);
    glutCreateWindow("My Beautiful House Scene - Exactly Like Your Picture");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}