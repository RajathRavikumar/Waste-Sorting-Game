#include <GL/glut.h>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <iostream>

// Waste item structure
struct WasteItem {
    const char* name;
    int bin; // 0 = Organic, 1 = Recyclable, 2 = Hazardous
    float r, g, b; // Waste item color
};

// Waste items
WasteItem wasteItems[] = {
    {"Banana Peel", 0, 1.0, 0.8, 0.0},    
    {"Plastic Bottle", 1, 0.0, 0.5, 1.0},  
    {"Glass", 1, 0.5, 0.8, 1.0},           
    {"Used Battery", 2, 0.5, 0.0, 0.0},    
    {"Paper", 1, 1.0, 1.0, 1.0},           
    {"Expired Medicine", 2, 0.8, 0.0, 0.0},
    {"Food Scraps", 0, 0.5, 1.0, 0.2}      
};

int totalItems = sizeof(wasteItems) / sizeof(WasteItem);
int currentItem = 0;

// Waste movement variables
float itemX = 0.0, itemY = 0.7;
bool isDropping = false;
const float dropSpeed = 0.02;
bool showFeedback = false;
const char* feedbackMessage = "";

// Bin positions
float binPositions[3] = {-0.6, 0.0, 0.6};

// Function to draw a rectangle
void drawRectangle(float x, float y, float width, float height) {
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y - height);
    glVertex2f(x, y - height);
    glEnd();
}

// Function to draw text
void drawText(float x, float y, const char* text, float r, float g, float b) {
    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    while (*text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *text++);
    }
}

// Function to draw the bin
void drawBin(float x, float r, float g, float b, const char* label) {
    glColor3f(r * 0.9, g * 0.9, b * 0.9);
    drawRectangle(x - 0.15, -0.6, 0.3, 0.4);

    glColor3f(r * 0.6, g * 0.6, b * 0.6);
    drawRectangle(x - 0.18, -0.6, 0.36, 0.05);

    drawText(x - 0.08, -0.75, label, 0, 0, 0);
}

// Function to update waste movement
void updateItem(int) {
    if (isDropping) {
        itemY -= dropSpeed;
        if (itemY <= -0.4) {
            isDropping = false;
            
            // Check if dropped into correct bin
            int correctBin = wasteItems[currentItem].bin;
            int selectedBin = (fabs(itemX - binPositions[0]) < 0.2) ? 0 :
                              (fabs(itemX - binPositions[1]) < 0.2) ? 1 :
                              (fabs(itemX - binPositions[2]) < 0.2) ? 2 : -1;
            
            if (selectedBin == correctBin) {
                feedbackMessage = "Correct!";
            } else {
                feedbackMessage = "Try Again!";
            }
            showFeedback = true;
            glutTimerFunc(1000, [](int) { showFeedback = false; glutPostRedisplay(); }, 0);

            // Prepare next waste item
            currentItem = rand() % totalItems;
            itemX = 0.0;
            itemY = 0.7;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(30, updateItem, 0);
}

// Keyboard controls
void keyboard(unsigned char key, int, int) {
    if (!isDropping) {
        if (key == 13) { // Enter key
            isDropping = true;
        }
        glutPostRedisplay();
    }
}

void specialKeyboard(int key, int, int) {
    if (!isDropping) {
        if (key == GLUT_KEY_LEFT && itemX > -0.7) {
            itemX -= 0.2;
        } else if (key == GLUT_KEY_RIGHT && itemX < 0.7) {
            itemX += 0.2;
        }
        glutPostRedisplay();
    }
}

// Display function
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw blue background
    glColor3f(0.6, 0.8, 1.0);
    drawRectangle(-1.0, 1.0, 2.0, 2.0);

    // Draw bins
    drawBin(-0.6, 0, 1, 0, "Organic");
    drawBin(0.0, 0, 0, 1, "Recyclable");
    drawBin(0.6, 1, 0, 0, "Hazardous");

    // Draw falling waste item
    glColor3f(wasteItems[currentItem].r, wasteItems[currentItem].g, wasteItems[currentItem].b);
    drawRectangle(itemX - 0.05, itemY, 0.1, 0.1);

    // Waste item label
    drawText(-0.1, 0.8, wasteItems[currentItem].name, 0, 0, 0);

    // Show feedback message
    if (showFeedback) {
        drawText(-0.15, -0.9, feedbackMessage, 1, 0, 0);
    }

    glutSwapBuffers();
}

// Initialization function
void init() {
    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1, 1, -1, 1);
}

// Main function
int main(int argc, char** argv) {
    srand(time(0));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Interactive Waste Sorting");

    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeyboard);
    glutTimerFunc(30, updateItem, 0);
    glutMainLoop();
    return 0;
}
