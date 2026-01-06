#include <GL/glut.h>
#include <math.h>

/* === PROTOTYPE === */
void reshape(int w, int h);
void drawBench();
float benchPosX = 0.0f; // posisi bangku kiri-kanan
float lampAngle = 0.0f;   // sudut rotasi lampu
float camX = 8.0f, camY = 6.0f, camZ = 15.0f;
bool lampOn = true;      // status lampu hidup / mati
float lampIntensity = 1.0f; // intensitas cahaya
float treeScale = 1.0f; // skala pohon


void init() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);   
    glEnable(GL_LIGHT0);    
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glClearColor(0.1f, 0.2f, 0.4f, 1.0f);
}

void drawBench() {

    // Dudukan
    glColor3f(0.6f, 0.3f, 0.1f);
    glPushMatrix();
        glTranslatef(0.0f, 0.4f, 0.0f);
        glScalef(2.0f, 0.2f, 0.6f);
        glutSolidCube(1.0);
    glPopMatrix();

    // Sandaran
    glPushMatrix();
        glTranslatef(0.0f, 0.7f, -0.25f);
        glScalef(2.0f, 0.5f, 0.1f);
        glutSolidCube(1.0);
    glPopMatrix();

    // Kaki
    glColor3f(0.2f, 0.2f, 0.2f);
    float x[4] = {-0.9f, 0.9f, -0.9f, 0.9f};
    float z[4] = {0.25f, 0.25f, -0.25f, -0.25f};

    for (int i = 0; i < 4; i++) {
        glPushMatrix();
            glTranslatef(x[i], 0.2f, z[i]);
            glScalef(0.1f, 0.4f, 0.1f);
            glutSolidCube(1.0);
        glPopMatrix();
    }
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'r':   // geser ke kanan
            benchPosX += 0.2f;
            break;

        case 'l':   // geser ke kiri
            benchPosX -= 0.2f;
            break;
           
        case 'm':   // rotasi kiri
            lampAngle += 5.0f;
            break;
        case 'n':   // rotasi kanan
            lampAngle -= 5.0f;
            break;
        case 'w':
			camZ -= 0.5f;
			break;
		case 's':
			camZ += 0.5f;
			break;
		case 'a':
			camX -= 0.5f;
		break;
		case 'd':
			camX += 0.5f;
		break;
		case 'q':
			camY += 0.5f;
		break;
		case 'e':
			camY -= 0.5f;
		break;
		case 'o':   // MATIKAN lampu
		    lampOn = false;
		    break;
		case 'i':   // HIDUPKAN lampu
		    lampOn = true;
		    break;
		case 'h':   // BESARKAN pohon
		  treeScale += 0.1f;
		    break;
		
		case 'j':   // KECILKAN pohon
		    if (treeScale > 0.2f)  // biar tidak hilang
		        treeScale -= 0.1f;
		    break;
		        case 27:    // ESC untuk keluar
		            exit(0);
		    }
		
		    glutPostRedisplay(); // render ulang
		}


