#include <GL/freeglut.h>

void display()
{
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_TRIANGLES);

    //الروف
    glColor3f(1.0,0.0,0.0);

    glVertex2f(150,50);
    glVertex2f(-150,50);
    glVertex2f(0, 150);


    //جسم البيت
    glColor3f(0.0, 1.0, 1.0);

    glVertex2f(-100, 50);
    glVertex2f(100, 50);
    glVertex2f(100, -150);


    glColor3f(0.0, 1.0, 1.0);

    glVertex2f(-100, 50);
    glVertex2f(100, -150);
    glVertex2f(-100, -150);



   //شباك1
   glColor3f(0.0, 0.0, 0.0);


   glVertex2f(-80, 0);
   glVertex2f(-40, 0);
   glVertex2f(-40, -40);


   glVertex2f(-80, 0);
   glVertex2f(-40, -40);
   glVertex2f(-80, -40);


   //شباك2
   glColor3f(0.0, 0.0, 0.0);


   glVertex2f(40, 0);
   glVertex2f(80, 0);
   glVertex2f(80, -40);


   glVertex2f(40, 0);
   glVertex2f(80, -40);
   glVertex2f(40, -40);


   //الباب
   glColor3f(0.5, 0.25, 0.0);


   glVertex2f(-25, -60);
   glVertex2f(25, -60);
   glVertex2f(25, -150);


   glVertex2f(-25, -60);
   glVertex2f(25, -150);
   glVertex2f(-25, -150);

    glEnd();

    glutSwapBuffers();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowPosition(100, 100);
    glutInitWindowSize(600, 400);

    glutCreateWindow("GL_Sec_Task2");

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-300, 300, -200, 200);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}
