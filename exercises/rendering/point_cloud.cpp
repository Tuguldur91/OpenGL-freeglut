#include <iostream>
#include <GL/freeglut.h>
#include <vector>
#include <fstream>
#include <sstream>

struct Vec3
{
    float x, y, z;
};
float rotateX = 0.0f;
float rotateY = 0.0f;
float zoom = 30.0f;

std::vector<Vec3> vertices;

bool loadVerticesOnly(const char *path)
{
    std::ifstream file(path);
    if (!file) {
        return false;
    }

    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream record(line);
        std::string type;
        Vec3 vertex;
        if (record >> type && type == "v" && record >> vertex.x >> vertex.y >> vertex.z)
        {
            vertices.push_back(vertex);
        }
    }
    if (vertices.empty()) {
        return false;
    }
    std::cout << "Loaded " << vertices.size() << " points.\n";
    return true;
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glPointSize(3.0f);
    glColor3f(1, 1, 1);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(0, 0, zoom, // Eye
              0, 0, 0,    // Center
              0, 1, 0);   // Up

    glRotatef(rotateX, 1, 0, 0);
    glRotatef(rotateY, 0, 1, 0);

    glBegin(GL_POINTS);
    for (const auto &v : vertices)
    {
        glVertex3f(v.x, v.y, v.z);
    }
    glEnd();

    glutSwapBuffers();
}

// Handle arrow keys (special keys)
void specialKey(int key, int, int)
{
    const float rotStep = 5.0f;
    switch (key)
    {
    case GLUT_KEY_UP:
        rotateX -= rotStep;
        break;
    case GLUT_KEY_DOWN:
        rotateX += rotStep;
        break;
    case GLUT_KEY_LEFT:
        rotateY -= rotStep;
        break;
    case GLUT_KEY_RIGHT:
        rotateY += rotStep;
        break;
    }
    // Normalize angles (optional)
    if (rotateX > 360)
        rotateX -= 360;
    if (rotateX < 0)
        rotateX += 360;
    if (rotateY > 360)
        rotateY -= 360;
    if (rotateY < 0)
        rotateY += 360;
    glutPostRedisplay();
}

// Handle regular keys: +, -, R
void keyboard(unsigned char key, int, int)
{
    const float zoomStep = 2.0f;
    switch (key)
    {
    case '+':
    case '=': // '+' is often Shift+'='
        zoom -= zoomStep;
        if (zoom < 1.0f)
            zoom = 1.0f;
        break;
    case '-':
        zoom += zoomStep;
        if (zoom > 100.0f)
            zoom = 100.0f;
        break;
    case 'r':
    case 'R':
        rotateX = 0.0f;
        rotateY = 0.0f;
        zoom = 30.0f;
        break;
    }
    glutPostRedisplay();
}

void reshape(int width, int height)
{
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    const double aspect = static_cast<double>(width > 0 ? width : 1)
                        / (height > 0 ? height : 1);
    gluPerspective(45, aspect, 0.1, 1000);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv)
{
    const char *modelPath = argc > 1 ? argv[1] : "assets/models/bunny.obj";
    if (!loadVerticesOnly(modelPath))
    {
        std::cerr << "Could not load points from " << modelPath << '\n';
        return 1;
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("OBJ Point Cloud");

    glClearColor(0, 0, 0, 1);
    glutReshapeFunc(reshape);
    glutDisplayFunc(display);
    glutSpecialFunc(specialKey);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
