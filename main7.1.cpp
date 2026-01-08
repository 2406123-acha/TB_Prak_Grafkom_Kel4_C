#include <gl/glut.h>
#include <math.h>

float objects = 10.0;
float PI = 3.146;
float radius = 40.0;
float rotationAngle = 0.0;
float rotation = 0.0;
float aspect;

GLfloat light_position[] = {0.0, 20.0, 20.0, 1.0};

float rotasiMatahari = 0.0;
float orbitPlanet = 0.0;
float rotasiPlanet = 0.0;
float orbitBulan = 0.0;

void reshape(int w, int h){
	if (h == 0)
		h = 1;
	aspect = (float)w / (float)h;
	
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(45.0, aspect, 1.0, 200.0);
	gluLookAt(0.0, 30.0, 100.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
	
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void keyboard(unsigned char key, int x, int y){
	switch(key){
		case 27:
			exit(0);
			break;
        case 'w' :
            light_position[2] -= 2.0;
            break;
        case 's' :
            light_position[2] += 2.0;
            break;
        case 'd' :
            light_position[0] += 2.0;
            break;
        case 'a' :
            light_position[0] -= 2.0;
            break;
        case 'r': 
            light_position[0] = 0.0;
            light_position[1] = 20.0;
            light_position[2] = 20.0;
            break;
	}

    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glPushMatrix();
}

void display(){
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();

    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    
    glPushMatrix();
        glDisable(GL_LIGHTING); // Matikan pencahayaan untuk matahari
        glColor3f(1.0, 1.0, 0.0); // Warna kuning
        glRotatef(rotasiMatahari, 0.0, 1.0, 0.0); // Rotasi pada porosnya
        glutSolidSphere(10.0, 30, 30); // Gambar matahari
        glEnable(GL_LIGHTING); // Nyalakan lagi pencahayaan
    glPopMatrix();

	GLfloat mat_specular_planet[] = {1.0, 1.0, 1.0, 1.0}; // Kilau putih terang
    GLfloat mat_shininess_planet[] = {100.0}; // Sangat berkilau
    
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular_planet);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess_planet);
    
	glPushMatrix();
        // Transformasi 1: Orbit planet mengelilingi matahari
        glRotatef(orbitPlanet, 0.0, 1.0, 0.0);
        glTranslatef(40.0, 0.0, 0.0); // Jarak dari matahari

        // Simpan posisi planet ini untuk menggambar bulan
        glPushMatrix();
            // Transformasi 2: Rotasi planet pada porosnya
            glRotatef(rotasiPlanet, 0.0, 1.0, 0.2);
            
            glColor3f(0.0, 0.5, 1.0); // Warna planet (Biru)
            glutSolidSphere(4.0, 20, 20); // Gambar planet
        glPopMatrix(); // Kembali ke posisi planet (sebelum rotasi poros)
        
        // EKSPLORASI MATERIAL: Buat bulan menjadi ABU-ABU dan KUSAM
        GLfloat mat_specular_moon[] = {0.1, 0.1, 0.1, 1.0}; // Kilau redup
        GLfloat mat_shininess_moon[] = {5.0}; // Kusam

        glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular_moon);
        glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess_moon);

        // Transformasi 3: Orbit bulan mengelilingi planet
        glRotatef(orbitBulan, 0.0, 1.0, 0.0);
        glTranslatef(10.0, 0.0, 0.0); // Jarak dari planet
        
        glColor3f(0.7, 0.7, 0.7); // Warna bulan (Abu-abu)
        glutSolidSphere(1.5, 15, 15); // Gambar bulan

    glPopMatrix(); // Kembali ke pusat (0,0,0)


	glutSwapBuffers();
}


void idle(){
    rotasiMatahari += 0.1;
    orbitPlanet += 0.5;
    rotasiPlanet += 1.0;
    orbitBulan += 2.0;

    glutPostRedisplay(); // Meminta window untuk digambar ulang
}
	

void inisialisasi(){
    GLfloat light_diffuse[] = {1.0, 1.0, 1.0, 1.0};
	GLfloat light_ambient[] = {0.2, 0.2, 0.2, 1.0}; // Sedikit cahaya ambient
	GLfloat light_specular[] = {1.0, 1.0, 1.0, 1.0};

	glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
	glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
	glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
    // Posisi akan di-set di 'display' karena bisa berubah

    // --- EKSPLORASI CAHAYA BARU: Lampu 1 ---
    // Set properti untuk Lampu 1 (Lampu biru statis dari samping)
	GLfloat light1_diffuse[] = {0.0, 0.2, 0.8, 1.0}; // Warna biru
	GLfloat light1_ambient[] = {0.0, 0.0, 0.0, 1.0}; // Tidak ada ambient
	GLfloat light1_specular[] = {0.5, 0.5, 1.0, 1.0}; // Kilau kebiruan
	GLfloat light1_position[] = {-40.0, 10.0, 10.0, 1.0}; // Posisi statis

    // Terapkan properti ke Lampu 1
	glLightfv(GL_LIGHT1, GL_DIFFUSE, light1_diffuse);
	glLightfv(GL_LIGHT1, GL_AMBIENT, light1_ambient);
	glLightfv(GL_LIGHT1, GL_SPECULAR, light1_specular);
	glLightfv(GL_LIGHT1, GL_POSITION, light1_position);
    // --- AKHIR EKSPLORASI ---

	glEnable(GL_LIGHTING);   // Aktifkan sistem pencahayaan
	glEnable(GL_LIGHT0);      // Aktifkan Lampu 0
	glEnable(GL_LIGHT1);      // <-- BARU: Aktifkan Lampu 1

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL); // Objek bisa diwarnai dengan glColor
	glClearColor(0.0, 0.0, 0.0, 1.0); // Latar belakang hitam
    glShadeModel(GL_SMOOTH); // Goresan warna yang halus
}

int main(int argc, char **argv){
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	
    glutInitWindowSize(1000, 700); // <-- Menentukan ukuran window
    glutInitWindowPosition(100, 100); // (Opsional) Posisi window di layar

	glutCreateWindow("Eksplorasi Hierarki, Cahaya, Material");
	
    glutDisplayFunc(display);
	glutReshapeFunc(reshape);
	glutKeyboardFunc(keyboard);
    glutIdleFunc(idle); // <-- BARU: Memanggil fungsi 'idle' untuk animasi

	inisialisasi();
	glutMainLoop();
	return 0;
}
