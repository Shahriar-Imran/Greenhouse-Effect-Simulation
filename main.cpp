#include <GL/glut.h>
#include <cmath>
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>

// Global variables
float cameraAngleX = 0.0f;
float cameraAngleY = 0.0f;
float greenhouseIntensity = 0.0f;  // Changed initial value to 0.0
float sunIntensity = 0.5f;         // 0.0 to 1.0
float greenhouseGas = 200.0f;      // Changed initial value to 200 ppm
float temperature = 15.0f;         // Temperature in Celsius
bool mouseDown = false;
int lastX = 0, lastY = 0;

// Colors
GLfloat earthColor[] = {0.1f, 0.4f, 0.8f};      // Deeper blue for water
GLfloat landColor[] = {0.2f, 0.7f, 0.2f};       // Brighter green for land
GLfloat iceColor[] = {0.9f, 0.95f, 1.0f};       // White-blue for ice
GLfloat atmosphereColor[] = {0.7f, 0.7f, 1.0f}; // Light blue for atmosphere
GLfloat sunColor[] = {1.0f, 0.8f, 0.0f};        // Yellow for sun
GLfloat heatColor[] = {1.0f, 0.3f, 0.0f};       // Red for heat effect
GLfloat starColor[] = {1.0f, 1.0f, 1.0f};       // White for stars

// Lighting
GLfloat lightPosition[] = {0.0f, 0.0f, -5.0f, 1.0f};
GLfloat lightAmbient[] = {0.2f, 0.2f, 0.2f, 1.0f};
GLfloat lightDiffuse[] = {1.0f, 1.0f, 1.0f, 1.0f};
GLfloat lightSpecular[] = {1.0f, 1.0f, 1.0f, 1.0f};

// Particle system for atmosphere
struct Particle {
    float x, y, z;
    float speed;
    float life;
    float maxLife;
    float size;
    bool active;  // Added to track if particle is active
};

const int MAX_PARTICLES = 500;  // Increased maximum particles
Particle particles[MAX_PARTICLES];
int activeParticles = 200;  // Current number of active particles

void initParticles() {
    for(int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].active = (i < activeParticles);  // Initialize active state
        if(particles[i].active) {
            // Position particles in a spherical shell around Earth
            float theta = rand() % 360;
            float phi = rand() % 180;
            float r = 1.15f + (rand() % 50) / 100.0f;  // Increased from 1.05f to 1.15f

            particles[i].x = r * sin(phi * M_PI / 180.0f) * cos(theta * M_PI / 180.0f);
            particles[i].y = r * sin(phi * M_PI / 180.0f) * sin(theta * M_PI / 180.0f);
            particles[i].z = r * cos(phi * M_PI / 180.0f);

            particles[i].speed = 0.005f + (rand() % 50) / 10000.0f;
            particles[i].life = rand() % 100;
            particles[i].maxLife = 100.0f;
            particles[i].size = 0.02f + (rand() % 30) / 1000.0f;
        }
    }
}

void updateParticles() {
    // Update number of active particles based on greenhouse intensity
    int targetParticles = 200 + (int)(greenhouseIntensity * 300);  // Range: 200-500 particles

    // Only update if there's a change in the number of particles
    if(targetParticles != activeParticles) {
        if(targetParticles > activeParticles) {
            // Activate more particles
            for(int i = activeParticles; i < targetParticles && i < MAX_PARTICLES; i++) {
                particles[i].active = true;
                float theta = rand() % 360;
                float phi = rand() % 180;
                float r = 1.15f + (rand() % 50) / 100.0f;

                particles[i].x = r * sin(phi * M_PI / 180.0f) * cos(theta * M_PI / 180.0f);
                particles[i].y = r * sin(phi * M_PI / 180.0f) * sin(theta * M_PI / 180.0f);
                particles[i].z = r * cos(phi * M_PI / 180.0f);

                particles[i].speed = 0.0f;
                particles[i].life = 100.0f;
                particles[i].maxLife = 100.0f;
                particles[i].size = 0.02f + (rand() % 30) / 1000.0f;
            }
        } else {
            // Deactivate excess particles
            for(int i = targetParticles; i < activeParticles; i++) {
                particles[i].active = false;
            }
        }
        activeParticles = targetParticles;
    }
}

