# include <OpenGL/gl.h>
# include <OpenGL/glu.h>
# include <GLUT/glut.h>

float playerX, playerY; // Player's X and Y coordinates for position in the map

void drawPlayer()
{
    glColor3f(1, 1, 0); // Set the player color to yellow
    glPointSize(8); // Set the size of the point representing the player
    glBegin(GL_POINTS); // Start drawing points
    glVertex2f(playerX, playerY); // Draw the player at the specified coordinates
    glEnd(); // End drawing points
}

int mapX = 8, mapY = 8, mapSize = 64; // Map dimensions and size of each cell
int map[] =
{
    1,1,1,1,1,1,1,1,
    1,0,1,0,0,0,0,1,
    1,0,1,0,0,0,0,1,
    1,0,1,0,0,0,0,1,
    1,0,0,0,0,0,0,1,
    1,0,0,0,0,1,0,1,
    1,0,0,0,0,0,0,1,
    1,1,1,1,1,1,1,1
};

void drawMap2D()
{
    int x, y, xo, yo; // Variables for loop counters and offsets
    for (y = 0; y < mapY; y++) 
    {
        for (x = 0; x < mapX; x++) 
        {
            // If the current cell in the map is a wall (value 1):
            if (map[y * mapX + x] == 1) {
                glColor3f(1, 1, 1); // Set color to white for walls
            }
            else {
                glColor3f(0, 0, 0); // Set color to black for empty spaces
            }
            xo = x * mapSize; // Calculate the X offset for the current cell
            yo = y * mapSize; // Calculate the Y offset for the current cell
            glBegin(GL_QUADS); // Start drawing a quadrilateral
            // Define the four vertices of the quadrilateral based on the offsets and map size
            glVertex2i(xo + 1, yo + 1); // Top-left corner
            glVertex2i(xo + 1, yo + mapSize - 1); // Bottom-left corner
            glVertex2i(xo + mapSize - 1, yo + mapSize - 1); // Bottom-right corner
            glVertex2i(xo + mapSize - 1, yo + 1); // Top-right corner
            glEnd(); // End drawing the quadrilateral
        }
    }
}

// Function to display the scene
void display()
{
    // Clear the color and depth buffers
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    drawMap2D(); // Call the function to draw the 2D map
    drawPlayer(); // Call the function to draw the player
    glutSwapBuffers();
}

void buttons(unsigned char key, int x, int y)
{
    if (key == 'w') playerY -= 5; // Move the player up
    if (key == 'a') playerX -= 5; // move the player left
    if (key == 's') playerY += 5; // Move the player down
    if (key == 'd') playerX += 5; // Move the player right
    glutPostRedisplay(); // Request a redraw of the scene
}

// Function to initialize OpenGl and set up the projection matrix
void init()
{
    // Set the clear color to a shade of gray
    glClearColor(0.3, 0.3, 0.3, 0);
    // Set up the projection matrix for 2D rendering
    gluOrtho2D(0, 1024, 512, 0);
    // Initialize the player's position to (300, 300)
    playerX = 300; playerY = 300; 
}

int main (int argc, char* argv[]) 
{
    // Initialize GLUT (OpenGL Utility Toolkit) and create a window
    glutInit(&argc, argv);
    // Set the display mode to double buffering and RGBA color
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    // Set the initial window size to 800x600 pixels
    glutInitWindowSize(800, 600);
    // Create a window with the title "KmiloC - Game"
    glutCreateWindow("KmiloC - Game");
    // Call the initialization function to set up OpenGL state
    init();
    // Register the display callback function to handle rendering
    glutDisplayFunc(display);
    // Register the keyboard callback function to handle key presses
    glutKeyboardFunc(buttons);
    // Enter the GLUT main loop, which handles events and rendering
    glutMainLoop();
}
