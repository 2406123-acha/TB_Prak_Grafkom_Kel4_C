#include <GL/freeglut.h> 
#include <cmath>
#include <iostream>

// Definisikan PI
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// --- Variabel Global untuk Interaksi ---
float cameraAngleX = 0.0f;
float cameraAngleY = 0.5f;
float cameraDistance = 10.0f;
int lastMouseX, lastMouseY;
bool isRotating = false;
float statueRotation = 0.0f; // Untuk animasi patung

// Placeholder ID Tekstur (Hanya untuk demonstrasi struktur texturing)
GLuint textureID_Floor = 1; 

// -----------------------------------------------------------------
// --- FUNGSI MATERIAL ---
// -----------------------------------------------------------------

// Mengatur material Matte (kurang atau tanpa specular highlight)
void setMaterialMatte(float r, float g, float b) {
    GLfloat mat_ambient[] = { r * 0.2f, g * 0.2f, b * 0.2f, 1.0f };
    GLfloat mat_diffuse[] = { r * 0.7f, g * 0.7f, b * 0.7f, 1.0f };
    GLfloat mat_specular[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    GLfloat mat_shininess[] = { 0.0f };

    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
}

// Mengatur material Shiny (memiliki specular highlight yang kuat)
void setMaterialShiny(float r, float g, float b, float shininess) {
    GLfloat mat_ambient[] = { r * 0.2f, g * 0.2f, b * 0.2f, 1.0f };
    GLfloat mat_diffuse[] = { r * 0.6f, g * 0.6f, b * 0.6f, 1.0f };
    GLfloat mat_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat mat_shininess[] = { shininess };

    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
}

// -----------------------------------------------------------------
// --- GAMBAR OBJEK ---
// -----------------------------------------------------------------

// Anggota 1: Arsitektur Ruang Galeri (Lantai menggunakan GL_QUADS untuk texturing)
void drawGalleryArchitecture() {
    
    // Lantai (Dibuat dari Quads untuk koordinat tekstur)
    setMaterialMatte(1.0f, 1.0f, 1.0f); // Material Putih (agar tekstur dominan)
    
    glEnable(GL_TEXTURE_2D);
    // Jika Anda menambahkan pemuatan tekstur di initGL, uncomment baris ini:
    // glBindTexture(GL_TEXTURE_2D, textureID_Floor); 
    
    glPushMatrix();
    glTranslatef(0.0f, -0.5f, 0.0f); 

    float floorSize = 15.0f;
    float halfSize = floorSize / 2.0f;
    float repeat = 5.0f; 

    glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f); // Normal ke atas (penting untuk pencahayaan)
        
        // Sisi atas lantai dengan koordinat tekstur (s, t)
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-halfSize, 0.0f, halfSize);
        glTexCoord2f(repeat, 0.0f); glVertex3f(halfSize, 0.0f, halfSize);
        glTexCoord2f(repeat, repeat); glVertex3f(halfSize, 0.0f, -halfSize);
        glTexCoord2f(0.0f, repeat); glVertex3f(-halfSize, 0.0f, -halfSize);
    glEnd();
    
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);
    
    // Dinding Belakang (Kubus diskala)
    setMaterialMatte(0.7f, 0.7f, 0.7f);
    glPushMatrix();
    glTranslatef(0.0f, 2.5f, -7.0f);
    glScalef(15.0f, 6.0f, 0.2f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Kolom Penyangga (Silinder)
    setMaterialMatte(0.5f, 0.5f, 0.5f);
    glPushMatrix();
    glTranslatef(-6.5f, 2.5f, -6.5f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glutSolidCylinder(0.3, 5.0, 30, 30);
    glPopMatrix();
}

// Anggota 2: Patung Utama (Alas, Torus Beranimasi, Bola)
void drawMainStatue() {
    setMaterialShiny(0.8f, 0.5f, 0.0f, 80.0f); // Emas Mengkilap

    // Alas Patung (Silinder)
    glPushMatrix();
    glTranslatef(0.0f, 0.25f, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glutSolidCylinder(0.8, 0.5, 30, 30);
    glPopMatrix();

    // Badan Patung (Torus)
    glPushMatrix();
    glTranslatef(0.0f, 1.0f, 0.0f);
    glRotatef(statueRotation, 0.0f, 1.0f, 0.0f); 
    glutSolidTorus(0.3, 0.8, 30, 30); 
    glPopMatrix();

    // Kepala Patung (Bola)
    glPushMatrix();
    glTranslatef(0.0f, 1.0f + 0.8f + 0.5f, 0.0f); 
    glScalef(0.7f, 0.7f, 0.7f); 
    glutSolidSphere(0.5, 30, 30);
    glPopMatrix();
}

// Anggota 3: Alat Pajangan & Perabotan (Podium & Lampu)
void drawDisplayEquipment() {
    // Podium 
    setMaterialMatte(0.4f, 0.2f, 0.1f); 
    glPushMatrix();
    glTranslatef(0.0f, 0.5f, 0.0f);
    glScalef(1.5f, 2.0f, 1.5f); 
    glutSolidCube(1.0);
    glPopMatrix();

    // Tiang Lampu 
    setMaterialShiny(0.9f, 0.9f, 0.9f, 50.0f); 
    glPushMatrix();
    glTranslatef(0.0f, 1.5f, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glutSolidCylinder(0.1, 4.0, 10, 10);
    glPopMatrix();

    // Kepala Lampu 
    setMaterialMatte(0.8f, 0.8f, 0.0f); 
    glPushMatrix();
    glTranslatef(0.0f, 4.0f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f); 
    glutSolidCone(0.5, 0.5, 20, 20); 
    glPopMatrix();
}

// Anggota 4: Lukisan dan Bingkai Dinding
void drawWallArt() {
    // Bingkai
    setMaterialShiny(0.3f, 0.3f, 0.1f, 30.0f);
    glPushMatrix();
    glScalef(0.1f, 3.0f, 2.0f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Kanvas
    setMaterialMatte(0.8f, 0.5f, 0.3f);
    glPushMatrix();
    glTranslated(0.05f, 0.0f, 0.0f);
    glScalef(0.02f, 2.8f, 1.8f);
    glutSolidCube(1.0);
    glPopMatrix();
}

// Setup Kamera Orbit
void setupCamera() {
    float camX = cameraDistance * cos(cameraAngleY) * sin(cameraAngleX);
    float camY = cameraDistance * sin(cameraAngleY);
    float camZ = cameraDistance * cos(cameraAngleY) * cos(cameraAngleX);

    // Batasan vertikal
    float maxY = M_PI / 2.0f - 0.01f;
    if (cameraAngleY > maxY) cameraAngleY = maxY;
    if (cameraAngleY < -maxY) cameraAngleY = -maxY;

    gluLookAt(camX, camY + 2.0f, camZ, 
              0.0, 1.0, 0.0,           
              0.0, 1.0, 0.0);          
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    setupCamera();

    // --- PENCERAHAN: LIGHT0 (Cahaya Umum) ---
    GLfloat light_position0[] = { 3.0f, 5.0f, 3.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, light_position0);

    // --- PENCERAHAN: LIGHT1 (Spotlight Fokus) ---
    // Diposisikan di atas patung yang berlokasi di (-3.0, 0.0, -3.0)
    GLfloat light_position1[] = { -3.0f, 6.0f, -3.0f, 1.0f }; 
    GLfloat light_direction1[] = { 0.0f, -1.0f, 0.0f }; // Arah ke bawah
    
    glLightfv(GL_LIGHT1, GL_POSITION, light_position1);
    glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, light_direction1);

    // Gambar Semua Objek
    
    // 1. ARSITEKTUR
    glPushMatrix();
    drawGalleryArchitecture();
    glPopMatrix();

    // 2. PATUNG UTAMA 
    glPushMatrix();
    glTranslatef(-3.0f, 0.0f, -3.0f); 
    drawMainStatue();
    glPopMatrix();

    // 3. PERALATAN (Podium)
    glPushMatrix();
    glTranslatef(3.0f, 0.0f, 3.0f); 
    drawDisplayEquipment();
    glPopMatrix();

    // 4. LUKISAN
    glPushMatrix();
    glTranslatef(0.0f, 2.5f, -6.8f); 
    drawWallArt();
    glPopMatrix();

    glutSwapBuffers();
}

void initGL() {
    glClearColor(0.2f, 0.2f, 0.3f, 1.0f); // Warna latar belakang 
    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);
    
    // --- Aktifkan Pencahayaan ---
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHT1); // Aktifkan Spotlight

    // Ambient Global (Cahaya minimum)
    GLfloat global_ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_ambient);

    // Pengaturan LIGHT0 (Cahaya Umum Putih)
    GLfloat light_diffuse0[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse0);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_diffuse0);

    // Pengaturan LIGHT1 (Spotlight Kuning Hangat)
    GLfloat light_diffuse1[] = { 0.8f, 0.8f, 0.7f, 1.0f };
    GLfloat light_specular1[] = { 0.9f, 0.9f, 0.8f, 1.0f };
    glLightfv(GL_LIGHT1, GL_DIFFUSE, light_diffuse1);
    glLightfv(GL_LIGHT1, GL_SPECULAR, light_specular1);
    
    // Parameter Spotlight
    glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, 45.0);  // Sudut kerucut
    glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, 10.0); // Intensitas falloff

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    // Catatan: Inisialisasi tekstur (glGenTextures, glBindTexture, glTexImage2D) 
    // akan ditempatkan di sini jika Anda menggunakan file gambar eksternal.
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float ratio = (float)w / (float)h;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, ratio, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
}

// Fungsi Animasi Patung
void idle() {
    statueRotation += 0.5f;
    if (statueRotation > 360.0f) statueRotation -= 360.0f;
    glutPostRedisplay();
}

// Mouse Down/Up
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            isRotating = true;
            lastMouseX = x;
            lastMouseY = y;
        } else {
            isRotating = false;
        }
    }
}

// Mouse Gerak (Rotasi Kamera)
void motion(int x, int y) {
    if (isRotating) {
        int dx = x - lastMouseX;
        int dy = y - lastMouseY;

        cameraAngleX += dx * 0.005f;
        cameraAngleY += dy * 0.005f;

        lastMouseX = x;
        lastMouseY = y;
        glutPostRedisplay();
    }
}


// --- FUNGSI UTAMA ---
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1000, 700);
    glutCreateWindow("Proyek Pameran Seni - Galeri 3D");

    initGL();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);

    glutMouseFunc(mouse);
    glutMotionFunc(motion);

    glutMainLoop();

    return 0;
}
