#include <gl/glut.h> 
 
float xPos = 0.0; 
float yPos = 0.0; 
 
void display() 
{ 
 glClear(GL_COLOR_BUFFER_BIT); 
 glColor3f(0.0, 1.0, 1.0); 
  
 glLoadIdentity(); 
  
 glTranslated(xPos, yPos, 0); 
  
 glBegin(GL_TRIANGLES); 
  glVertex2f(0.0, 0.0); 
  glVertex2f(10.0, 0.0); 
  glVertex2f(5.0, 10.0); 
 glEnd(); 
 glFlush(); 
} 
 
 
void myKeyboard(unsigned char key, int x, int y) 
{ 
 switch (key) 
 { 
  case 'd': 
   xPos += 1.0; 
   break; 
  case 'a': 
   xPos -= 1.0; 
   break; 
  case 'w': 
   yPos += 1.0; 
   break; 
  case 's': 
   yPos -= 1.0; 
   break; 
 } 
 glutPostRedisplay(); 
} 
 
void myinit (const char *title) 
{ 
 glutCreateWindow(title); 
 glutDisplayFunc(display); 
 glutKeyboardFunc(myKeyboard); 
  
 glMatrixMode(GL_PROJECTION); 
 gluOrtho2D(0.0, 50.0, 0.0, 50.0); 
 glMatrixMode(GL_MODELVIEW); 
 glClearColor(0.1, 0.1, 0.2, 1.0); 
 glColor3f(0.0, 0.0, 0.0); 
  
} 
 
int main(int argc, char *argv[]) 
{ 
 glutInit(&argc, argv); 
 glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB); 
 glutInitWindowPosition(500, 500); 
 myinit("2406123 - Aina Anatasya"); 
 glutMainLoop(); 
 return 0; 
}
