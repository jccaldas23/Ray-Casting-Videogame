# include <OpenGL/gl.h>
# include <OpenGL/glu.h>
# include <GLUT/glut.h>
# include <math.h>
# define PI 3.1415926535f
# define PI_Half PI / 2.0f
# define PI_3Halfs 3.0f * PI / 2.0f
# define Deg 0.017433f // One degree in radians (approximately)

typedef struct {
    int w, a, s, d; // Structure to hold the state of movement keys (W, A, S, D)
} ButtonKeys; ButtonKeys Keys; // Create an instance of the ButtonKeys structure

float playerX, playerY; // Player's X and Y coordinates for position in the map
float playerDeltaX, playerDeltaY, playerAngle; // Player's movement deltas and angle for direction

void drawPlayer()
{
    glColor3f(1, 1, 0); // Set the player color to yellow
    glPointSize(8); // Set the size of the point representing the player
    glBegin(GL_POINTS); // Start drawing points
    glVertex2f(playerX, playerY); // Draw the player at the specified coordinates
    glEnd(); // End drawing points

    glLineWidth(3); // Set the line width for the direction line
    glBegin(GL_LINES); // Start drawing lines
    glVertex2i(playerX, playerY); // Starting point of the line (player's position)
    glVertex2i(playerX + playerDeltaX * 5, playerY + playerDeltaY * 5); // Ending point of the line (direction the player is facing)
    glEnd(); // End drawing lines
}

