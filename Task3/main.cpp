#include <GL/freeglut.h>

float roofX = -130.0f;
float roofY = 40.0f;
float roofAngle = 35.0f;

void display()
{
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glPushMatrix();
    glTranslatef(roofX, roofY, 0.0f);
    glRotatef(roofAngle, 0.0f, 0.0f, 1.0f);
    glBegin(GL_TRIANGLES);
        glColor3f(1.0, 0.5, 0.0);
        glVertex2f(150, 50);
        glVertex2f(-150, 50);
        glVertex2f(0, 150);
    glEnd();
    glPopMatrix();

    glBegin(GL_TRIANGLES);

    glColor3f(1.0, 1.0, 0.0);
    glVertex2f(-100, 50);
    glVertex2f(100, 50);
    glVertex2f(100, -150);

    glColor3f(1.0, 1.0, 0.0);
    glVertex2f(-100, 50);
    glVertex2f(100, -150);
    glVertex2f(-100, -150);

    glColor3f(0.0, 1.0, 0.0);
    glVertex2f(-80, 0);
    glVertex2f(-40, 0);
    glVertex2f(-40, -40);

    glVertex2f(-80, 0);
    glVertex2f(-40, -40);
    glVertex2f(-80, -40);

    glColor3f(0.0, 1.0, 0.0);
    glVertex2f(40, 0);
    glVertex2f(80, 0);
    glVertex2f(80, -40);

    glVertex2f(40, 0);
    glVertex2f(80, -40);
    glVertex2f(40, -40);

    glColor3f(0.6, 0.2, 0.8);
    glVertex2f(-25, -60);
    glVertex2f(25, -60);
    glVertex2f(25, -150);

    glVertex2f(-25, -60);
    glVertex2f(25, -150);
    glVertex2f(-25, -150);

    glEnd();

    glutSwapBuffers();
}

void onkeypress(unsigned char key, int x, int y)
{
    switch (key) {
    case 'a':
    case 'A':
        roofAngle += 5.0f;
        break;
    case 'd':
    case 'D':
        roofAngle -= 5.0f;
        break;
    case 'c':
    case 'C':
        roofX = 0.0f;
        roofY = 0.0f;
        roofAngle = 0.0f;
        break;
    }
    glutPostRedisplay();
}

void onspecialkeypress(int key, int x, int y)
{
    switch (key) {
    case GLUT_KEY_LEFT:
        roofX -= 10.0f;
        break;
    case GLUT_KEY_RIGHT:
        roofX += 10.0f;
        break;
    case GLUT_KEY_UP:
        roofY += 10.0f;
        break;
    case GLUT_KEY_DOWN:
        roofY -= 10.0f;
        break;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowPosition(100, 100);
    glutInitWindowSize(600, 400);

    glutCreateWindow("GL_Sec_Task3");

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-300, 300, -200, 200);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glutDisplayFunc(display);
    glutKeyboardFunc(onkeypress);
    glutSpecialFunc(onspecialkeypress);

    glutMainLoop();

    return 0;
}
