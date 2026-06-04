// CSE 411 - Project 1 : Animated Wire Car
// One program, two windows:
//   - window 1: the wire (wireframe) car, perspective view
//   - window 2: the blue, solid, lit car (uses lights, materials, fog) with a
//     right-click menu to look at it from top / left / right / front
//
// Controls:
//   A / S        steer front wheels left / right
//   Space        pause / resume the animation
//   + / -        wheels roll faster / slower
//   arrow keys   orbit the camera around the car (main window)
//   Esc          quit

#define GL_SILENCE_DEPRECATION

#include <GLUT/glut.h>
#include <OpenGL/glu.h>
#include <cmath>

// animation + steering state
float wheelSpin = 0.0f;   // rolling angle of the wheels
float steer     = 0.0f;   // front wheel steering angle
float speed     = 4.0f;   // how fast the wheels roll
bool  paused    = false;  // space toggles this

// camera orbit for the main window (arrow keys move it)
float camYaw   = 45.0f;
float camPitch = 25.0f;
float camDist  = 13.0f;

GLUquadric* quad;         // used for the cylinders

// window ids so the timer can refresh both
int winWire  = 0;
int winSolid = 0;

// menu picks one of these preset angles for the orbit camera
enum { VIEW_TOP, VIEW_LEFT, VIEW_RIGHT, VIEW_FRONT };

// ---- car geometry. the same code draws both windows, just wire vs solid ----

// one wheel (a torus with spokes + a hub), lying in the x-y plane
void drawWheel(bool solid) {
    if (solid) glutSolidTorus(0.18, 0.6, 12, 20);
    else       glutWireTorus(0.18, 0.6, 10, 18);

    // spokes so you can see it spinning
    if (solid) {
        for (int i = 0; i < 8; i++) {
            float a = i * 2.0f * M_PI / 8.0f;
            glPushMatrix();
                glRotatef(a * 180.0f / M_PI, 0, 0, 1);
                glRotatef(90, 0, 1, 0);
                gluCylinder(quad, 0.03, 0.03, 0.5, 6, 1);
            glPopMatrix();
        }
    } else {
        glBegin(GL_LINES);
        for (int i = 0; i < 8; i++) {
            float a = i * 2.0f * M_PI / 8.0f;
            glVertex3f(0, 0, 0);
            glVertex3f(0.5f * cos(a), 0.5f * sin(a), 0);
        }
        glEnd();
    }

    // hub in the middle
    glPushMatrix();
        glTranslatef(0, 0, -0.18f);
        gluCylinder(quad, solid ? 0.12 : 0.1, solid ? 0.12 : 0.1, 0.36, solid ? 12 : 8, 1);
    glPopMatrix();
}

// put a wheel at (x,z). only the front wheels get a steer angle
void drawWheelAt(float x, float z, float steerAngle, bool solid) {
    glPushMatrix();
        glTranslatef(x, 0.6f, z);
        glRotatef(steerAngle, 0, 1, 0);   // steering
        glRotatef(wheelSpin, 0, 0, 1);    // rolling
        drawWheel(solid);
    glPopMatrix();
}

// an axle going across between two wheels
void drawAxle(float x) {
    glPushMatrix();
        glTranslatef(x, 0.6f, -1.1f);
        gluCylinder(quad, 0.07, 0.07, 2.2, 10, 1);
    glPopMatrix();
}

// steering column + steering wheel on top
void drawSteering(bool solid) {
    glPushMatrix();
        glTranslatef(1.1f, 1.5f, 0);
        glRotatef(-32, 0, 0, 1);   // lean the column back a bit

        // the shaft (point a cylinder up the y axis)
        glPushMatrix();
            glRotatef(-90, 1, 0, 0);
            gluCylinder(quad, 0.06, 0.06, 1.3, 10, 1);
        glPopMatrix();

        // steering wheel at the top, turns with the steering
        glTranslatef(0, 1.3f, 0);
        glRotatef(90, 1, 0, 0);
        glRotatef(steer * 2.5f, 0, 0, 1);
        if (solid) glutSolidTorus(0.05, 0.32, 10, 18);
        else       glutWireTorus(0.05, 0.32, 8, 16);
    glPopMatrix();
}

void drawCar(bool solid) {
    // body
    glPushMatrix();
        glTranslatef(0, 1.1f, 0);
        glScalef(4.0f, 0.8f, 2.0f);
        if (solid) glutSolidCube(1.0);
        else       glutWireCube(1.0);
    glPopMatrix();

    // axles
    drawAxle(1.3f);
    drawAxle(-1.3f);

    // wheels (front ones steer, back ones don't)
    drawWheelAt(1.3f, 1.1f, steer, solid);
    drawWheelAt(1.3f, -1.1f, steer, solid);
    drawWheelAt(-1.3f, 1.1f, 0, solid);
    drawWheelAt(-1.3f, -1.1f, 0, solid);

    drawSteering(solid);
}

// ---------------------------- window 1 : wire ----------------------------

void displayWire() {
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // orbit camera around the car based on yaw/pitch
    float ry = camPitch * M_PI / 180.0f;
    float rx = camYaw   * M_PI / 180.0f;
    float ex = camDist * cos(ry) * sin(rx);
    float ey = camDist * sin(ry);
    float ez = camDist * cos(ry) * cos(rx);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(ex, ey + 1, ez,   0, 1, 0,   0, 1, 0);

    glColor3f(1, 1, 1);
    drawCar(false);

    glutSwapBuffers();
}