int mapX = 8, mapY = 8, mapSize = 64; // Map dimensions and size of each cell
int map[] =
{
    1,1,1,1,1,1,1,1,
    1,0,1,0,0,0,0,1,
    1,0,0,0,1,0,0,1,
    1,0,1,0,1,0,0,1,
    1,0,0,0,0,0,0,1,
    1,1,0,0,0,1,0,1,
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

// Function to calculate the distance between two points (ax, ay) and (bx, by)
float distance(float ax, float ay, float bx, float by, float angle) {
    return ( sqrt((bx - ax) * (bx - ax) + (by - ay) * (by - ay)) );
}

void drawRays2D() {
    int ray, mapXCoord, mapYCoord, mapPosition, depthOfField; // Variables for raycasting calculations
    float rayX, rayY, rayAngle, xOffset, yOffset; // Variables for ray position and direction
    float distanceToWall; // Variable to store the distance to the wall

    rayAngle = playerAngle - (30 * Deg); // Start the ray angle 30 degrees to the left of the player's angle
    if (rayAngle < 0) {
        rayAngle += 2 * PI; // Wrap around if the angle goes below 0
    }
    if (rayAngle > 2 * PI) {
        rayAngle -= 2 * PI; // Wrap around if the angle goes above 2 * PI
    }

    for (ray = 0; ray < 60; ray ++) {

        // **** Check for the horizontal lines ****
        depthOfField = 0; // Reset depth of field for each ray
        float horizontalDistance = 1000000, horizontalX = playerX, horizontalY = playerY; // Initialize horizontal distance and coordinates
        float aTan = -1.0f / tan(rayAngle); // Calculate the slope of the ray

        if (rayAngle > PI) { // Looking down
            rayY = (((int) playerY >> 6) << 6) - 0.0001; // Calculate the Y position of the ray
            rayX = (playerY - rayY) * aTan + playerX; // Calculate the X position of the ray based on the slope
            yOffset = -64; // Set the Y offset for the ray
            xOffset = -yOffset * aTan; // Calculate the X offset based on the slope
        }
        if (rayAngle < PI) { // Looking up
            rayY = (((int) playerY >> 6) << 6) + 64; // Calculate the Y position of the ray
            rayX = (playerY - rayY) * aTan + playerX; // Calculate the X position of the ray based on the slope
            yOffset = 64; // Set the Y offset for the ray
            xOffset = -yOffset * aTan; // Calculate the X offset based on the slope
        }
        if (rayAngle == 0 || rayAngle == PI) { // Looking straight left or right
            rayX = playerX; // If the ray is perfectly horizontal, set the X position to the player's X
            rayY = playerY; // Set the Y position to the player's Y
            depthOfField = 8; // Set depth of field to maximum (no intersection)
        }

        while (depthOfField < 8) { // While ray hasn't hit a wall
            mapXCoord = (int)(rayX) >> 6; // Calculate the map cell X coordinate
            mapYCoord = (int)(rayY) >> 6; // Calculate the map cell Y coordinate
            mapPosition = mapYCoord * mapX + mapXCoord; // Calculate the position in the map array
            if (mapPosition > 0 && mapPosition < mapX * mapY && map[mapPosition] == 1) { // If the ray has hit a wall
                horizontalX = rayX; // Store the X coordinate of the intersection
                horizontalY = rayY; // Store the Y coordinate of the intersection
                horizontalDistance = distance(playerX, playerY, horizontalX, horizontalY, rayAngle); // Calculate the distance to the intersection
                depthOfField = 8; // Ray has hit a wall, exit the loop
            } else { // Next line
                rayX += xOffset; // Move the ray in the X direction
                rayY += yOffset; // Move the ray in the Y direction
                depthOfField += 1; // Increment the depth of field
            }
        }
        

        // **** Check for the vertical lines ****
        depthOfField = 0; // Reset depth of field for each ray
        float verticalDistance = 1000000, verticalX = playerX, verticalY = playerY; // Initialize vertical distance and coordinates
        float nTan = - tan(rayAngle); // Calculate the slope of the ray

        if (rayAngle > PI_Half && rayAngle < PI_3Halfs) { // Looking left
            rayX = (((int) playerX >> 6) << 6) - 0.0001; // Calculate the X position of the ray
            rayY = (playerX - rayX) * nTan + playerY; // Calculate the Y position of the ray based on the slope
            xOffset = -64; // Set the X offset for the ray
            yOffset = -xOffset * nTan; // Calculate the Y offset based on the slope
        }
        if (rayAngle < PI_Half || rayAngle > PI_3Halfs) { // Looking right
            rayX = (((int) playerX >> 6) << 6) + 64; // Calculate the X position of the ray
            rayY = (playerX - rayX) * nTan + playerY; // Calculate the Y position of the ray based on the slope
            xOffset = 64; // Set the X offset for the ray
            yOffset = -xOffset * nTan; // Calculate the Y offset based on the slope
        }
        if (rayAngle == 0 || rayAngle == PI) { // Looking straight up or down
            rayX = playerX; // If the ray is perfectly horizontal, set the X position to the player's X
            rayY = playerY; // Set the Y position to the player's Y
            depthOfField = 8; // Set depth of field to maximum (no intersection)
        }

        while (depthOfField < 8) { // While ray hasn't hit a wall
            mapXCoord = (int)(rayX) >> 6; // Calculate the map cell X coordinate
            mapYCoord = (int)(rayY) >> 6; // Calculate the map cell Y coordinate
            mapPosition = mapYCoord * mapX + mapXCoord; // Calculate the position in the map array
            if (mapPosition > 0 && mapPosition < mapX * mapY && map[mapPosition] == 1) { // If the ray has hit a wall
                verticalX = rayX; // Store the X coordinate of the intersection
                verticalY = rayY; // Store the Y coordinate of the intersection
                verticalDistance = distance(playerX, playerY, verticalX, verticalY, rayAngle); // Calculate the distance to the intersection
                depthOfField = 8; // Ray has hit a wall, exit the loop
            } else { // Next line
                rayX += xOffset; // Move the ray in the X direction
                rayY += yOffset; // Move the ray in the Y direction
                depthOfField += 1; // Increment the depth of field
            }
        }

        if (verticalDistance < horizontalDistance) {
            rayX = verticalX; // Use the vertical intersection point
            rayY = verticalY; // Use the vertical intersection point
            distanceToWall = verticalDistance; // Store the distance to the wall for shading or other calculations
            glColor3f(0.9, 0, 0); // Set the color for the ray to red
        }
        if (horizontalDistance < verticalDistance) {
            rayX = horizontalX; // Use the horizontal intersection point
            rayY = horizontalY; // Use the horizontal intersection point
            distanceToWall = horizontalDistance; // Store the distance to the wall for shading or other calculations
            glColor3f(0.7, 0, 0); // Set the color for the ray to red
        }
        glLineWidth(3); // Set the line width for the ray
        glBegin(GL_LINES); // Start drawing lines
        glVertex2i(playerX, playerY); // Starting point of the ray (player's position)
        glVertex2i(rayX, rayY); // Ending point of the ray
        glEnd(); // End drawing lines

        // **** Draw 3D walls ****
        float correctedAngle = playerAngle - rayAngle; // Calculate the angle difference between the player's view and the ray
        if (correctedAngle < 0) {
            correctedAngle += 2 * PI; // Wrap around if the angle goes below 0
        }
        if (correctedAngle > 2 * PI) {
            correctedAngle -= 2 * PI; // Wrap around if the angle goes above 2 * PI
        }
        distanceToWall = distanceToWall * cos(correctedAngle); // Correct the distance to the wall to avoid fish-eye distortion
        float lineHeight = (mapSize * 320) / distanceToWall; // Calculate the height of the wall slice based on distance
        if (lineHeight > 320) {
            lineHeight = 320; // Limit the maximum height of the wall slice to 320 pixels
        }
        float lineOffset = 160 - lineHeight / 2; // Calculate the vertical offset for centering the wall slice
        glLineWidth(8); // Set the line width for the wall slice
        glBegin(GL_LINES); // Start drawing lines for the wall slice
        glVertex2i(ray * 8 + 530, lineOffset); // Starting point of the wall slice (horizontal position based on ray index)
        glVertex2i(ray * 8 + 530, lineOffset + lineHeight); // Ending point of the wall slice (vertical position based on calculated height)
        glEnd(); // End drawing lines for the wall slice
        
        

        rayAngle += Deg; // Increment the ray angle for the next ray
        if (rayAngle < 0) {
            rayAngle += 2 * PI; // Wrap around if the angle goes below 0
        }
        if (rayAngle > 2 * PI) {
            rayAngle -= 2 * PI; // Wrap around if the angle goes above 2 * PI
        }
    }
}

float frame1, frame2, framesPerSecond; // Variables for frame timing and FPS calculation

// Function to display the scene
void display()
{
    // **** Frames per second ****
    frame2 = glutGet(GLUT_ELAPSED_TIME); // Get the current elapsed time in milliseconds
    framesPerSecond = (frame2 - frame1) / 1000.0f; // Calculate the time difference between frames
    if (framesPerSecond > 0.1f) {
        framesPerSecond = 0.1f; // Prevent big jumps after pauses or window drags
    }
    frame1 = glutGet(GLUT_ELAPSED_TIME); // Update frame1 to the current time for the next frame

    float moveSpeed = 50.0f; // Set the movement speed of the player (units per second)
    float turnSpeed = 2.5f; // Set the turning speed of the player (radians per second)

    // **** Collision detection offsets and grid cells ****
    // Use a negative X probe when facing left, or a positive X probe when facing right
    int xo = 0;
    if (playerDeltaX < 0) {
        xo = -20; // Adjust the X offset for rendering based on the player's direction
    } else {
        xo = 20; // Adjust the X offset for rendering based on the player's direction
    }
    // Use a negative Y probe when facing up, or a positive Y probe when facing down (uses playerDeltaY, not X)
    int yo = 0;
    if (playerDeltaY < 0) {
        yo = -20; // Set negative Y buffer when moving/facing up
    } else {
        yo = 20; // Set positive Y buffer when moving/facing down
    }
    // Calculate the player's grid position and  X offsets for collision detection
    int playerGridX = playerX / mapSize; // Current map column containing the player center
    int playerGridX_Add_Xo = (playerX + xo) / mapSize; // Map column ahead along the X offset
    int playerGridX_Sub_Xo = (playerX - xo) / mapSize; // Map column behind along the X offset
    // Calculate the player's grid position and  Y offsets for collision detection
    int playerGridY = playerY / mapSize; // Current map row containing the player center
    int playerGridY_Add_Yo = (playerY + yo) / mapSize; // Map row ahead along the Y offset
    int playerGridY_Sub_Yo = (playerY - yo) / mapSize; // Map row behind along the Y offset

    // **** Buttons function ****
    if (Keys.w == 1) {
        // Check open floor (0) ahead in X before stepping forward horizontally
        if (map[playerGridY * mapX + playerGridX_Add_Xo] == 0) {
            playerX += playerDeltaX * moveSpeed * framesPerSecond; // Move the player forward in the X direction
        }
        // Check open floor (0) ahead in Y independently so player can slide along X walls
        if (map[playerGridY_Add_Yo * mapX + playerGridX] == 0) {
            playerY += playerDeltaY * moveSpeed * framesPerSecond; // Move the player forward in the Y direction
        }
    }
    if (Keys.a == 1) {
        playerAngle -= turnSpeed * framesPerSecond; // Move the player left
        if (playerAngle < 0) {
            playerAngle += 2 * PI; // Wrap around if the angle goes below 0
        }
        playerDeltaX = cos(playerAngle) * 5; // Calculate the change in X based on the angle
        playerDeltaY = sin(playerAngle) * 5; // Calculate the change in Y
    }
    if (Keys.s == 1) {
        // Check open floor (0) behind in X before backing up horizontally
        if (map[playerGridY * mapX + playerGridX_Sub_Xo] == 0) {
            playerX -= playerDeltaX * moveSpeed * framesPerSecond; // Move the player backward in the X direction
        }
        // Check open floor (0) behind in Y independently so player can slide when backing up
        if (map[playerGridY_Sub_Yo * mapX + playerGridX] == 0) {
            playerY -= playerDeltaY * moveSpeed * framesPerSecond; // Move the player backward in the Y direction
        }
    }
    if (Keys.d == 1) {
        playerAngle += turnSpeed * framesPerSecond; // Move the player right
        if (playerAngle > 2 * PI) {
            playerAngle -= 2 * PI; // Wrap around if the angle exceeds 2*PI
        }
        playerDeltaX = cos(playerAngle) * 5; // Calculate the change in X based on the angle
        playerDeltaY = sin(playerAngle) * 5; // Calculate the change in Y
    }
    glutPostRedisplay(); // Request a redraw of the scene

    // Clear the color and depth buffers
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    drawMap2D(); // Call the function to draw the 2D map
    drawRays2D(); // Call the function to draw the rays in 2D
    drawPlayer(); // Call the function to draw the player
    glutSwapBuffers();
}

void ButtonDown(unsigned char key, int x, int y) 
{
    if (key == 'w') {
        Keys.w = 1; // Set the state of the 'W' key to pressed
    }
    if (key == 'a') {
        Keys.a = 1; // Set the state of the 'A' key to pressed
    }
    if (key == 's') {
        Keys.s = 1; // Set the state of the 'S' key to pressed
    }
    if (key == 'd') {
        Keys.d = 1; // Set the state of the 'D' key to pressed
    }
    glutPostRedisplay(); // Request a redraw of the scene
}

void ButtonUp(unsigned char key, int x, int y) 
{
    if (key == 'w') {
        Keys.w = 0; // Set the state of the 'W' key to released
    }
    if (key == 'a') {
        Keys.a = 0; // Set the state of the 'A' key to released
    }
    if (key == 's') {
        Keys.s = 0; // Set the state of the 'S' key to released
    }
    if (key == 'd') {
        Keys.d = 0; // Set the state of the 'D' key to released
    }
    glutPostRedisplay(); // Request a redraw of the scene
}

void resize(int width, int height) 
{
    glutReshapeWindow(1024, 512);
}

// Function to initialize OpenGl and set up the projection matrix
void init()
{
    // Set the clear color to a shade of gray
    glClearColor(0.3, 0.3, 0.3, 0);
    // Set up the projection matrix for 2D rendering
    gluOrtho2D(0, 1024, 512, 0);
    // Initialize the player's position to (300, 300)
    playerX = 300; playerY = 300; playerAngle = 90 * Deg; 
    // Calculate the initial change in X based on the angle
    playerDeltaX = cos(playerAngle) * 5;
    // Calculate the initial change in Y based on the angle 
    playerDeltaY = sin(playerAngle) * 5; 
}

int main (int argc, char* argv[]) 
{
    // Initialize GLUT (OpenGL Utility Toolkit) and create a window
    glutInit(&argc, argv);
    // Set the display mode to double buffering and RGBA color
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    // Set the initial window size to 800x600 pixels
    glutInitWindowSize(1024, 510);
    // Set the initial window position on the screen to (200,200)
    glutInitWindowPosition(200,200);
    // Create a window with the title "KmiloC - Game"
    glutCreateWindow("KmiloC - Game");
    // Call the initialization function to set up OpenGL state
    init();
    // Register the display callback function to handle rendering
    glutDisplayFunc(display);
    // Register the reshape callback function to handle window resizing
    glutReshapeFunc(resize);
    // Register the keyboard callback function to handle key presses
    glutKeyboardFunc(ButtonDown);
    // Register the keyboard callback function to handle key releases
    glutKeyboardUpFunc(ButtonUp);
    // Enter the GLUT main loop, which handles events and rendering
    glutMainLoop();
}
