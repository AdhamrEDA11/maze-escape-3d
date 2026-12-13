#include <GL/glut.h>

#include "Game.h"
#include "Player.h"
#include "Camera.h"

static int lastTime = 0;

void display() {
    renderGame();
}

void reshape(int width, int height) {
    if (height == 0)
        height = 1;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)width / (double)height, 0.1, 200.0);

    glMatrixMode(GL_MODELVIEW);
}

void timer(int value) {
    (void)value;

    int now = glutGet(GLUT_ELAPSED_TIME);
    float deltaTime = (now - lastTime) / 1000.0f;
    lastTime = now;

    // a long pause must not let the player jump through a wall
    if (deltaTime > 0.1f)
        deltaTime = 0.1f;

    updateGame(deltaTime);
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void keyboard(unsigned char key, int x, int y) {
    handleKeyboard(key, x, y);
}

void keyboardUp(unsigned char key, int x, int y) {
    handleKeyUp(key, x, y);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(60, 60);
    glutCreateWindow("Maze Escape 3D");

    initializeGame();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);
    glutPassiveMotionFunc(handleMouse);

    lastTime = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}
