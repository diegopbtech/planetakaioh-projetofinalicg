#include <GL/glut.h>
#include <math.h>

#define PI 3.14159265

float raio = 5.0; // raio do planeta

// camera
float camAngulo = 35.0, camAltura = 12.0, camDistancia = 20.0;

// posicao do sol em volta do planeta em graus
float angSol = 40.0;

GLUquadric *quad;

#include <stdlib.h>   // rand() da textura

int texturas = 1;    // tecla t
float tempo = 0.0;   // tempo total em segundos, usado nas ondas
GLuint texGrama;

// Textura de grama: verde com pontinhos claros e escuros sorteados.
// O mipmap evita o serrilhado quando a textura e vista de longe.
void criaTextura()
{
    static unsigned char img[128][128][3];
    for (int i = 0; i < 128; i++)
        for (int j = 0; j < 128; j++) {
            int v = rand() % 60;
            img[i][j][0] = 170 + v;
            img[i][j][1] = 195 + v;
            img[i][j][2] = 140 + v;
        }

    glGenTextures(1, &texGrama);
    glBindTexture(GL_TEXTURE_2D, texGrama);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, 128, 128, GL_RGB, GL_UNSIGNED_BYTE, img);
}

// liga a textura de grama (se a tecla t nao desligou)
void ligaTextura()
{
    if (texturas) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texGrama);
    }
}

// Mar de nuvens: uma malha grande que sobe e desce com senos.
// A cor muda com a altura: mais clara em cima das ondas.
// A malha vai longe para a borda ficar no horizonte.
void desenhaNuvens()
{
    glNormal3f(0, 1, 0);
    for (int i = -100; i < 100; i++) {
        glBegin(GL_QUAD_STRIP);
        for (int j = -100; j <= 100; j++) {
            for (int k = 1; k >= 0; k--) {
                float x = (i + k) * 4, z = j * 4;
                float onda = 0.5 * sin(x * 0.15 + tempo) + 0.4 * sin(z * 0.2);
                glColor3f(1, 0.75 + 0.15 * onda, 0.3 + 0.2 * onda);
                glVertex3f(x, -9 + onda, z);
            }
        }
        glEnd();
    }
}

// passeio da camera pela curva de Bezier

int passeio = 0;        // tecla c
float tPasseio = 0.0;   // posicao da camera na curva (0 a 4)

// Curva do passeio da camera: 4 curvas de Bezier cubicas.
// O ultimo ponto de cada uma e o primeiro da proxima, e o ponto antes e o
// ponto depois da emenda ficam na mesma reta, para a camera nao dar tranco.
float curva[4][4][3] = {
    { { 17, 2, 4 },      { 16.2, 3.2, 8.3 },    { 3.3, 12.3, 10.2 },   { -2, 11, 10 } },
    { { -2, 11, 10 },    { -7.3, 9.8, 9.8 },    { -15.8, -4.3, 7.3 },  { -15, -5.5, 3 } },
    { { -15, -5.5, 3 },  { -14.2, -6.7, -1.3 }, { -2.3, 2.8, -16.2 },  { 3, 4, -16 } },
    { { 3, 4, -16 },     { 8.3, 5.3, -15.8 },   { 17.8, 0.8, -0.3 },   { 17, 2, 4 } },
};

// ponto da curva de Bezier: B(u) = (1-u)^3 P0 + 3u(1-u)^2 P1 + 3u^2(1-u) P2 + u^3 P3
void pontoDaCurva(float t, float p[3])
{
    int s = (int)t;
    float u = t - s, v = 1 - u;
    for (int k = 0; k < 3; k++)
        p[k] = v * v * v * curva[s][0][k] + 3 * u * v * v * curva[s][1][k]
             + 3 * u * u * v * curva[s][2][k] + u * u * u * curva[s][3][k];
}

float inclinacao = 20.0;   // o planeta fica um pouco torto, como no desenho
int zbuffer = 1;           // tecla z

// Posição da estrada: lat 90 = topo, lat 0 = equador
void naSuperficie(float lat, float lon)
{
    glRotatef(lon, 0, 1, 0);
    glRotatef(90 - lat, 1, 0, 0);
    glTranslatef(0, raio, 0);
}

// Estrada branca em volta do equador
void desenhaEstrada()
{
    float largura = 0.1;
    // Offset de altura para evitar z-fighting com a esfera
    float r = raio + 0.05;

    glColor3f(0.97, 0.96, 0.9);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= 200; i++) {
        float a = 2 * PI * i / 200;
        glNormal3f(sin(a), 0, cos(a));
        glVertex3f(r * sin(a), r * sin(largura), r * cos(a));
        glVertex3f(r * sin(a), -r * sin(largura), r * cos(a));
    }
    glEnd();
}

// Circulo achatado virado para +x (porta e janelas)
void desenhaCirculo(float altura, float largura)
{
    glNormal3f(1, 0, 0);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++) {
        float a = 2 * PI * i / 20;
        glVertex3f(0, altura * sin(a), largura * cos(a));
    }
    glEnd();
}

