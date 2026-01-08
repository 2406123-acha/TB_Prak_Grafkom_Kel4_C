#include <gl/glut.h>

float rotationAngle = 0.0;
bool hidden = false;

void myKeyboard(unsigned char key,int x,int y);
void init3DProjection(void);
void window();
void hiddenCarte();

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

void init3DProjection(void){
	glutCreateWindow("2406123 - Aina Anastasya");
	glutDisplayFunc(window);
	glClearColor(0.1, 0.1, 0.2, 1.0);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(45.0, 1.0, 0.1, 100.0);
	gluLookAt(0.0, 0.0, 10.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
	glMatrixMode(GL_MODELVIEW);
	glShadeModel(GL_FLAT);
	glEnable(GL_DEPTH_TEST);
	
	glRotatef(15.0, 0, 1, 1);
}

void drawCartesius(){
	glColor3f(0.0, 0.0, 0.0);
	glBegin(GL_LINES);
	
	glVertex3f(-50.0, 0.0, 0.0);
	glVertex3f(50.0, 0.0, 0.0);
	
	glVertex3f(0.0, -50.0, 0.0);
	glVertex3f(0.0, 50.0, 0.0);
	
	glVertex3f(0.0, 0.0, -50.0);
	glVertex3f(0.0, 0.0, 50.0);
	glEnd();
}

void window(){
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glColor3f(0.0, 1.0, 1.0);
	
	glPushMatrix();
	float x_positive = 1.0;
	float x_negative = -1.0;
	float y_positive = 1.0;
	float y_negative = -1.0;
	float z_positive = 1.0;
	float z_negative = -1.0;
	
	glRotatef(rotationAngle, 0, 1, 1);
	hiddenCarte();
	glColor3f(0.0, 1.0, 1.0);
	glBegin(GL_POLYGON);
	glVertex3f(x_negative, y_negative_z positif);
}
void monitor(){
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glColor3f(0.0, 1.0, 1.0);
	
	glPushMatrix();
	
	
	glutWireTorus(0.5, 1.5, 30, 30);
	//glutWireSphere(1.5, 30, 30);
	//glutWireTeapot(1.5);
	glutWireCone(1.0, 2.0, 30, 10);
	glPopMatrix();
	
	glutSwapBuffers();
	glutPostRedisplay();
	
	angle += 0.01;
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