void reshapeWire(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(50.0, (double)w / h, 0.5, 100.0);
}

// --------------------------- window 2 : solid ---------------------------

// set up one light + a material so the car is shaded, not flat
void setupLighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);          // we scale the body, so keep normals unit length
    glEnable(GL_COLOR_MATERIAL);     // let glColor drive the diffuse material

    GLfloat lightDiff[] = { 0.9f, 0.9f, 0.9f, 1.0f };
    GLfloat lightAmb[]  = { 0.3f, 0.3f, 0.3f, 1.0f };
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiff);
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmb);

    // a little specular highlight so the metal-ish parts shine
    GLfloat spec[] = { 0.6f, 0.6f, 0.6f, 1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, spec);
    glMaterialf(GL_FRONT, GL_SHININESS, 30.0f);

    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
}

// fog = depth queuing, far away parts fade into the background
void setupFog() {
    glEnable(GL_FOG);
    GLfloat fogColor[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glFogi(GL_FOG_MODE, GL_LINEAR);
    glFogfv(GL_FOG_COLOR, fogColor);
    glFogf(GL_FOG_START, 8.0f);
    glFogf(GL_FOG_END, 22.0f);
}

void displaySolid() {
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // same orbit camera as the wire window, so the arrow keys move both
    float ry = camPitch * M_PI / 180.0f;
    float rx = camYaw   * M_PI / 180.0f;
    float ex = camDist * cos(ry) * sin(rx);
    float ey = camDist * sin(ry);
    float ez = camDist * cos(ry) * cos(rx);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(ex, ey + 1, ez,   0, 1, 0,   0, 1, 0);

    // light placed after the camera so it stays fixed in the world
    GLfloat lightPos[] = { 6.0f, 8.0f, 6.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

    glColor3f(0.2f, 0.5f, 0.9f);   // blue car
    drawCar(true);

    glutSwapBuffers();
}

// orthographic projection so the elevation views look flat (no perspective)
void reshapeSolid(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    double aspect = (double)w / h;
    double s = 4.0;
    glOrtho(-s * aspect, s * aspect, -s, s, 0.5, 100.0);
}

// menu snaps the orbit camera to a preset elevation
void menu(int choice) {
    switch (choice) {
        case VIEW_TOP:   camYaw = 0;   camPitch = 89; break;  // from above
        case VIEW_LEFT:  camYaw = -90; camPitch = 0;  break;  // from the left
        case VIEW_RIGHT: camYaw = 90;  camPitch = 0;  break;  // from the right
        case VIEW_FRONT: camYaw = 0;   camPitch = 0;  break;  // from the front
    }
    glutPostRedisplay();
}

// ---------------------------- shared input ----------------------------

void keyboard(unsigned char key, int x, int y) {
    if (key == 'a' || key == 'A') {            // turn left
        steer += 5;
        if (steer > 35) steer = 35;
    }
    if (key == 's' || key == 'S') {            // turn right
        steer -= 5;
        if (steer < -35) steer = -35;
    }
    if (key == ' ') paused = !paused;          // pause / resume
    if (key == '+' || key == '=') {            // faster
        speed += 1;
        if (speed > 20) speed = 20;
    }
    if (key == '-' || key == '_') {            // slower
        speed -= 1;
        if (speed < 0) speed = 0;
    }
    if (key == 'r' || key == 'R') {            // reset everything to the start
        wheelSpin = 0;
        steer     = 0;
        speed     = 4.0f;
        paused    = false;
        camYaw    = 45.0f;
        camPitch  = 25.0f;
        camDist   = 13.0f;
    }
    if (key == 27) exit(0);                     // esc
}

// arrow keys orbit the main camera
void special(int key, int x, int y) {
    if (key == GLUT_KEY_LEFT)  camYaw   -= 5;
    if (key == GLUT_KEY_RIGHT) camYaw   += 5;
    if (key == GLUT_KEY_UP)    camPitch += 5;
    if (key == GLUT_KEY_DOWN)  camPitch -= 5;
    if (camPitch > 85)  camPitch = 85;
    if (camPitch < -85) camPitch = -85;
}

// keep the wheels rolling and refresh both windows
void timer(int v) {
    if (!paused) {
        wheelSpin += speed;
        if (wheelSpin > 360) wheelSpin -= 360;
    }
    glutSetWindow(winWire);
    glutPostRedisplay();
    glutSetWindow(winSolid);
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH);   // smooth normals for the lit cylinders

    // window 1: the wire car
    glutInitWindowSize(700, 550);
    glutInitWindowPosition(40, 80);
    winWire = glutCreateWindow("Wire Car");
    glEnable(GL_DEPTH_TEST);
    glutDisplayFunc(displayWire);
    glutReshapeFunc(reshapeWire);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special);

    // window 2: the blue, solid, lit car with a view menu
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(760, 80);
    winSolid = glutCreateWindow("Solid Car");
    glEnable(GL_DEPTH_TEST);
    setupLighting();
    setupFog();
    glutDisplayFunc(displaySolid);
    glutReshapeFunc(reshapeSolid);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special);

    glutCreateMenu(menu);
    glutAddMenuEntry("From top",   VIEW_TOP);
    glutAddMenuEntry("From left",  VIEW_LEFT);
    glutAddMenuEntry("From right", VIEW_RIGHT);
    glutAddMenuEntry("From front", VIEW_FRONT);
    glutAttachMenu(GLUT_RIGHT_BUTTON);

    glutTimerFunc(16, timer, 0);
    glutMainLoop();
    return 0;
}
