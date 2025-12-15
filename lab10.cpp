#include <GL/glut.h>

// ঘূর্ণনের জন্য ভেরিয়েবল
float angleX = 0.0f;
float angleY = 0.0f;
bool autoRotate = true;

void init() {
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);    // গাঢ় নীল-কালো ব্যাকগ্রাউন্ড
    glEnable(GL_DEPTH_TEST);                  // 3D এর জন্য ডেপ্থ টেস্ট চালু
}

void drawCube() {
    glBegin(GL_QUADS);

    // সামনের ফেস (লাল)
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(-1.0f, -1.0f,  1.0f);
    glVertex3f( 1.0f, -1.0f,  1.0f);
    glVertex3f( 1.0f,  1.0f,  1.0f);
    glVertex3f(-1.0f,  1.0f,  1.0f);

    // পেছনের ফেস (নীল)
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-1.0f, -1.0f, -1.0f);
    glVertex3f(-1.0f,  1.0f, -1.0f);
    glVertex3f( 1.0f,  1.0f, -1.0f);
    glVertex3f( 1.0f, -1.0f, -1.0f);

    // উপরের ফেস (সবুজ)
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-1.0f,  1.0f, -1.0f);
    glVertex3f(-1.0f,  1.0f,  1.0f);
    glVertex3f( 1.0f,  1.0f,  1.0f);
    glVertex3f( 1.0f,  1.0f, -1.0f);

    // নিচের ফেস (হলুদ)
    glColor3f(1.0f, 1.0f, 0.0f);
    glVertex3f(-1.0f, -1.0f, -1.0f);
    glVertex3f( 1.0f, -1.0f, -1.0f);
    glVertex3f( 1.0f, -1.0f,  1.0f);
    glVertex3f(-1.0f, -1.0f,  1.0f);

    // ডান ফেস (ম্যাজেন্টা)
    glColor3f(1.0f, 0.0f, 1.0f);
    glVertex3f( 1.0f, -1.0f, -1.0f);
    glVertex3f( 1.0f,  1.0f, -1.0f);
    glVertex3f( 1.0f,  1.0f,  1.0f);
    glVertex3f( 1.0f, -1.0f,  1.0f);

    // বাম ফেস (সায়ান)
    glColor3f(0.0f, 1.0f, 1.0f);
    glVertex3f(-1.0f, -1.0f, -1.0f);
    glVertex3f(-1.0f, -1.0f,  1.0f);
    glVertex3f(-1.0f,  1.0f,  1.0f);
    glVertex3f(-1.0f,  1.0f, -1.0f);

    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // ক্যামেরা সেট করা
    gluLookAt(3, 3, 5,   // ক্যামেরা কোথায়
              0, 0, 0,   // কোথায় তাকাচ্ছে
              0, 1, 0);  // উপরের দিক

    // ঘূর্ণন প্রয়োগ করা
    glRotatef(angleX, 1.0f, 0.0f, 0.0f);
    glRotatef(angleY, 0.0f, 1.0f, 0.0f);

    drawCube();

    glutSwapBuffers();
}

void timer(int value) {
    if (autoRotate) {
        angleY += 1.5f;
        if (angleY > 360) angleY -= 360;
        angleX += 0.8f;
        if (angleX > 360) angleX -= 360;
    }
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);  // ~60 FPS
}

void keyboard(unsigned char key, int x, int y) {
    if (key == ' ') autoRotate = !autoRotate;  // স্পেস চাপলে ঘোরা থামবে/চালু হবে
    if (key == 27) exit(0);                    // ESC দিয়ে বন্ধ
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0f, (float)w / h, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 700);
    glutCreateWindow("3D Rotating Colorful Cube - Beautiful!");

    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}