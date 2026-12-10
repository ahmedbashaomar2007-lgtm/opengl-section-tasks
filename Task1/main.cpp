 #include <GL/freeglut.h>

void display()
{
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_TRIANGLES);

    glColor3f(0.0, 0.0, 1.0);

    glVertex3f(0.0,0.9,0.0);
    glColor3f(0.0, 0.0, 1.0);
    glVertex3f(0.0,-0.9,0.0);
    glColor3f(1.0, 0.0, 0.0);
    glVertex3f(0.9,0.0,0.0);




    glColor3f(0.0, 1.0, 0.0);

    glVertex3f(0.0,0.9,0.0);
    glColor3f(0.0, 0.0, 1.0);
    glVertex3f( 0.0,-0.9,0.0);
    glColor3f(1.0, 0.0, 0.0);
    glVertex3f( -0.9,0.0,0.0);


    glEnd();
    glutSwapBuffers();

}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowPosition(100, 100);
    glutInitWindowSize(600, 400);

    glutCreateWindow("Section Task:1");

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}