void init() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);
    glEnable(GL_POINT_SMOOTH);
    glPointSize(4.0f);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Set up light
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);

    // Set material properties
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    GLfloat matSpecular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    GLfloat matShininess[] = {50.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
    glMaterialfv(GL_FRONT, GL_SHININESS, matShininess);

    initParticles();
}

void drawStars() {
    glDisable(GL_LIGHTING);
    glPointSize(4.0f);
    glBegin(GL_POINTS);
    for(int i = 0; i < 200; i++) {
        float x = (rand() % 2000 - 1000) / 100.0f;
        float y = (rand() % 2000 - 1000) / 100.0f;
        float z = (rand() % 2000 - 1000) / 100.0f;
        float brightness = 0.5f + (rand() % 100) / 200.0f;
        glColor3f(brightness, brightness, brightness);
        glVertex3f(x, y, z);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

void drawEarth() {
    glPushMatrix();
    // Earth surface is static

    // Draw Earth sphere with water
    glColor3fv(earthColor);
    glutSolidSphere(1.0, 64, 64);

    // Draw static ocean waves
    glDisable(GL_LIGHTING);
    // Fixed positions for water waves
    const float wavePositions[][3] = {
        {0.0f, 0.0f, 0.98f}, {30.0f, 45.0f, 0.98f}, {60.0f, 90.0f, 0.98f},
        {90.0f, 135.0f, 0.98f}, {120.0f, 180.0f, 0.98f}, {150.0f, 225.0f, 0.98f},
        {180.0f, 270.0f, 0.98f}, {210.0f, 315.0f, 0.98f}, {240.0f, 360.0f, 0.98f},
        {270.0f, 405.0f, 0.98f}, {300.0f, 450.0f, 0.98f}, {330.0f, 495.0f, 0.98f}
    };

    for(int i = 0; i < 12; i++) {
        glPushMatrix();
        glRotatef(wavePositions[i][0], 0, 1, 0);
        glRotatef(wavePositions[i][1], 1, 0, 0);
        glTranslatef(0, 0, wavePositions[i][2]);

        glColor4f(0.2f, 0.5f, 0.9f, 0.5f);
        glutSolidSphere(0.1f, 16, 16);
        glPopMatrix();
    }
    glEnable(GL_LIGHTING);

    // Draw 7 major continents
    glColor3fv(landColor);
    // Asia
    glPushMatrix();
    glRotatef(90, 0, 1, 0);
    glTranslatef(0, 0, 0.95);
    glutSolidSphere(0.25, 32, 32);
    glPopMatrix();

    // Europe
    glPushMatrix();
    glRotatef(60, 0, 1, 0);
    glTranslatef(0, 0, 0.95);
    glutSolidSphere(0.15, 32, 32);
    glPopMatrix();

    // Africa
    glPushMatrix();
    glRotatef(0, 0, 1, 0);
    glTranslatef(0, 0, 0.95);
    glutSolidSphere(0.2, 32, 32);
    glPopMatrix();

    // North America
    glPushMatrix();
    glRotatef(-90, 0, 1, 0);
    glTranslatef(0, 0, 0.95);
    glutSolidSphere(0.2, 32, 32);
    glPopMatrix();

    // South America
    glPushMatrix();
    glRotatef(-60, 0, 1, 0);  // Changed from -30 to -60
    glTranslatef(0, 0, 0.95);
    glutSolidSphere(0.15, 32, 32);
    glPopMatrix();

    // Australia
    glPushMatrix();
    glRotatef(120, 0, 1, 0);
    glTranslatef(0, 0, 0.95);
    glutSolidSphere(0.15, 32, 32);
    glPopMatrix();

    // Antarctica
    glPushMatrix();
    glRotatef(-90, 1, 0, 0);
    glTranslatef(0, 0, 0.95);
    glutSolidSphere(0.2, 32, 32);
    glPopMatrix();

    // Draw polar ice caps
    glColor3fv(iceColor);
    // North pole
    glPushMatrix();
    glRotatef(90, 1, 0, 0);
    glTranslatef(0, 0, 0.95);
    glutSolidSphere(0.35, 32, 32);
    glPopMatrix();

    // South pole
    glPushMatrix();
    glRotatef(-90, 1, 0, 0);
    glTranslatef(0, 0, 0.95);
    glutSolidSphere(0.35, 32, 32);
    glPopMatrix();

    glPopMatrix();
}

void drawAtmosphere() {
    // Update atmosphere color based on greenhouse intensity
    atmosphereColor[0] = 0.7f + greenhouseIntensity * 0.3f;
    atmosphereColor[1] = 0.7f - greenhouseIntensity * 0.3f;
    atmosphereColor[2] = 1.0f - greenhouseIntensity * 0.3f;

    // Draw multiple layers of atmosphere
    for(int i = 0; i < 3; i++) {
        float scale = 1.1f + (i * 0.05f);
        glPushMatrix();
        glScalef(scale, scale, scale);
        glColor4f(atmosphereColor[0], atmosphereColor[1], atmosphereColor[2],
                 (0.3f + greenhouseIntensity * 0.4f) / (i + 1));
        glutSolidSphere(1.0, 64, 64);
        glPopMatrix();
    }

    // Draw static greenhouse gas particles
    glDisable(GL_LIGHTING);
    for(int i = 0; i < activeParticles; i++) {
        if(particles[i].active) {
            float alpha = 0.8f;  // Fixed opacity
            glPushMatrix();
            glTranslatef(particles[i].x, particles[i].y, particles[i].z);
            glColor4f(atmosphereColor[0], atmosphereColor[1], atmosphereColor[2], alpha);
            glutSolidSphere(particles[i].size, 8, 8);
            glPopMatrix();
        }
    }
    glEnable(GL_LIGHTING);
}

void drawSunRays() {
    glPushMatrix();
    glTranslatef(3.0f, 0, 0);  // Moved sun to the right side

    // Draw sun with enhanced glow effect
    glColor4f(sunColor[0], sunColor[1], sunColor[2], 1.0f * sunIntensity);
    glutSolidSphere(0.5, 64, 64);

    // Draw multiple layers of outer glow for more intensity
    glColor4f(sunColor[0], sunColor[1], sunColor[2], 0.6f * sunIntensity);
    glutSolidSphere(0.7, 64, 64);
    glColor4f(sunColor[0], sunColor[1], sunColor[2], 0.4f * sunIntensity);
    glutSolidSphere(0.9, 64, 64);

    // Draw enhanced rays with gradient
    glLineWidth(3.0f);  // Make rays thicker
    glBegin(GL_LINES);
    for(int i = 0; i < 36; i++) {  // Increased number of rays
        float angle = i * 10.0f;    // More rays with smaller angle between them
        float x = 0.5 * cos(angle * M_PI / 180.0f);
        float y = 0.5 * sin(angle * M_PI / 180.0f);

        // Main ray
        glColor4f(sunColor[0], sunColor[1], sunColor[2], 1.0f * sunIntensity);
        glVertex3f(x, y, 0);
        glColor4f(sunColor[0], sunColor[1], sunColor[2], 0.0f);
        glVertex3f(x * 4, y * 4, 0);  // Longer rays

        // Additional shorter rays for more detail
        if(i % 2 == 0) {
            float shortX = x * 0.7;
            float shortY = y * 0.7;
            glColor4f(sunColor[0], sunColor[1], sunColor[2], 0.8f * sunIntensity);
            glVertex3f(shortX, shortY, 0);
            glColor4f(sunColor[0], sunColor[1], sunColor[2], 0.0f);
            glVertex3f(shortX * 2, shortY * 2, 0);
        }
    }
    glEnd();
    glLineWidth(1.0f);  // Reset line width

    // Add circular glow around sun
    glDisable(GL_LIGHTING);
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(sunColor[0], sunColor[1], sunColor[2], 0.3f * sunIntensity);
    glVertex3f(0, 0, 0);
    for(int i = 0; i <= 360; i += 10) {
        float angle = i * M_PI / 180.0f;
        glColor4f(sunColor[0], sunColor[1], sunColor[2], 0.0f);
        glVertex3f(cos(angle) * 1.2, sin(angle) * 1.2, 0);
    }
    glEnd();
    glEnable(GL_LIGHTING);

    glPopMatrix();
}

void drawLabels() {
    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 1.0f, 1.0f);

    // Continent Labels with larger font and better positioning
    // Asia
    glPushMatrix();
    glRotatef(90, 0, 1, 0);
    glTranslatef(0, 0, 1.3);
    glRasterPos3f(0, 0, 0);
    std::string asia = "ASIA";
    for(char c : asia) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glPopMatrix();

    // Europe
    glPushMatrix();
    glRotatef(60, 0, 1, 0);
    glTranslatef(0, 0, 1.3);
    glRasterPos3f(0, 0, 0);
    std::string europe = "EUROPE";
    for(char c : europe) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glPopMatrix();

    // Africa
    glPushMatrix();
    glRotatef(0, 0, 1, 0);
    glTranslatef(0, 0, 1.3);
    glRasterPos3f(0, 0, 0);
    std::string africa = "AFRICA";
    for(char c : africa) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glPopMatrix();

    // North America
    glPushMatrix();
    glRotatef(-90, 0, 1, 0);
    glTranslatef(0, 0, 1.3);
    glRasterPos3f(0, 0, 0);
    std::string na = "NORTH AMERICA";
    for(char c : na) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glPopMatrix();

    // South America
    glPushMatrix();
    glRotatef(-60, 0, 1, 0);  // Changed from -30 to -60
    glTranslatef(0, 0, 1.3);
    glRasterPos3f(0, 0, 0);
    std::string sa = "SOUTH AMERICA";
    for(char c : sa) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glPopMatrix();

    // Australia
    glPushMatrix();
    glRotatef(120, 0, 1, 0);
    glTranslatef(0, 0, 1.3);
    glRasterPos3f(0, 0, 0);
    std::string australia = "AUSTRALIA";
    for(char c : australia) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glPopMatrix();

    // Antarctica
    glPushMatrix();
    glRotatef(-90, 1, 0, 0);
    glTranslatef(0, 0, 1.3);
    glRasterPos3f(0, 0, 0);
    std::string antarctica = "ANTARCTICA";
    for(char c : antarctica) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glPopMatrix();

    // Ocean Labels with larger font and better positioning
    // Pacific Ocean
    glPushMatrix();
    glRotatef(180, 0, 1, 0);
    glTranslatef(0, 0, 1.3);
    glRasterPos3f(0, 0, 0);
    std::string pacific = "PACIFIC OCEAN";
    for(char c : pacific) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glPopMatrix();

    // Atlantic Ocean
    glPushMatrix();
    glRotatef(-15, 0, 1, 0);  // Changed from -30 to -15
    glTranslatef(0, 0, 1.3);
    glRasterPos3f(0, 0, 0);
    std::string atlantic = "ATLANTIC OCEAN";
    for(char c : atlantic) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glPopMatrix();

    // Indian Ocean
    glPushMatrix();
    glRotatef(45, 0, 1, 0);
    glTranslatef(0, 0, 1.3);
    glRasterPos3f(0, 0, 0);
    std::string indian = "INDIAN OCEAN";
    for(char c : indian) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glPopMatrix();

    // Arctic Ocean
    glPushMatrix();
    glRotatef(120, 1, 0, 0);
    glTranslatef(0, 0, 1.3);
    glRasterPos3f(0, 0, 0);
    std::string arctic = "ARCTIC OCEAN";
    for(char c : arctic) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glPopMatrix();

    // Southern Ocean
    glPushMatrix();
    glRotatef(-90, 1, 0, 0);
    glTranslatef(0, 0, 1.3);
    glRasterPos3f(0, 0, 0);
    std::string southern = "SOUTHERN OCEAN";
    for(char c : southern) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glPopMatrix();

    glEnable(GL_LIGHTING);
}

void drawInfo() {
    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 1.0f, 1.0f);

    // Display greenhouse gas
    glRasterPos3f(-2.0f, 2.0f, 0.0f);
    std::string gas = "Greenhouse Gas: " + std::to_string((int)greenhouseGas) + " ppm";
    for(char c : gas) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }

    // Display temperature
    glRasterPos3f(-2.0f, 1.8f, 0.0f);
    std::string temp = "Temperature: " + std::to_string((int)temperature);
    for(char c : temp) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 176);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 'C');

    // Display sun intensity
    glRasterPos3f(-2.0f, 1.6f, 0.0f);
    std::string sun = "Sun Intensity: " + std::to_string((int)(sunIntensity * 100)) + "%";
    for(char c : sun) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }

    // Display controls info
    glRasterPos3f(-2.0f, -2.0f, 0.0f);
    std::string controls = "Controls: Arrow Keys - Adjust Parameters | R - Reset | ESC - Exit";
    for(char c : controls) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
    }

    glEnable(GL_LIGHTING);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Set up camera
    gluLookAt(0, 0, 5, 0, 0, 0, 0, 1, 0);
    glRotatef(cameraAngleX, 1, 0, 0);
    glRotatef(cameraAngleY, 0, 1, 0);

    // Draw background stars
    drawStars();

    // Draw scene elements
    drawEarth();
    drawAtmosphere();
    drawSunRays();
    drawLabels();

    // Draw information
    drawInfo();

    glutSwapBuffers();
}

