#include <GL/glut.h>
#include <math.h>

#define PI 3.14159265

void init() {
    glClearColor(0.537f, 0.812f, 0.941f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1, 1, -1, 1);
}

void bintang() {
    glClear(GL_COLOR_BUFFER_BIT);
    const int points = 10;
    float radiusOuter = 0.5f;  
    float radiusInner = 0.2f;  
    float angleStep = 2 * PI / points;

    glBegin(GL_TRIANGLE_FAN);
        glColor3f(0.961f, 0.961f, 0.863f); 
        glVertex2f(0.0f, 0.0f);
        for (int i = 0; i <= points; i++) {
            float angle = i * angleStep;
            float radius = (i % 2 == 0) ? radiusOuter : radiusInner;
            if (i % 2 == 0) {
                glColor3f(1.0f, 0.4f, 0.8f); 
            } else {
                glColor3f(0.961f, 0.961f, 0.863f); 
            }
            float x = radius * sin(angle);
            float y = radius * cos(angle);
            glVertex2f(x, y);
        }
    glEnd();

    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(500, 500);
    glutCreateWindow("2406123 - Aina Anastasya - Bintang Gradasi Pink Rose & Beige");

    init();

    glutDisplayFunc(bintang);
    glutMainLoop();

    return 0;
}
