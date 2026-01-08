#include <GL/freeglut.h>
#include <GL/gl.h>
#include <cmath>

// --- Definisi Warna ---
// Warna Karpet Hijau Meja
#define TABLE_COLOR_R 0.0
#define TABLE_COLOR_G 0.5
#define TABLE_COLOR_B 0.2
// Warna Kayu/Bantalan Cokelat
#define WOOD_COLOR_R 0.4
#define WOOD_COLOR_G 0.2
#define WOOD_COLOR_B 0.0

// Variabel untuk mengontrol kamera
GLfloat camX = 0.0f;
GLfloat camY = 3.0f;
GLfloat camZ = 6.0f;

// --- Fungsi Gambar Objek Anggota 1: Meja Poker ---
void drawPokerTable() {
    // 1. Permukaan Meja (Menggunakan Kubus yang dipipihkan)
    glPushMatrix();
        glColor3f(TABLE_COLOR_R, TABLE_COLOR_G, TABLE_COLOR_B); // Hijau karpet
        glTranslatef(0.0, 0.0, 0.0);
        glScalef(5.0, 0.1, 3.0); // Skala: Lebar 5, Tinggi 0.1, Kedalaman 3
        glutSolidCube(1.0);
    glPopMatrix();

    // 2. Kaki Meja (4 Buah Silinder)
    glColor3f(WOOD_COLOR_R, WOOD_COLOR_G, WOOD_COLOR_B); // Cokelat kayu
    float legRadius = 0.1;
    float legHeight = 1.5;

    // Kaki 1
    glPushMatrix();
        glTranslatef(2.3, -legHeight / 2.0, 1.3);
        glRotatef(90, 1.0, 0.0, 0.0); // Rotasi agar silinder berdiri tegak
        glutSolidCylinder(legRadius, legHeight, 10, 10);
    glPopMatrix();

    // Kaki 2
    glPushMatrix();
        glTranslatef(-2.3, -legHeight / 2.0, 1.3);
        glRotatef(90, 1.0, 0.0, 0.0);
        glutSolidCylinder(legRadius, legHeight, 10, 10);
    glPopMatrix();
    
    // ... Tambahkan dua kaki lagi untuk melengkapi (sebagai tugas pengembangan)
}

// --- Fungsi Gambar Objek Anggota 2: Tumpukan Chip Poker ---
void drawPokerChips() {
    glColor3f(1.0, 0.0, 0.0); // Chip Merah
    float chipRadius = 0.2;
    float chipHeight = 0.05;
    int numChips = 5; // Jumlah chip dalam tumpukan

    // Posisi tumpukan chip di atas meja
    glPushMatrix();
        glTranslatef(1.5, chipHeight * numChips / 2.0 + 0.05, 0.5); // Diposisikan di atas meja
        
        // Membuat tumpukan 5 chip
        for (int i = 0; i < numChips; ++i) {
            glPushMatrix();
                // Menggeser setiap chip sedikit ke atas
                glTranslatef(0.0, (float)i * chipHeight, 0.0);
                glRotatef(90, 1.0, 0.0, 0.0);
                glutSolidCylinder(chipRadius, chipHeight, 16, 1); // Silinder pipih
            glPopMatrix();
        }
    glPopMatrix();
    
    // ... Tambahkan Dealer Button (Silinder kecil) (sebagai tugas pengembangan)
}

// --- Fungsi Gambar Objek Anggota 3: Kartu Remi ---
void drawPlayingCard() {
    // Kartu Remi: Kubus yang sangat pipih (objek dasar)
    float cardWidth = 0.5;
    float cardHeight = 0.01;
    float cardDepth = 0.7;

    // Kartu 1 (Misalnya, King of Spades)
    glPushMatrix();
        glTranslatef(-1.0, cardHeight / 2.0 + 0.05, 0.5); // Di atas meja
        glRotatef(5, 0.0, 1.0, 0.0); // Sedikit rotasi agar terlihat 3D
        glColor3f(1.0, 1.0, 1.0); // Kartu Putih
        glScalef(cardWidth, cardHeight, cardDepth);
        glutSolidCube(1.0);
    glPopMatrix();
    
    // Kartu 2 (Misalnya, Ace of Hearts)
    glPushMatrix();
        glTranslatef(-1.5, cardHeight / 2.0 + 0.05, 0.5); // Di atas meja
        glRotatef(-10, 0.0, 1.0, 0.0); // Rotasi berbeda
        glColor3f(1.0, 1.0, 1.0); // Kartu Putih
        glScalef(cardWidth, cardHeight, cardDepth);
        glutSolidCube(1.0);
    glPopMatrix();
}

// --- Fungsi Gambar Objek Anggota 4: Pencahayaan & Lingkungan (Lampu Gantung) ---
void drawLightingFixture() {
    // 1. Lampu Gantung (Sphere)
    glPushMatrix();
        glTranslatef(0.0, 3.5, 0.0); // Posisi di atas meja
        glColor3f(1.0, 1.0, 0.5); // Warna kekuningan/lampu
        glutSolidSphere(0.5, 16, 16); // Bola sebagai lampu
    glPopMatrix();
    
    // 2. Tiang Penyangga (Kerucut/Cone)
    glPushMatrix();
        glTranslatef(0.0, 3.0, 0.0); // Tepat di bawah lampu
        glRotatef(90, 1.0, 0.0, 0.0);
        glColor3f(0.5, 0.5, 0.5); // Warna abu-abu metal
        glutSolidCone(0.1, 1.0, 10, 10); // Kerucut terbalik sebagai tiang
    glPopMatrix();
    
    // ... Tambahkan dinding ruangan (Kotak besar) (sebagai tugas pengembangan)
}

// --- Fungsi Tampilan Utama ---
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Mengatur posisi kamera
    gluLookAt(camX, camY, camZ, // Posisi Kamera
              0.0, 0.0, 0.0,    // Titik yang Dilihat
              0.0, 1.0, 0.0);    // Arah 'Atas'

    // --- Pemanggilan Fungsi Gambar Objek ---
    drawPokerTable();       // Anggota 1
    drawPokerChips();       // Anggota 2
    drawPlayingCard();      // Anggota 3
    drawLightingFixture();  // Anggota 4

    glutSwapBuffers();
}

// --- Fungsi Inisialisasi OpenGL ---
void init() {
    glClearColor(0.2, 0.2, 0.2, 1.0); // Latar belakang abu-abu gelap
    glEnable(GL_DEPTH_TEST); // Mengaktifkan pengujian kedalaman (untuk 3D)
    
    // Mengatur Mode Pencahayaan Sederhana (opsional, untuk tampilan lebih baik)
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    GLfloat light_pos[] = {0.0, 3.0, 1.0, 1.0};
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
    glEnable(GL_COLOR_MATERIAL); // Memungkinkan warna objek memengaruhi pencahayaan
}

// --- Fungsi Reshape (untuk responsif jendela) ---
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Menggunakan Perspektif 3D
    gluPerspective(45.0, (double)w / (double)h, 0.1, 100.0); 
    glMatrixMode(GL_MODELVIEW);
}

// --- Fungsi Utama (Main) ---
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Meja Poker 3D - OpenGL");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    // Tambahkan fungsi interaksi keyboard atau mouse di sini
    
    glutMainLoop();
    return 0;
}
