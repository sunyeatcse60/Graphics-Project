#include <GL/glut.h>

// plot only LEFT SIDE points of a circle
void plotLeftHalf(int xc, int yc, int x, int y) {
    if (xc + x < xc) glVertex2i(xc + x, yc + y);
    if (xc - x < xc) glVertex2i(xc - x, yc + y);
    if (xc + x < xc) glVertex2i(xc + x, yc - y);
    if (xc - x < xc) glVertex2i(xc - x, yc - y);

    if (xc + y < xc) glVertex2i(xc + y, yc + x);
    if (xc - y < xc) glVertex2i(xc - y, yc + x);
    if (xc + y < xc) glVertex2i(xc + y, yc - x);
    if (xc - y < xc) glVertex2i(xc - y, yc - x);
}

// normal full 8-way symmetry
void plotFull(int xc, int yc, int x, int y) {
    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + x, yc - y);
    glVertex2i(xc - x, yc - y);

    glVertex2i(xc + y, yc + x);
    glVertex2i(xc - y, yc + x);
    glVertex2i(xc + y, yc - x);
    glVertex2i(xc - y, yc - x);
}

// Mid-Point Circle
void midCircle(int xc, int yc, int r, bool leftOnly) {
    int x = 0, y = r;
    int d = 1 - r;

    glBegin(GL_POINTS);

    if (!leftOnly) plotFull(xc, yc, x, y);
    else plotLeftHalf(xc, yc, x, y);

    while (x < y) {
        x++;
        if (d < 0) d += 2 * x + 1;
        else {
            y--;
            d += 2 * (x - y) + 1;
        }

        if (!leftOnly) plotFull(xc, yc, x, y);
        else plotLeftHalf(xc, yc, x, y);
    }

    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    int xc = 0, yc = 0;
    int R = 200;
    int shift = 60;     // cut circle shift
    int thick = 30;     // thickness

    glPointSize(3);

    // YELLOW OUTER HALF (left side only)
    glColor3f(1.0, 1.0, 0.0);
    for (int r = R - thick; r <= R; r++) {
        midCircle(xc, yc, r, true);
    }

    // BLACK CUTTING SIDE (full circle)
    glColor3f(0.0, 0.0, 0.0);
    for (int r = R - thick; r <= R; r++) {
        midCircle(xc + shift, yc, r, false);
    }

    glFlush();
}

void init() {
    glClearColor(0, 0, 0, 1);
    gluOrtho2D(-400, 400, -400, 400);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Single Beautiful Half-Moon");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