// Casa: domo laranja com porta e janelas
void desenhaCasa(float tamanho)
{
    glPushMatrix();
    glScalef(tamanho, tamanho * 0.85, tamanho);

    // Domo: uma esfera com a metade de baixo enterrada no planeta
    glColor3f(1, 0.6, 0.25);
    gluSphere(quad, 1, 24, 16);

    // Porta
    glPushMatrix();
    glRotatef(22, 0, 0, 1);
    glTranslatef(1.01, 0, 0);
    glColor3f(0.45, 0.22, 0.12);
    desenhaCirculo(0.32, 0.22);
    glPopMatrix();

    // Janelas
    glColor3f(0.25, 0.35, 0.5);
    for (int lado = -1; lado <= 1; lado += 2) {
        glPushMatrix();
        glRotatef(lado * 55, 0, 1, 0);
        glRotatef(35, 0, 0, 1);
        glTranslatef(1.01, 0, 0);
        desenhaCirculo(0.13, 0.13);
        glPopMatrix();
    }
    glPopMatrix();
}

// Arvore: tronco e copa
void desenhaArvore(float tamanho)
{
    glPushMatrix();
    glScalef(tamanho, tamanho, tamanho);

    // Tronco
    glColor3f(0.5, 0.32, 0.18);
    glPushMatrix();
    glRotatef(-90, 1, 0, 0);
    gluCylinder(quad, 0.13, 0.08, 1.1, 12, 1);
    glPopMatrix();

    // Copa: varias esferas juntas
    glColor3f(0.3, 0.68, 0.3);
    glPushMatrix(); glTranslatef(0, 1.25, 0);       gluSphere(quad, 0.55, 16, 12); glPopMatrix();
    glPushMatrix(); glTranslatef(0.45, 1.0, 0.1);   gluSphere(quad, 0.42, 16, 12); glPopMatrix();
    glPushMatrix(); glTranslatef(-0.45, 1.05, -0.1); gluSphere(quad, 0.44, 16, 12); glPopMatrix();
    glPushMatrix(); glTranslatef(0.1, 1.1, 0.45);   gluSphere(quad, 0.4, 16, 12);  glPopMatrix();
    glPushMatrix(); glTranslatef(-0.1, 1.0, -0.45); gluSphere(quad, 0.4, 16, 12);  glPopMatrix();
    glPushMatrix(); glTranslatef(0, 1.65, 0);       gluSphere(quad, 0.38, 16, 12); glPopMatrix();

    glPopMatrix();
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key) {
    case 'z': zbuffer = !zbuffer; break;
    case 't': texturas = !texturas; break;
    case 'c': passeio = !passeio; break;
    }
}

float angCarro = 0.0;   // onde o carro esta na estrada
float angRoda = 0.0;

// Roda: pneu com calota, gira com angRoda
void desenhaRoda()
{
    glPushMatrix();
    glRotatef(angRoda, 0, 0, 1);
    glTranslatef(0, 0, -0.04);
    glColor3f(0.1, 0.1, 0.1);
    gluCylinder(quad, 0.1, 0.1, 0.08, 12, 1);
    glColor3f(0.8, 0.8, 0.8);   // calota com 6 lados, para ver a roda girando
    gluDisk(quad, 0, 0.1, 6, 1);
    glTranslatef(0, 0, 0.08);
    gluDisk(quad, 0, 0.1, 6, 1);
    glPopMatrix();
}

// Carro: corpo, cabine e 4 rodas
void desenhaCarro()
{
    glPushMatrix();
    glTranslatef(0, 0.29, 0);   // sobe o carro para as rodas ficarem em cima da estrada

    glColor3f(0.55, 0.78, 0.95);
    glPushMatrix();
    glScalef(0.48, 0.16, 0.26);
    gluSphere(quad, 1, 20, 14);
    glPopMatrix();

    glColor3f(0.25, 0.4, 0.6);
    glPushMatrix();
    glTranslatef(-0.05, 0.1, 0);
    glScalef(0.22, 0.15, 0.2);
    gluSphere(quad, 1, 16, 12);
    glPopMatrix();

    glPushMatrix(); glTranslatef(0.28, -0.13, 0.24);   desenhaRoda(); glPopMatrix();
    glPushMatrix(); glTranslatef(0.28, -0.13, -0.24);  desenhaRoda(); glPopMatrix();
    glPushMatrix(); glTranslatef(-0.28, -0.13, 0.24);  desenhaRoda(); glPopMatrix();
    glPushMatrix(); glTranslatef(-0.28, -0.13, -0.24); desenhaRoda(); glPopMatrix();

    glPopMatrix();
}

int mouseX, mouseY;   // Ultima posicao do mouse

// Atualizando angulos a cada animacao
void idle()
{
    static int antes = 0;
    int agora = glutGet(GLUT_ELAPSED_TIME);
    float dt = (agora - antes) / 1000.0;
    antes = agora;
    if (dt > 0.1) dt = 0.1;

    angSol += 6 * dt; // O sol gira
	angCarro += 12 * dt; // O carro anda
	angRoda -= 12 * dt * raio / 0.1; // A roda gira o quanto o carro andou
	tempo += dt; // O movimento das nuvens
	if (passeio) {
        tPasseio += 0.12 * dt;
        if (tPasseio >= 4) tPasseio -= 4;
    }
    glutPostRedisplay();
}

