#include <GL/glut.h>
#include <math.h>

#define PI 3.14159265

float raio = 5.0;          // raio do planeta

// camera
float camAngulo = 35.0, camAltura = 12.0, camDistancia = 20.0;

// posicao do sol em volta do planeta em graus
float angSol = 40.0;

GLUquadric *quad;

int mouseX, mouseY;   // ultima posicao do mouse

// atualiza os angulos a cada quadro(animação)
void idle()
{
    static int antes = 0;
    int agora = glutGet(GLUT_ELAPSED_TIME);
    float dt = (agora - antes) / 1000.0;
    antes = agora;
    if (dt > 0.1) dt = 0.1;

    angSol += 6 * dt;                    // o sol gira
    glutPostRedisplay();
}

// setas para cima e para baixo aproximam e afastam a camera
void setas(int key, int x, int y)
{
    if (key == GLUT_KEY_UP && camDistancia > 9) camDistancia--;
    if (key == GLUT_KEY_DOWN && camDistancia < 60) camDistancia++;
}

// guarda onde o botao do mouse foi apertado
void mouse(int botao, int estado, int x, int y)
{
    mouseX = x;
    mouseY = y;
}

// arrastar o mouse gira a camera
void motion(int x, int y)
{
    camAngulo -= (x - mouseX) * 0.4;
    camAltura += (y - mouseY) * 0.4;
    if (camAltura > 85) camAltura = 85;
    if (camAltura < -20) camAltura = -20;
    mouseX = x;
    mouseY = y;
}

// planeta: esfera verde
void desenhaPlaneta()
{
    glColor3f(0.55, 0.88, 0.38);
    glPushMatrix();
    glRotatef(-90, 1, 0, 0);   // deixa os polos da esfera no eixo y
    gluSphere(quad, raio, 80, 60);
    glPopMatrix();
}

// bola amarela no lugar da luz 0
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
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // camera em volta do planeta, olhando para o centro
    glLoadIdentity();
    float ang = camAngulo * PI / 180, alt = camAltura * PI / 180;
    float olho[3] = { camDistancia * cos(alt) * sin(ang), camDistancia * sin(alt), camDistancia * cos(alt) * cos(ang) };
    gluLookAt(olho[0], olho[1], olho[2], 0, 0, 0, 0, 1, 0);

    // sol em volta do planeta (luz posicional, w = 1)
    float a = angSol * PI / 180;
    GLfloat posSol[] = { 30 * cos(a), 16 + 6 * sin(a), 30 * sin(a), 1 };
    glLightfv(GL_LIGHT0, GL_POSITION, posSol);
    desenhaSol(posSol[0], posSol[1], posSol[2]);

    desenhaPlaneta();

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
    glutMainLoop();
    return 0;
}