void drawLamp() {
    // Tiang lampu
    glColor3f(0.2f, 0.2f, 0.2f);
    glPushMatrix();
    glScalef(0.15f, 2.0f, 0.15f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Bola lampu
glColor3f(1.0f, 1.0f, 0.6f);
glPushMatrix();
glTranslatef(0.0f, 1.1f, 0.0f);
glutSolidSphere(0.25, 20, 20);
glPopMatrix();

}

void drawGround() {
    glColor3f(0.2f, 0.8f, 0.2f); // hijau rumput
    glPushMatrix();
    glTranslatef(0.0f, -0.01f, 0.0f);
glScalef(10.0f, 0.02f, 10.0f);
    glutSolidCube(1.0);
    glPopMatrix();
}

    // ===== BATANG =====
  void drawTree() {
    // ===== BATANG =====
    glColor3f(0.5f, 0.25f, 0.1f);
    glPushMatrix();
    glScalef(0.3f, 1.6f, 0.3f);
    glutSolidCube(1.0);
    glPopMatrix();

    // ===== DAUN (RIMBUN - DODECAHEDRON) =====
    glColor3f(0.1f, 0.75f, 0.25f);

    // ===== LAPISAN BAWAH =====
    float y1 = 1.3f;
    float s1 = 0.45f;

    float pos1[8][3] = {
        { 0.0f, y1,  0.0f},
        { 0.4f, y1,  0.0f},
        {-0.4f, y1,  0.0f},
        { 0.0f, y1,  0.4f},
        { 0.0f, y1, -0.4f},
        { 0.3f, y1,  0.3f},
        {-0.3f, y1,  0.3f},
        {-0.3f, y1, -0.3f}
    };

    for(int i = 0; i < 8; i++) {
        glPushMatrix();
        glTranslatef(pos1[i][0], pos1[i][1], pos1[i][2]);
        glScalef(s1, s1, s1);
        glutSolidDodecahedron();
        glPopMatrix();
    }

    // ===== LAPISAN TENGAH =====
    float y2 = 1.8f;
    float s2 = 0.35f;

    float pos2[5][3] = {
        { 0.0f, y2, 0.0f},
        { 0.3f, y2, 0.2f},
        {-0.3f, y2, 0.2f},
        { 0.2f, y2, -0.3f},
        {-0.2f, y2, -0.3f}
    };

    for(int i = 0; i < 5; i++) {
        glPushMatrix();
        glTranslatef(pos2[i][0], pos2[i][1], pos2[i][2]);
        glScalef(s2, s2, s2);
        glutSolidDodecahedron();
        glPopMatrix();
    }

    // ===== LAPISAN ATAS =====
    float y3 = 2.2f;
    float s3 = 0.25f;

    glPushMatrix();
    glTranslatef(0.0f, y3, 0.0f);
    glScalef(s3, s3, s3);
    glutSolidDodecahedron();
    glPopMatrix();
}


void drawGate() {

    // ===== TIANG KIRI =====
    glColor3f(0.6f, 0.6f, 0.6f);
    glPushMatrix();
        glTranslatef(-0.8f, 1.0f, 0.0f);
        glScalef(0.3f, 2.0f, 0.3f);
        glutSolidCube(1.0);
    glPopMatrix();

    // ===== TIANG KANAN =====
    glPushMatrix();
        glTranslatef(0.8f, 1.0f, 0.0f);
        glScalef(0.3f, 2.0f, 0.3f);
        glutSolidCube(1.0);
    glPopMatrix();

    // ===== PALANG ATAS =====
    glPushMatrix();
        glTranslatef(0.0f, 2.1f, 0.0f);
        glScalef(2.0f, 0.3f, 0.3f);
        glutSolidCube(1.0);
    glPopMatrix();
}


void setupLampLight() {
    if (!lampOn) {
        glDisable(GL_LIGHT0);
        return;
    }

    glEnable(GL_LIGHT0);

    GLfloat lightPos[] = { 2.0f, 1.3f, 0.2f, 1.0f }; // posisi sama dengan lampu
    GLfloat ambient[]  = { 0.2f, 0.2f, 0.2f, 1.0f };
    GLfloat diffuse[]  = { lampIntensity, lampIntensity, 0.8f, 1.0f };
    GLfloat specular[] = { lampIntensity, lampIntensity, 0.8f, 1.0f };

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
}




/* === DISPLAY === */
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(camX, camY, camZ, 0, 0, 0, 0, 1, 0);
    setupLampLight();


    // === ROTASI SEMUA OBJEK SEKALI SAJA ===
    glPushMatrix();
        glRotatef(lampAngle, 0.0f, 1.0f, 0.0f);

        drawGround();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 3.0f);
            drawGate();
        glPopMatrix();

       glPushMatrix();
    glTranslatef(-2.0f, 0.2f, 0.2f);
    glScalef(treeScale, treeScale, treeScale); // SCALE DARI KEYBOARD
    drawTree();
glPopMatrix();


        glPushMatrix();
            glTranslatef(benchPosX, 0.0f, 0.0f);
            drawBench();
        glPopMatrix();

        glPushMatrix();
            glTranslatef(2.0f, 0.2f, 0.2f);
            drawLamp();
        glPopMatrix();

    glPopMatrix(); // AKHIR ROTASI

    glutSwapBuffers();
}

/* === RESHAPE === */
void reshape(int w, int h) {
    if (h == 0) h = 1;
    float ratio = (float)w / h;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, ratio, 1.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
}

/* === MAIN === */
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Scene Taman 3D - Transformasi");

    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
   
glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