// Configurando as setas para movimentar a camera
void setas(int key, int x, int y)
{
    if (key == GLUT_KEY_UP && camDistancia > 9) camDistancia--;
    if (key == GLUT_KEY_DOWN && camDistancia < 60) camDistancia++;
}

// Pegando o clique do mouse
void mouse(int botao, int estado, int x, int y)
{
    mouseX = x;
    mouseY = y;
}

// Arrastar o mouse gira a camera
void motion(int x, int y)
{
    camAngulo -= (x - mouseX) * 0.4;
    camAltura += (y - mouseY) * 0.4;
    if (camAltura > 85) camAltura = 85;
    if (camAltura < -20) camAltura = -20;
    mouseX = x;
    mouseY = y;
}

// Planeta: esfera verde
void desenhaPlaneta()
{
    glColor3f(0.55, 0.88, 0.38);
    ligaTextura();
    glPushMatrix();
    glRotatef(-90, 1, 0, 0);   // deixa os polos da esfera no eixo y
    gluSphere(quad, raio, 80, 60);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);
}

// Bola amarela no lugar da luz 0
void desenhaSol(float x, float y, float z)
{
    glDisable(GL_LIGHTING);
    glColor3f(1, 0.95, 0.55);
    glPushMatrix();
    glTranslatef(x, y, z);
    gluSphere(quad, 1.4, 20, 16);
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

void init()
{
    quad = gluNewQuadric();
    gluQuadricTexture(quad, GL_TRUE);

    glClearColor(1, 0.74, 0.9, 1);   // ceu rosa
    glEnable(GL_DEPTH_TEST);

    // iluminacao: sol (luz 0) com componente ambiente rosada, da cor do ceu
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    GLfloat ambiente[] = { 0.25, 0.15, 0.22, 1 };
    GLfloat sol[] = { 1, 0.96, 0.88, 1 };
    GLfloat brilho[] = { 0.6, 0.6, 0.6, 1 };
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, sol);
    glLightfv(GL_LIGHT0, GL_SPECULAR, brilho);

    // o glColor vira a cor do material
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    GLfloat especular[] = { 0.25, 0.25, 0.25, 1 };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, especular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 30);
    glEnable(GL_NORMALIZE);   // por causa dos glScalef

    criaTextura();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	if (zbuffer) glEnable(GL_DEPTH_TEST);
    else glDisable(GL_DEPTH_TEST);

    // camera em volta do planeta, olhando para o centro
    glLoadIdentity();
    float ang = camAngulo * PI / 180, alt = camAltura * PI / 180;
    float olho[3] = { camDistancia * cos(alt) * sin(ang), camDistancia * sin(alt), camDistancia * cos(alt) * cos(ang) };
    if (passeio) pontoDaCurva(tPasseio, olho); //camera segue a curva
    gluLookAt(olho[0], olho[1], olho[2], 0, 0, 0, 0, 1, 0);

    // sol em volta do planeta (luz posicional, w = 1)
    float a = angSol * PI / 180;
    GLfloat posSol[] = { 30 * cos(a), 16 + 6 * sin(a), 30 * sin(a), 1 };
    glLightfv(GL_LIGHT0, GL_POSITION, posSol);
    desenhaSol(posSol[0], posSol[1], posSol[2]);

    desenhaNuvens();

	// Tudo fica preso ao planeta inclinado
	glPushMatrix();
    glRotatef(inclinacao, 0, 0, 1);

    desenhaPlaneta();

	// estrada, casas e arvores
    desenhaEstrada();

    glPushMatrix(); naSuperficie(66, 10); glRotatef(-60, 0, 1, 0);  desenhaCasa(0.8);  glPopMatrix();
    glPushMatrix(); naSuperficie(58, 62); glRotatef(-110, 0, 1, 0); desenhaCasa(0.65); glPopMatrix();

    // arvores (latitude, longitude, tamanho)
    float arvores[10][3] = {
        { 72, -60, 1 }, { 50, 140, 0.9 }, { 30, -110, 0.8 }, { 35, 40, 0.75 }, { -25, 70, 0.9 },
        { -70, 200, 1.1 }, { -50, 10, 0.8 }, { -35, -120, 0.85 }, { 25, 175, 0.7 }, { -15, -30, 0.7 },
    };

    for (int i = 0; i < 10; i++) {
        glPushMatrix();
        naSuperficie(arvores[i][0], arvores[i][1]);
        desenhaArvore(arvores[i][2]);
        glPopMatrix();
    }

	glPushMatrix();
    naSuperficie(0, angCarro);
    desenhaCarro();
    glPopMatrix();

	// fecha o planeta inclinado
    glPopMatrix();

    glutSwapBuffers();
}

// projecao em perspectiva (far = 1000 para enxergar bem longe)
void reshape(int w, int h)
{
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(50, (float)w / h, 0.5, 1000);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1000, 750);
    glutCreateWindow("Planeta do Kaio");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);
    glutSpecialFunc(setas);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
	glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}