void updateGreenhouseGas() {
    // Calculate greenhouse gas concentration based on intensity
    greenhouseGas = 200.0f + (greenhouseIntensity * 500.0f); // Range: 200-700 ppm
    // Update temperature based on greenhouse gas and sun intensity
    temperature = 15.0f + (greenhouseIntensity * 25.0f) + (sunIntensity * 35.0f);
}

void keyboard(unsigned char key, int x, int y) {
    switch(key) {
        case 27: // ESC key
            exit(0);
            break;
        case 'r':
        case 'R':
            // Reset simulation
            greenhouseIntensity = 0.0f;
            sunIntensity = 0.5f;
            cameraAngleX = 0.0f;
            cameraAngleY = 0.0f;
            updateGreenhouseGas();
            break;
    }
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    switch(key) {
        case GLUT_KEY_UP:
            greenhouseIntensity = std::min(1.0f, greenhouseIntensity + 0.1f);
            break;
        case GLUT_KEY_DOWN:
            greenhouseIntensity = std::max(0.0f, greenhouseIntensity - 0.1f);
            break;
        case GLUT_KEY_LEFT:
            sunIntensity = std::max(0.0f, sunIntensity - 0.1f);
            break;
        case GLUT_KEY_RIGHT:
            sunIntensity = std::min(1.0f, sunIntensity + 0.1f);
            break;
    }
    updateGreenhouseGas();
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    if(button == GLUT_LEFT_BUTTON) {
        if(state == GLUT_DOWN) {
            mouseDown = true;
            lastX = x;
            lastY = y;
        } else {
            mouseDown = false;
        }
    }
}

void motion(int x, int y) {
    if(mouseDown) {
        cameraAngleY += (x - lastX) * 0.5f;
        cameraAngleX += (y - lastY) * 0.5f;
        lastX = x;
        lastY = y;
        glutPostRedisplay();
    }
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w/h, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

void update(int value) {
    updateParticles();
    glutPostRedisplay();
    glutTimerFunc(50, update, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Greenhouse Effect Simulation");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutTimerFunc(0, update, 0);

    glutMainLoop();
    return 0;
}
