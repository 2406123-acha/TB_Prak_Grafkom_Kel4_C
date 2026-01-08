#include <gl/glut.h>

float angle = 0.0;
bool hidden = false;

void hiddenCarte();

void drawCartesius(){
	glColor3f(0.0, 0.0, 0.0);
	glBegin(GL_LINES);
	
	glVertex3f(-10.0, 0.0, 0.0);
	glVertex3f(10.0, 0.0, 0.0);
	
	glVertex3f(0.0, -10.0, 0.0);
	glVertex3f(0.0, 10.0, 0.0);
	
	glVertex3f(0.0, 0.0, -10.0);
	glVertex3f(0.0, 0.0, 10.0);
	glEnd();
}

void monitor(){
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glColor3f(0.0, 0.0, 0.0);
	
	glPushMatrix();
	glTranslatef(3.0, 1.0, 0.0);
	//glRotatef(angle, 0, 1, 1);
	//glScalef(0.5, 0.5, 0.5);
	hiddenCarte();
	glColor3ub(0, 0, 128);
	glutWireTorus(0.5, 1.5, 30, 30);	
	glutWireCone(1.0, 2.0, 30, 10);
	glPopMatrix();
	
	glutSwapBuffers();
	glutPostRedisplay();
	
	angle += 0.01;
}

void init3DProjection(void){
	glutCreateWindow("2406123 - Aina Anastasya");
	glutDisplayFunc(monitor);
	glClearColor(1.0, 1.0, 1.0, 1.0);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(45.0, 1.0, 0.1, 100.0);
	gluLookAt(0.0, 0.0, 10.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
	glMatrixMode(GL_MODELVIEW);
	glShadeModel(GL_FLAT);
	glEnable(GL_DEPTH_TEST);
	
	glRotatef(15.0, 0, 1, 1);
}

void myKeyboard(unsigned char key, int x, int y){
	switch (key){
		case 'c':
			hidden = !hidden;
			break;
	}
	glutPostRedisplay();	
}

void hiddenCarte(){
	if (hidden){
		drawCartesius();
	}
}

int main(int argv, char **argc){
	glutInit(&argv, argc);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
	glutInitWindowSize(400, 400);
	glutInitWindowPosition(100, 100);
	init3DProjection();
	glutKeyboardFunc(myKeyboard);
	glutMainLoop();
	return 0;
}

