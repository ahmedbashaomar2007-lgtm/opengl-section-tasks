#include <GL/freeglut.h>

float eyeX = -18, eyeY = 0;
int ticks = 0;

void drawCircle(float x, float y, float r) {
    glPushMatrix();
    glTranslatef(x, y, 0);

    GLUquadric* q = gluNewQuadric();
    gluSphere(q, r, 50, 50);
    gluDeleteQuadric(q);

    glPopMatrix();
}

void drawEye(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(1, 1.4, 1);

    drawCircle(0, 0, 4);

    glPopMatrix();
}

void init() {
    GLfloat lightDir[] = { 0.0f, 1.0f, 0.6f, 0.0f };
    GLfloat matAmbient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    GLfloat matDiffuse[] = { 0.17f, 0.17f, 0.17f, 1.0f };

    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_POSITION, lightDir);
    glMaterialfv(GL_FRONT, GL_AMBIENT, matAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, matDiffuse);
    glShadeModel(GL_SMOOTH);
}

void display() {
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    drawCircle(240, 135, 35);
    drawCircle(240, 12, 80);

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    glColor3f(1, 1, 1);
    drawEye(229 + eyeX, 135 + eyeY);
    drawEye(251 + eyeX, 135 + eyeY);

    glutSwapBuffers();
}

void timer(int value) {
    ticks++;
    if (ticks >= 120) ticks = 0;

    float targetX, targetY;

    if (ticks < 30) {
        targetX = -18;
        targetY = 0;
    } else if (ticks < 75) {
        targetX = 19;
        targetY = 0;
    } else {
        targetX = 12;
        targetY = 18;
    }

    eyeX += (targetX - eyeX) * 0.2;
    eyeY += (targetY - eyeY) * 0.2;

    glutPostRedisplay();
    glutTimerFunc(33, timer, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(960, 540);
    glutCreateWindow("GlSecTask4");

        glMatrixMode(GL_PROJECTION);
    gluPerspective(45, 16.0 / 9.0, 1, 600);
    glMatrixMode(GL_MODELVIEW);
    gluLookAt(240, 135, 326,  240, 135, 0,  0, 1, 0);
    init();

    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();
    return 0;
}
