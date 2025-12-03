#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>

/* Global variables for animation */
float carX = 0.0f;  /* First car position for animation */
float car2X = 800.0f;  /* Second car position for animation */
int frameCounter = 0;  /* Frame counter for controlling light blink rate */
float oceanWavePhase = 0.0f;  /* Phase offset for animating ocean waves */

/* ============================================================================
 * DAY/NIGHT CYCLE VARIABLES
 * ============================================================================
 */
float sunPosition = 0.8f;      /* Sun Y position: 0.8 = zenith, -0.9 = set */
float moonPosition = -0.8f;    /* Moon Y position: 0.8 = zenith, -0.8 = set */
float sunSpeed = 0.006f;       /* Movement speed per frame - much faster transition */
float moonSpeed = 0.006f;      /* Moon movement speed - much faster transition */
int dayNightDirection = -1;    /* -1 for setting, 1 for rising */
int sunPauseCounter = 0;       /* Pause counter at peak (10 seconds) */
int moonPauseCounter = 0;      /* Moon pause counter at peak */
int dayCounter = 1;            /* Tracks number of complete day cycles */
float timeSpeed = 1.0f;        /* Time speed multiplier (0.5x to 5.0x) */
int isPaused = 0;              /* Pause/resume all animations */

/* Function declarations */
void init(void);
void update(int value);
void display(void);
void drawSky(void);
void drawSun(void);
void drawMoon(void);
void drawStars(void);
void drawBuildings(void);
void drawRoad(void);
void drawCars(void);
void drawSea(void);
void drawBeach(void);
void drawBeachObjects(void);
void updateSun(int value);
void updateMoon(int value);
void keyboard(unsigned char key, int x, int y);

/* Helper function for Mid-Point Circle Algorithm */
void drawCircleMidpoint(float cx, float cy, float r, float red, float green, float blue);

/* Helper function for DDA Line Algorithm */
void drawLineDDA(float x1, float y1, float x2, float y2, float red, float green, float blue);

/* Helper functions for stars and moon */
void drawPoint(int x, int y);
void midpointCircle(int xc, int yc, int r);
void plotCirclePoints(int xc, int yc, int x, int y);

/* Helper function for Bresenham line algorithm */
void bresenhamLine(int x1, int y1, int x2, int y2);
void plotLinePoints(int x, int y);

/* Helper functions for filled circles */
void drawFilledCircle(int xc, int yc, int r, float red, float green, float blue);
void drawFilledEllipse(int xc, int yc, int rx, int ry, float red, float green, float blue);

/* Cloud drawing function */
void drawCloud(float x, float y, float scale);

/* Helper function for drawing individual buildings */
void drawBuilding(float x, float y, float width, float height, float r, float g, float b, int hasWindows, int floors);
void drawWindow(float wx, float wy, float ww, float wh, int isLit);

/* Special building types */
void drawStripedBuilding(float x, float y, float width, float height, float r1, float g1, float b1, float r2, float g2, float b2);
void drawGlassBuilding(float x, float y, float width, float height);
void drawShopBuilding(float x, float y, float width, float height, float canopyR, float canopyG, float canopyB);

/* Nature and beach objects */
void drawTree(float x, float y, float scale);
void drawBush(float x, float y, float scale);
void drawUmbrella(float x, float y, float canopyR, float canopyG, float canopyB, float angle);
void ddaLine(float x1, float y1, float x2, float y2);

/* Cars */
void drawCar(float x, float y, float scale, float r, float g, float b);

/* Initialization function */
void init(void)
{
    /* Set dark blue background */
    glClearColor(0.0f, 0.05f, 0.15f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, 1920, 0, 1080, -1, 1);
}

/* Display callback function */
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);
    
    /* Draw scene elements in back-to-front order for proper layering */
    /* Layer 1: Sky (dynamic day/night gradient) */
    drawSky();
    
    /* Layer 2: Celestial objects (sun, moon, stars) */
    drawSun();   /* Sun rises and sets */
    drawMoon();  /* Moon rises when sun sets */
    drawStars(); /* Stars only visible at night */
    
    /* Layer 3: Buildings (background to foreground depth) */
    drawBuildings();
    
    /* Layer 4: Beach (sandy area before ocean) */
    drawBeach();
    
    /* Layer 5: Sea (ocean with waves and reflections) */
    drawSea();
    
    /* Layer 6: Road (with lamp posts and markings) */
    drawRoad();
    
    /* Layer 7: Cars and vegetation (on/near road) */
    drawCars();
    
    /* Layer 8: Beach objects (umbrellas on beach) */
    drawBeachObjects();
    
    glutSwapBuffers();
}

/* Draw Sky - dynamic gradient based on sun position (day/night transition) */
void drawSky(void)
{
    int i;
    float y1, y2;
    float r1, g1, b1;  /* Top color */
    float r2, g2, b2;  /* Bottom color */
    float r, g, b;
    int numStrips = 40;  /* Smooth gradient with more strips */
    
    /* Calculate day intensity based on sun position (0.0 = night, 1.0 = day) */
    float dayIntensity = (sunPosition + 0.9f) / 1.5f;
    if (dayIntensity < 0.0f) dayIntensity = 0.0f;
    if (dayIntensity > 1.0f) dayIntensity = 1.0f;
    
    /* Night colors */
    float nightR1 = 0.01f, nightG1 = 0.05f, nightB1 = 0.12f;  /* Top - very dark blue-black */
    float nightR2 = 0.12f, nightG2 = 0.32f, nightB2 = 0.48f;  /* Bottom - medium blue */
    
    /* Day colors - clearer, brighter sky */
    float dayR1 = 0.53f, dayG1 = 0.81f, dayB1 = 0.98f;  /* Top - clear bright blue sky */
    float dayR2 = 0.87f, dayG2 = 0.92f, dayB2 = 1.00f;  /* Bottom - very light blue/white (horizon) */
    
    /* Interpolate between night and day colors based on sun position */
    r1 = nightR1 + (dayR1 - nightR1) * dayIntensity;
    g1 = nightG1 + (dayG1 - nightG1) * dayIntensity;
    b1 = nightB1 + (dayB1 - nightB1) * dayIntensity;
    
    r2 = nightR2 + (dayR2 - nightR2) * dayIntensity;
    g2 = nightG2 + (dayG2 - nightG2) * dayIntensity;
    b2 = nightB2 + (dayB2 - nightB2) * dayIntensity;
    
    for (i = 0; i < numStrips; i++)
    {
        y1 = 250.0f + (i * 830.0f / numStrips);  /* Start above sea level */
        y2 = 250.0f + ((i + 1) * 830.0f / numStrips);
        
        /* Interpolate colors smoothly */
        r = r1 + (r2 - r1) * ((float)i / numStrips);
        g = g1 + (g2 - g1) * ((float)i / numStrips);
        b = b1 + (b2 - b1) * ((float)i / numStrips);
        
        glBegin(GL_QUADS);
        glColor3f(r, g, b);
        glVertex2f(0.0f, y1);
        glVertex2f(1920.0f, y1);
        
        r = r1 + (r2 - r1) * ((float)(i + 1) / numStrips);
        g = g1 + (g2 - g1) * ((float)(i + 1) / numStrips);
        b = b1 + (b2 - b1) * ((float)(i + 1) / numStrips);
        glColor3f(r, g, b);
        
        glVertex2f(1920.0f, y2);
        glVertex2f(0.0f, y2);
        glEnd();
    }
}

/* Draw Sun - bright yellow/orange circle that rises and sets */
void drawSun(void)
{
    /* Only draw sun if it's above horizon */
    if (sunPosition > -0.9f)
    {
        /* Calculate sun screen position */
        int sunX = 1650;  /* Right side of sky */
        int sunY = 250 + (int)(sunPosition * 700.0f);  /* Y position based on sunPosition - higher range */
        int sunRadius = 50;
        
        /* Sun color - bright yellow/orange */
        float sunR = 1.0f;
        float sunG = 0.95f;
        float sunB = 0.30f;
        
        /* Draw sun glow effect */
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        
        /* Outer glow - large, very transparent */
        glColor4f(1.0f, 0.92f, 0.40f, 0.15f);
        drawFilledCircle(sunX, sunY, sunRadius * 3, 1.0f, 0.92f, 0.40f);
        
        /* Middle glow */
        glColor4f(1.0f, 0.95f, 0.50f, 0.30f);
        drawFilledCircle(sunX, sunY, sunRadius * 2, 1.0f, 0.95f, 0.50f);
        
        glDisable(GL_BLEND);
        
        /* Main sun body - solid bright yellow */
        glColor3f(sunR, sunG, sunB);
        drawFilledCircle(sunX, sunY, sunRadius, sunR, sunG, sunB);
        
        /* Bright center */
        glColor3f(1.0f, 1.0f, 0.95f);
        drawFilledCircle(sunX, sunY, sunRadius / 2, 1.0f, 1.0f, 0.95f);
    }
}

/* Draw Moon using Mid-Point Circle Algorithm - Crescent (rises when sun sets) */
void drawMoon(void)
{
    /* Only draw moon if it's above horizon */
    if (moonPosition > -0.8f)
    {
        int moonX = 250;
        int moonY = 250 + (int)(moonPosition * 700.0f);  /* Y position based on moonPosition - higher range */
        int moonRadius = 40;
        int offsetX = 18;  /* Positive offset to flip crescent to left side */
        float rotationAngle = 15.0f;  /* Positive angle for bottom-to-top orientation */
        
        /* Calculate sky color based on sun position for proper moon masking */
        float dayIntensity = (sunPosition + 0.9f) / 1.5f;
        if (dayIntensity < 0.0f) dayIntensity = 0.0f;
        if (dayIntensity > 1.0f) dayIntensity = 1.0f;
        
        float nightR1 = 0.01f, nightG1 = 0.05f, nightB1 = 0.12f;
        float dayR1 = 0.35f, dayG1 = 0.55f, dayB1 = 0.95f;
        
        float skyR = nightR1 + (dayR1 - nightR1) * dayIntensity;
        float skyG = nightG1 + (dayG1 - nightG1) * dayIntensity;
        float skyB = nightB1 + (dayB1 - nightB1) * dayIntensity;
    
        /* Apply rotation transformation around moon center */
        glPushMatrix();
        
        /* Translate to moon center */
        glTranslatef((float)moonX, (float)moonY, 0.0f);
        
        /* Rotate around center - positive angle for bottom-to-top tilt */
        glRotatef(rotationAngle, 0.0f, 0.0f, 1.0f);
        
        /* Translate back */
        glTranslatef((float)-moonX, (float)-moonY, 0.0f);
        
        /* Draw main moon body - filled circle with soft yellow color */
        glColor3f(1.0f, 0.95f, 0.75f);
        drawFilledCircle(moonX, moonY, moonRadius, 1.0f, 0.95f, 0.75f);
        
        /* Draw overlapping circle using sky color to carve out crescent shape */
        /* Positive offset creates crescent on left side */
        glColor3f(skyR, skyG, skyB);
        drawFilledCircle(moonX + offsetX, moonY, moonRadius, skyR, skyG, skyB);
        
        /* Restore transformation matrix */
        glPopMatrix();
    }
}

/* Draw Stars - only visible at night, with twinkling effect */
void drawStars(void)
{
    /* Calculate day intensity - stars only visible at night */
    float dayIntensity = (sunPosition + 0.9f) / 1.5f;
    if (dayIntensity < 0.0f) dayIntensity = 0.0f;
    if (dayIntensity > 1.0f) dayIntensity = 1.0f;
    
    /* Star visibility: 1.0 at night (sunPosition < -0.3), 0.0 during day */
    float starVisibility = 1.0f - dayIntensity;
    if (starVisibility < 0.5f) return;  /* Don't draw stars during day or twilight */
    
    /* Fixed star positions for consistency */
    int starX[] = {50, 180, 420, 610, 850, 1050, 1250, 1420, 1650, 1820,
                   120, 340, 520, 680, 920, 1120, 1380, 1560, 1720, 1880,
                   90, 280, 460, 590, 780, 990, 1180, 1340, 1580, 1760,
                   160, 380, 550, 720, 880, 1080, 1290, 1480, 1640, 1850,
                   70, 220, 400, 640, 820, 1020, 1220, 1400, 1600, 1780};
    int starY[] = {950, 980, 920, 1000, 960, 940, 1020, 980, 950, 990,
                   1040, 900, 1010, 880, 1030, 920, 950, 1000, 880, 960,
                   880, 1020, 950, 920, 1000, 880, 960, 1030, 900, 1010,
                   920, 990, 880, 950, 1020, 900, 970, 920, 1000, 880,
                   1000, 940, 880, 970, 900, 960, 1010, 880, 940, 1020};
    int numStars = 50;
    int i;
    float brightness;
    
    glPointSize(2.5f);
    
    for (i = 0; i < numStars; i++)
    {
        /* Create blinking effect using sine wave with different phase for each star */
        brightness = 0.5f + 0.5f * sin((float)(frameCounter + i * 10) * 0.05f);
        /* Modulate brightness by star visibility (fade in/out with day/night) */
        brightness *= starVisibility;
        glColor3f(brightness, brightness, brightness);  /* Varying white brightness */
        drawPoint(starX[i], starY[i]);
    }
}

/* Draw Buildings - modular cityscape */
void drawBuildings(void)
{
    float baseY = 350.0f;  /* Buildings start from road level */
    
    /* Background buildings (darker, smaller for depth) */
    /* Far left background building */
    drawBuilding(50.0f, baseY, 80.0f, 200.0f, 0.08f, 0.15f, 0.28f, 1, 12);
    
    /* Left background cluster */
    drawBuilding(200.0f, baseY, 60.0f, 180.0f, 0.10f, 0.18f, 0.32f, 1, 10);
    drawBuilding(270.0f, baseY, 55.0f, 160.0f, 0.09f, 0.16f, 0.30f, 1, 9);
    
    /* Center background tall building */
    drawBuilding(650.0f, baseY, 90.0f, 380.0f, 0.12f, 0.20f, 0.35f, 1, 20);
    
    /* Right background buildings */
    drawBuilding(1100.0f, baseY, 70.0f, 220.0f, 0.10f, 0.18f, 0.32f, 1, 13);
    drawBuilding(1500.0f, baseY, 85.0f, 280.0f, 0.11f, 0.19f, 0.33f, 1, 16);
    drawBuilding(1700.0f, baseY, 65.0f, 190.0f, 0.09f, 0.17f, 0.31f, 1, 11);
    
    /* Foreground buildings (brighter, more detailed) */
    /* Left tall building with purple/brown tone */
    drawBuilding(80.0f, baseY, 100.0f, 320.0f, 0.28f, 0.22f, 0.32f, 1, 18);
    
    /* Yellow/beige medium building */
    drawBuilding(220.0f, baseY, 85.0f, 240.0f, 0.35f, 0.40f, 0.48f, 1, 14);
    
    /* SPECIAL: Tall striped building (center-left) - vertical stripes */
    drawStripedBuilding(330.0f, baseY, 75.0f, 280.0f, 0.18f, 0.26f, 0.38f, 0.22f, 0.30f, 0.42f);
    
    /* Main center building (tallest, with horizontal stripes) */
    drawBuilding(700.0f, baseY, 180.0f, 420.0f, 0.25f, 0.32f, 0.45f, 1, 24);
    
    /* SPECIAL: Right tall glass building with reflections */
    drawGlassBuilding(1250.0f, baseY, 95.0f, 400.0f);
    
    /* Far right striped building */
    drawStripedBuilding(1600.0f, baseY, 110.0f, 300.0f, 0.16f, 0.24f, 0.36f, 0.20f, 0.28f, 0.40f);
    
    /* SPECIAL: Shop building with red/white striped canopy */
    drawShopBuilding(1370.0f, baseY, 80.0f, 80.0f, 0.85f, 0.15f, 0.25f);
    
    /* NEW: Additional building 1 - Modern blue tower */
    drawBuilding(460.0f, baseY, 90.0f, 260.0f, 0.22f, 0.30f, 0.44f, 1, 15);
    
    /* NEW: Additional building 2 - Medium office building */
    drawBuilding(980.0f, baseY, 100.0f, 220.0f, 0.28f, 0.34f, 0.46f, 1, 13);
    
    /* NEW: Additional building 3 - Tall modern tower */
    drawBuilding(1100.0f, baseY, 85.0f, 340.0f, 0.20f, 0.28f, 0.42f, 1, 19);
}

/* Draw Road - with dashed lines and lamp posts */
void drawRoad(void)
{
    int i, dashStart;
    float roadBottom = 250.0f;
    float roadTop = 350.0f;
    int lampX;
    
    /* Draw main road surface - dark gray */
    glBegin(GL_QUADS);
    glColor3f(0.25f, 0.27f, 0.30f);  /* Dark gray */
    glVertex2f(0.0f, roadBottom);
    glVertex2f(1920.0f, roadBottom);
    glVertex2f(1920.0f, roadTop);
    glVertex2f(0.0f, roadTop);
    glEnd();
    
    /* Draw road edge lines (top and bottom) */
    glColor3f(0.4f, 0.42f, 0.45f);  /* Lighter gray */
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    /* Bottom edge */
    glVertex2f(0.0f, roadBottom);
    glVertex2f(1920.0f, roadBottom);
    /* Top edge */
    glVertex2f(0.0f, roadTop);
    glVertex2f(1920.0f, roadTop);
    glEnd();
    
    /* Draw center dashed line using Bresenham algorithm */
    glColor3f(0.90f, 0.85f, 0.50f);  /* Yellow-white */
    glPointSize(2.0f);
    
    /* Dashed line pattern: 40 pixels dash, 30 pixels gap */
    for (dashStart = 0; dashStart < 1920; dashStart += 70)
    {
        bresenhamLine(dashStart, 300, dashStart + 40, 300);
    }
    
    /* Calculate day intensity for lamp control */
    float dayIntensity = (sunPosition + 0.9f) / 1.5f;
    if (dayIntensity < 0.0f) dayIntensity = 0.0f;
    if (dayIntensity > 1.0f) dayIntensity = 1.0f;
    
    /* Lamps are off during day (dayIntensity > 0.3), on at night */
    float lampPower = (dayIntensity < 0.3f) ? 1.0f : 0.0f;
    
    /* Draw lamp posts at regular intervals */
    for (i = 0; i < 9; i++)
    {
        lampX = 170 + (i * 220);  /* Spacing of 220 pixels */
        
        /* Draw lamp post pole - vertical line */
        glColor3f(0.15f, 0.15f, 0.15f);  /* Very dark gray/black */
        glLineWidth(4.0f);
        glBegin(GL_LINES);
        glVertex2i(lampX, 350);   /* Bottom at road level */
        glVertex2i(lampX, 480);   /* Top of pole */
        glEnd();
        
        /* Draw lamp arm - horizontal extending line */
        glLineWidth(3.0f);
        glBegin(GL_LINES);
        glVertex2i(lampX, 480);
        glVertex2i(lampX, 490);
        glEnd();
        
        /* Calculate blinking effect using frame counter - only at night */
        /* Each lamp blinks at different phase based on its index */
        float blinkPhase = (frameCounter + i * 20) % 120;  /* 2 second cycle at 60 FPS */
        float brightness = (0.5f + 0.5f * (float)sin(blinkPhase * 3.14159f / 60.0f)) * lampPower;  /* Smooth sine wave, off during day */
        float glowScale = 0.7f + 0.3f * brightness;  /* Scale between 0.7 and 1.0 */
        
        /* Only draw glow and light at night */
        if (lampPower > 0.0f)
        {
            /* Use 2D transformation to scale the glow effect */
            glPushMatrix();
            glTranslatef((float)lampX, 490.0f, 0.0f);
            glScalef(glowScale, glowScale, 1.0f);
            glTranslatef((float)-lampX, -490.0f, 0.0f);
            
            /* Draw soft yellow glow around lamp using semi-transparent quads */
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            
            /* Outer glow - larger, more transparent, brightness modulated */
            glColor4f(0.95f, 0.85f, 0.50f, 0.15f * brightness);  /* Yellow with varying alpha */
            glBegin(GL_QUADS);
            glVertex2f(lampX - 35.0f, 490.0f + 35.0f);
            glVertex2f(lampX + 35.0f, 490.0f + 35.0f);
            glVertex2f(lampX + 35.0f, 490.0f - 35.0f);
            glVertex2f(lampX - 35.0f, 490.0f - 35.0f);
            glEnd();
            
            /* Inner glow - smaller, more opaque, brightness modulated */
            glColor4f(0.98f, 0.90f, 0.60f, 0.35f * brightness);  /* Brighter yellow */
            glBegin(GL_QUADS);
            glVertex2f(lampX - 20.0f, 490.0f + 20.0f);
            glVertex2f(lampX + 20.0f, 490.0f + 20.0f);
            glVertex2f(lampX + 20.0f, 490.0f - 20.0f);
            glVertex2f(lampX - 20.0f, 490.0f - 20.0f);
            glEnd();
            
            glDisable(GL_BLEND);
            
            glPopMatrix();
        }
        
        /* Draw lamp head using Midpoint Circle algorithm */
        if (lampPower > 0.0f)
        {
            /* Lamp is on at night - brightness modulated */
            glColor3f(0.95f * brightness, 0.88f * brightness, 0.55f * brightness);  /* Dimming yellow */
            drawFilledCircle(lampX, 490, 8, 0.95f * brightness, 0.88f * brightness, 0.55f * brightness);
            
            /* Draw lamp housing/fixture */
            glColor3f(0.12f, 0.12f, 0.12f);  /* Dark gray */
            drawFilledCircle(lampX, 490, 6, 0.12f, 0.12f, 0.12f);
            
            /* Draw bright center light - brightness modulated */
            glColor3f(1.0f * brightness, 0.95f * brightness, 0.70f * brightness);  /* Very bright yellow-white */
            drawFilledCircle(lampX, 490, 4, 1.0f * brightness, 0.95f * brightness, 0.70f * brightness);
        }
        else
        {
            /* Lamp is off during day - dark/grey */
            glColor3f(0.25f, 0.25f, 0.25f);  /* Dark gray */
            drawFilledCircle(lampX, 490, 8, 0.25f, 0.25f, 0.25f);
            
            /* Draw lamp housing/fixture */
            glColor3f(0.15f, 0.15f, 0.15f);  /* Very dark gray */
            drawFilledCircle(lampX, 490, 6, 0.15f, 0.15f, 0.15f);
        }
    }
    
    glLineWidth(1.0f);  /* Reset line width */
    glPointSize(1.0f);  /* Reset point size */
}

/* Draw Cars - stub */
void drawCars(void)
{
    /* Trees along the road - decorative vegetation */
    drawTree(150.0f, 350.0f, 0.8f);
    drawTree(520.0f, 350.0f, 0.9f);
    drawTree(880.0f, 350.0f, 0.85f);
    drawTree(1450.0f, 350.0f, 0.9f);
    drawTree(1750.0f, 350.0f, 0.8f);
    
    /* Bushes - smaller vegetation */
    drawBush(100.0f, 350.0f, 0.7f);
    drawBush(680.0f, 350.0f, 0.75f);
    drawBush(1300.0f, 350.0f, 0.7f);
    drawBush(1850.0f, 350.0f, 0.8f);
    
    /* Draw cars on the road */
    /* Red car moving left to right */
    drawCar(carX, 300.0f, 1.0f, 0.75f, 0.15f, 0.20f);
    
    /* White/silver car moving right to left */
    drawCar(car2X, 300.0f, 1.0f, 0.85f, 0.88f, 0.90f);
}

/* Draw Beach - sandy area between ocean and road */
void drawBeach(void)
{
    float beachBottom = 200.0f;  /* Where beach meets ocean */
    float beachTop = 250.0f;     /* Where beach meets road */
    int i, j;
    float y1, y2;
    float sandR, sandG, sandB;
    int numLayers = 5;
    
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    /* Draw curved transition strip between ocean and sand (foam/wave effect) */
    glBegin(GL_TRIANGLE_STRIP);
    for (i = 0; i <= 1920; i += 2)
    {
        float curveOffset = sin((float)i * 0.015f) * 6.0f;
        
        /* Top edge - sky blue and white mixture */
        glColor4f(0.7f, 0.85f, 0.95f, 0.95f);  /* Light sky blue-white */
        glVertex2f((float)i, beachBottom + curveOffset + 8.0f);
        
        /* Bottom edge - matches curve */
        glColor4f(0.6f, 0.75f, 0.85f, 0.85f);  /* Slightly darker blue-white */
        glVertex2f((float)i, beachBottom + curveOffset - 8.0f);
    }
    glEnd();
    
    /* Draw multi-layer sand gradient (light at bottom, darker at top) */
    /* Base color #727A87 (RGB: 114, 122, 135) = (0.447, 0.478, 0.529) at night */
    /* Day color #F2E9BE (RGB: 242, 233, 190) = (0.949, 0.914, 0.745) */
    
    /* Calculate day intensity for sand color */
    float dayIntensity = (sunPosition + 0.9f) / 1.5f;
    if (dayIntensity < 0.0f) dayIntensity = 0.0f;
    if (dayIntensity > 1.0f) dayIntensity = 1.0f;
    
    /* Night sand color */
    float nightSandR = 0.447f;
    float nightSandG = 0.478f;
    float nightSandB = 0.529f;
    
    /* Day sand color #F2E9BE */
    float daySandR = 0.949f;
    float daySandG = 0.914f;
    float daySandB = 0.745f;
    
    /* Interpolate between night and day sand colors */
    float baseSandR = nightSandR + (daySandR - nightSandR) * dayIntensity;
    float baseSandG = nightSandG + (daySandG - nightSandG) * dayIntensity;
    float baseSandB = nightSandB + (daySandB - nightSandB) * dayIntensity;
    
    for (i = 0; i < numLayers; i++)
    {
        y1 = beachBottom + (i * (beachTop - beachBottom) / numLayers);
        y2 = beachBottom + ((i + 1) * (beachTop - beachBottom) / numLayers);
        
        /* Gradient from lighter at bottom to slightly darker at top */
        glBegin(GL_QUADS);
        
        /* Bottom color - lighter */
        sandR = baseSandR + (0.05f * (float)i / numLayers);
        sandG = baseSandG + (0.05f * (float)i / numLayers);
        sandB = baseSandB + (0.05f * (float)i / numLayers);
        glColor3f(sandR, sandG, sandB);
        glVertex2f(0.0f, y1);
        glVertex2f(1920.0f, y1);
        
        /* Top color - slightly darker */
        sandR = baseSandR + (0.05f * (float)(i + 1) / numLayers);
        sandG = baseSandG + (0.05f * (float)(i + 1) / numLayers);
        sandB = baseSandB + (0.05f * (float)(i + 1) / numLayers);
        glColor3f(sandR, sandG, sandB);
        glVertex2f(1920.0f, y2);
        glVertex2f(0.0f, y2);
        glEnd();
    }
    
    /* Add subtle sand texture - very light horizontal lines */
    glColor4f(0.55f, 0.58f, 0.65f, 0.08f);
    glLineWidth(1.0f);
    for (i = 0; i < 15; i++)
    {
        float texY = beachBottom + 3 + (i * 3);
        glBegin(GL_LINES);
        glVertex2f(0.0f, texY);
        glVertex2f(1920.0f, texY);
        glEnd();
    }
    
    /* Add soft shadows under umbrellas - only where umbrellas exist */
    glColor4f(0.0f, 0.0f, 0.0f, 0.10f);  /* Black shadow with realistic alpha */
    for (i = 0; i < 4; i++)  /* Only 4 shadows for 4 umbrellas */
    {
        float ux = 560.0f + (i * 200.0f);  /* Centered on screen */
        float uy = 220.0f - 5.0f;
        
        /* Draw ellipse shadow */
        glBegin(GL_POLYGON);
        for (j = 0; j < 20; j++)
        {
            float angle = (float)j / 20.0f * 2.0f * 3.14159f;
            float sx = ux + 25.0f * cos(angle);
            float sy = uy + 8.0f * sin(angle);
            glVertex2f(sx, sy);
        }
        glEnd();
    }
    
    glDisable(GL_BLEND);
}

/* Draw Sea - with waves and reflections */
void drawSea(void)
{
    int i, waveY;
    float seaTop = 200.0f;
    float waveAmplitude = 8.0f;
    
    /* Draw sea background with curved top edge and gradient (darker at bottom) */
    glBegin(GL_TRIANGLE_STRIP);
    for (i = 0; i <= 1920; i += 5)
    {
        /* Top edge - curved with sine wave */
        float curveOffset = sin((float)i * 0.015f) * 6.0f;
        glColor3f(0.13f, 0.52f, 0.68f);
        glVertex2f((float)i, seaTop + curveOffset);
        
        /* Bottom edge - straight */
        glColor3f(0.08f, 0.35f, 0.50f);
        glVertex2f((float)i, 0.0f);
    }
    glEnd();
    
    /* Draw multiple wave layers using 2D transformation for animation */
    /* Wave layer 1 - lighter blue waves (animated) */
    glColor3f(0.18f, 0.60f, 0.75f);
    glLineWidth(2.0f);
    for (i = 0; i < 5; i++)
    {
        int baseY = 180 - (i * 30);
        glPushMatrix();
        /* Apply horizontal translation for wave movement */
        float xShift = fmod(oceanWavePhase * 1.5f + (float)i * 20.0f, 100.0f);
        glTranslatef(xShift, 0.0f, 0.0f);
        
        glBegin(GL_LINE_STRIP);
        for (int x = -100; x <= 1920; x += 5)
        {
            float curve = sin((float)x * 0.01f + (float)i * 0.3f) * 4.0f;
            glVertex2f((float)x, (float)baseY + curve);
        }
        glEnd();
        glPopMatrix();
    }
    
    /* Wave layer 2 - medium blue waves (animated slower) */
    glColor3f(0.15f, 0.55f, 0.70f);
    for (i = 0; i < 4; i++)
    {
        int baseY = 165 - (i * 30);
        glPushMatrix();
        /* Apply horizontal translation for wave movement */
        float xShift = fmod(oceanWavePhase * 1.0f + (float)i * 25.0f, 120.0f);
        glTranslatef(xShift, 0.0f, 0.0f);
        
        glBegin(GL_LINE_STRIP);
        for (int x = -120; x <= 1920; x += 5)
        {
            float curve = sin((float)x * 0.008f + (float)i * 0.5f) * 3.5f;
            glVertex2f((float)x, (float)baseY + curve);
        }
        glEnd();
        glPopMatrix();
    }
    
    /* Wave layer 3 - darker waves at bottom (animated slowest) */
    glColor3f(0.10f, 0.45f, 0.60f);
    for (i = 0; i < 3; i++)
    {
        int baseY = 100 - (i * 25);
        glPushMatrix();
        /* Apply horizontal translation for wave movement */
        float xShift = fmod(oceanWavePhase * 0.7f + (float)i * 30.0f, 150.0f);
        glTranslatef(xShift, 0.0f, 0.0f);
        
        glBegin(GL_LINE_STRIP);
        for (int x = -150; x <= 1920; x += 5)
        {
            float curve = sin((float)x * 0.006f + (float)i * 0.7f) * 3.0f;
            glVertex2f((float)x, (float)baseY + curve);
        }
        glEnd();
        glPopMatrix();
    }
    glLineWidth(1.0f);  /* Reset line width */
}

/* Draw Beach Objects - umbrellas and decorations */
void drawBeachObjects(void)
{
    /* Beach umbrellas centered on screen */
    /* Positioned on beach area (y = 200-250) */
    /* Spacing: ~200 pixels apart, centered at x=960 */
    drawUmbrella(560.0f, 220.0f, 0.85f, 0.35f, 0.25f, -8.0f);   /* Red - tilted left */
    drawUmbrella(760.0f, 225.0f, 0.90f, 0.45f, 0.30f, 5.0f);    /* Orange-red - tilted right */
    drawUmbrella(960.0f, 222.0f, 0.85f, 0.35f, 0.25f, -12.0f);  /* Red - tilted left more */
    drawUmbrella(1160.0f, 228.0f, 0.88f, 0.40f, 0.28f, 10.0f);   /* Red-orange - tilted right more */
}

/* Draw striped building with alternating vertical rectangles */
void drawStripedBuilding(float x, float y, float width, float height, float r1, float g1, float b1, float r2, float g2, float b2)
{
    int i;
    int numStripes;
    float stripeWidth;
    float currentX;
    
    /* Calculate day intensity for building colors */
    float dayIntensity = (sunPosition + 0.9f) / 1.5f;
    if (dayIntensity < 0.0f) dayIntensity = 0.0f;
    if (dayIntensity > 1.0f) dayIntensity = 1.0f;
    
    /* Lighten colors during day */
    float dayR1 = r1 + (0.35f * dayIntensity);
    float dayG1 = g1 + (0.35f * dayIntensity);
    float dayB1 = b1 + (0.35f * dayIntensity);
    float dayR2 = r2 + (0.35f * dayIntensity);
    float dayG2 = g2 + (0.35f * dayIntensity);
    float dayB2 = b2 + (0.35f * dayIntensity);
    if (dayR1 > 1.0f) dayR1 = 1.0f;
    if (dayG1 > 1.0f) dayG1 = 1.0f;
    if (dayB1 > 1.0f) dayB1 = 1.0f;
    if (dayR2 > 1.0f) dayR2 = 1.0f;
    if (dayG2 > 1.0f) dayG2 = 1.0f;
    if (dayB2 > 1.0f) dayB2 = 1.0f;
    
    /* Calculate stripe width - aim for 8-12 vertical stripes */
    numStripes = (int)(width / 8.0f);
    if (numStripes < 6) numStripes = 6;
    if (numStripes > 15) numStripes = 15;
    
    stripeWidth = width / (float)numStripes;
    
    /* Draw alternating vertical stripes */
    for (i = 0; i < numStripes; i++)
    {
        currentX = x + (i * stripeWidth);
        
        glBegin(GL_QUADS);
        /* Alternate between two colors */
        if (i % 2 == 0)
        {
            glColor3f(dayR1, dayG1, dayB1);
        }
        else
        {
            glColor3f(dayR2, dayG2, dayB2);
        }
        
        glVertex2f(currentX, y);
        glVertex2f(currentX + stripeWidth, y);
        glVertex2f(currentX + stripeWidth, y + height);
        glVertex2f(currentX, y + height);
        glEnd();
    }
    
    /* Draw building outline */
    glColor3f(dayR1 * 0.6f, dayG1 * 0.6f, dayB1 * 0.6f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
    
    /* Add windows on stripes - only lit at night */
    for (i = 1; i < numStripes - 1; i += 2)
    {
        int floor;
        int numFloors = (int)(height / 20.0f);
        currentX = x + (i * stripeWidth);
        
        for (floor = 0; floor < numFloors; floor++)
        {
            float wy = y + 10.0f + (floor * (height / numFloors));
            /* Fixed pattern based on position */
            int fixedValue = ((int)(currentX * 3 + wy * 7 + floor * 5)) % 100;
            
            if (fixedValue < 50)  /* 50% chance of window */
            {
                glBegin(GL_QUADS);
                
                /* Window color based on day/night */
                if (dayIntensity < 0.3f)
                {
                    /* Night - lit window */
                    glColor3f(0.95f, 0.85f, 0.50f);
                }
                else
                {
                    /* Day - light blue glass reflection */
                    glColor3f(0.70f, 0.85f, 0.95f);
                }
                
                glVertex2f(currentX + stripeWidth * 0.25f, wy);
                glVertex2f(currentX + stripeWidth * 0.75f, wy);
                glVertex2f(currentX + stripeWidth * 0.75f, wy + 8.0f);
                glVertex2f(currentX + stripeWidth * 0.25f, wy + 8.0f);
                glEnd();
            }
        }
    }
    
    glLineWidth(1.0f);
}

/* Draw glass building with diagonal reflections */
void drawGlassBuilding(float x, float y, float width, float height)
{
    int i, j;
    float panelWidth, panelHeight;
    int numCols, numRows;
    
    /* Calculate day intensity for building colors */
    float dayIntensity = (sunPosition + 0.9f) / 1.5f;
    if (dayIntensity < 0.0f) dayIntensity = 0.0f;
    if (dayIntensity > 1.0f) dayIntensity = 1.0f;
    
    /* Building body color - lighter during day */
    float bodyR = 0.18f + (0.35f * dayIntensity);
    float bodyG = 0.28f + (0.40f * dayIntensity);
    float bodyB = 0.42f + (0.35f * dayIntensity);
    
    /* Main building body - blue-tinted glass */
    glBegin(GL_QUADS);
    glColor3f(bodyR, bodyG, bodyB);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
    
    /* Glass panel reflections */
    numCols = 6;
    numRows = (int)(height / 20.0f);
    panelWidth = width / numCols;
    panelHeight = height / numRows;
    
    /* Draw glass panels with reflection effect */
    for (i = 0; i < numRows; i++)
    {
        for (j = 0; j < numCols; j++)
        {
            float px = x + (j * panelWidth);
            float py = y + (i * panelHeight);
            int isReflective = (i + j) % 3;
            
            if (isReflective == 0)
            {
                /* Bright reflection - sky/light reflection */
                glEnable(GL_BLEND);
                glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                
                /* Brighter reflection during day */
                float reflectAlpha = 0.4f + (0.3f * dayIntensity);
                glColor4f(0.60f, 0.75f, 0.85f, reflectAlpha);
                
                /* Diagonal reflection stripe */
                glBegin(GL_QUADS);
                glVertex2f(px, py);
                glVertex2f(px + panelWidth * 0.6f, py);
                glVertex2f(px + panelWidth, py + panelHeight * 0.4f);
                glVertex2f(px + panelWidth * 0.4f, py + panelHeight * 0.4f);
                glEnd();
                
                glDisable(GL_BLEND);
            }
            else if (isReflective == 1)
            {
                /* Fixed pattern for windows - lit only at night */
                int fixedValue = ((int)(px * 5 + py * 11 + i * 7 + j * 3)) % 100;
                if (fixedValue < 40)
                {
                    glBegin(GL_QUADS);
                    
                    if (dayIntensity < 0.3f)
                    {
                        /* Night - lit window inside */
                        glColor3f(0.90f, 0.80f, 0.45f);
                    }
                    else
                    {
                        /* Day - light blue glass reflection */
                        glColor3f(0.65f, 0.80f, 0.92f);
                    }
                    
                    glVertex2f(px + panelWidth * 0.15f, py + panelHeight * 0.15f);
                    glVertex2f(px + panelWidth * 0.85f, py + panelHeight * 0.15f);
                    glVertex2f(px + panelWidth * 0.85f, py + panelHeight * 0.85f);
                    glVertex2f(px + panelWidth * 0.15f, py + panelHeight * 0.85f);
                    glEnd();
                }
            }
            
            /* Panel frame */
            glColor3f(0.12f, 0.18f, 0.28f);
            glLineWidth(1.5f);
            glBegin(GL_LINE_LOOP);
            glVertex2f(px, py);
            glVertex2f(px + panelWidth, py);
            glVertex2f(px + panelWidth, py + panelHeight);
            glVertex2f(px, py + panelHeight);
            glEnd();
        }
    }
    
    /* Building outline */
    glColor3f(0.10f, 0.15f, 0.25f);
    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
    
    glLineWidth(1.0f);
}

/* Draw shop building with colored canopy */
void drawShopBuilding(float x, float y, float width, float height, float canopyR, float canopyG, float canopyB)
{
    float canopyHeight = height * 0.25f;
    float canopyWidth = width * 1.15f;
    int i;
    int numStripes = 8;
    float stripeWidth = canopyWidth / numStripes;
    
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    
    /* Main shop body - lighter color */
    glBegin(GL_QUADS);
    glColor3f(0.92f, 0.88f, 0.82f);  /* Light beige/cream */
    glVertex2f(0.0f, 0.0f);
    glVertex2f(width, 0.0f);
    glVertex2f(width, height);
    glVertex2f(0.0f, height);
    glEnd();
    
    /* Shop outline */
    glColor3f(0.50f, 0.45f, 0.40f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(width, 0.0f);
    glVertex2f(width, height);
    glVertex2f(0.0f, height);
    glEnd();
    
    /* Large display window */
    glColor3f(0.30f, 0.45f, 0.55f);  /* Blue-tinted glass */
    glBegin(GL_QUADS);
    glVertex2f(width * 0.1f, height * 0.15f);
    glVertex2f(width * 0.9f, height * 0.15f);
    glVertex2f(width * 0.9f, height * 0.75f);
    glVertex2f(width * 0.1f, height * 0.75f);
    glEnd();
    
    /* Window frame */
    glColor3f(0.35f, 0.30f, 0.25f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(width * 0.1f, height * 0.15f);
    glVertex2f(width * 0.9f, height * 0.15f);
    glVertex2f(width * 0.9f, height * 0.75f);
    glVertex2f(width * 0.1f, height * 0.75f);
    glEnd();
    
    /* Striped awning/canopy */
    glPushMatrix();
    glTranslatef(-canopyWidth * 0.075f, height, 0.0f);
    
    /* Draw striped canopy */
    for (i = 0; i < numStripes; i++)
    {
        float cx = i * stripeWidth;
        
        glBegin(GL_QUADS);
        /* Alternate between canopy color and white */
        if (i % 2 == 0)
        {
            glColor3f(canopyR, canopyG, canopyB);
        }
        else
        {
            glColor3f(0.95f, 0.95f, 0.95f);  /* White stripe */
        }
        
        /* Curved canopy effect - slightly extended at edges */
        glVertex2f(cx, 0.0f);
        glVertex2f(cx + stripeWidth, 0.0f);
        glVertex2f(cx + stripeWidth, canopyHeight * 0.9f);
        glVertex2f(cx, canopyHeight * 0.9f);
        glEnd();
    }
    
    /* Canopy edge/outline */
    glColor3f(canopyR * 0.7f, canopyG * 0.7f, canopyB * 0.7f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.0f, canopyHeight * 0.9f);
    glVertex2f(canopyWidth, canopyHeight * 0.9f);
    glVertex2f(canopyWidth, 0.0f);
    glEnd();
    
    glPopMatrix();
    
    /* Shop sign/text area (simplified rectangle) */
    glColor3f(canopyR * 0.85f, canopyG * 0.85f, canopyB * 0.85f);
    glBegin(GL_QUADS);
    glVertex2f(width * 0.2f, height + canopyHeight * 0.3f);
    glVertex2f(width * 0.8f, height + canopyHeight * 0.3f);
    glVertex2f(width * 0.8f, height + canopyHeight * 0.6f);
    glVertex2f(width * 0.2f, height + canopyHeight * 0.6f);
    glEnd();
    
    glPopMatrix();
    glLineWidth(1.0f);
}

/* ============================================================================
 * MIDPOINT CIRCLE ALGORITHM
 * ============================================================================
 * Purpose: Efficiently draw circles using integer arithmetic
 * Complexity: O(r) where r is the radius
 * Algorithm: Uses 8-way symmetry and decision parameter to minimize calculations
 * ============================================================================
 */

/* Helper function to plot 8 symmetrical circle points */
void plotCirclePoints(int xc, int yc, int x, int y)
{
    /* Plot all 8 octants using symmetry */
    glVertex2i(xc + x, yc + y);  /* Octant 1 */
    glVertex2i(xc - x, yc + y);  /* Octant 2 */
    glVertex2i(xc + x, yc - y);  /* Octant 3 */
    glVertex2i(xc - x, yc - y);  /* Octant 4 */
    glVertex2i(xc + y, yc + x);  /* Octant 5 */
    glVertex2i(xc - y, yc + x);  /* Octant 6 */
    glVertex2i(xc + y, yc - x);  /* Octant 7 */
    glVertex2i(xc - y, yc - x);  /* Octant 8 */
}

/* Midpoint Circle Algorithm - pure C implementation */
void midpointCircle(int xc, int yc, int r)
{
    int x = 0;
    int y = r;
    int p = 1 - r;  /* Initial decision parameter */
    
    glBegin(GL_POINTS);
    
    /* Draw circle using 8-way symmetry */
    while (x <= y)
    {
        plotCirclePoints(xc, yc, x, y);
        
        /* Update decision parameter and coordinates */
        if (p < 0)
        {
            /* Midpoint inside circle, choose E pixel */
            x = x + 1;
            p = p + (2 * x) + 1;
        }
        else
        {
            /* Midpoint outside circle, choose SE pixel */
            x = x + 1;
            y = y - 1;
            p = p + (2 * x) + 1 - (2 * y);
        }
    }
    
    glEnd();
}

/* Helper function to draw a point */
void drawPoint(int x, int y)
{
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

/* ============================================================================
 * BRESENHAM LINE ALGORITHM
 * ============================================================================
 * Purpose: Draw lines using only integer arithmetic (faster than DDA)
 * Complexity: O(max(dx, dy))
 * Algorithm: Uses decision parameter to choose pixels along the line
 * Advantage: No floating-point calculations, very fast
 * ============================================================================
 */

/* Helper function to plot line points for Bresenham */
void plotLinePoints(int x, int y)
{
    glVertex2i(x, y);
}

/* Bresenham Line Algorithm - pure C implementation */
void bresenhamLine(int x1, int y1, int x2, int y2)
{
    int dx, dy, p, x, y;
    int xIncrement, yIncrement;
    int i;
    
    dx = x2 - x1;
    dy = y2 - y1;
    
    /* Handle absolute values and direction */
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    
    xIncrement = (x2 > x1) ? 1 : -1;
    yIncrement = (y2 > y1) ? 1 : -1;
    
    x = x1;
    y = y1;
    
    glBegin(GL_POINTS);
    
    if (dx > dy)
    {
        /* Slope < 1: step along x-axis */
        p = (2 * dy) - dx;  /* Initial decision parameter */
        
        for (i = 0; i <= dx; i++)
        {
            plotLinePoints(x, y);
            
            if (p >= 0)
            {
                y = y + yIncrement;  /* Choose NE or SE pixel */
                p = p + (2 * dy) - (2 * dx);
            }
            else
            {
                p = p + (2 * dy);  /* Choose E pixel */
            }
            x = x + xIncrement;
        }
    }
    else
    {
        /* Slope >= 1: step along y-axis */
        p = (2 * dx) - dy;  /* Initial decision parameter */
        
        for (i = 0; i <= dy; i++)
        {
            plotLinePoints(x, y);
            
            if (p >= 0)
            {
                x = x + xIncrement;  /* Choose NE or NW pixel */
                p = p + (2 * dx) - (2 * dy);
            }
            else
            {
                p = p + (2 * dx);  /* Choose N pixel */
            }
            y = y + yIncrement;
        }
    }
    
    glEnd();
}

/* Draw filled circle using scan-line algorithm with Midpoint Circle */
void drawFilledCircle(int xc, int yc, int r, float red, float green, float blue)
{
    int x = 0;
    int y = r;
    int p = 1 - r;
    int i;
    
    /* Note: Color should be set BEFORE calling this function for alpha support */
    /* This function only uses RGB parameters for non-blended circles */
    
    while (x <= y)
    {
        /* Draw horizontal lines to fill circle - using current color */
        glBegin(GL_LINES);
        /* Fill octants */
        glVertex2i(xc - x, yc + y);
        glVertex2i(xc + x, yc + y);
        glEnd();
        
        glBegin(GL_LINES);
        glVertex2i(xc - x, yc - y);
        glVertex2i(xc + x, yc - y);
        glEnd();
        
        glBegin(GL_LINES);
        glVertex2i(xc - y, yc + x);
        glVertex2i(xc + y, yc + x);
        glEnd();
        
        glBegin(GL_LINES);
        glVertex2i(xc - y, yc - x);
        glVertex2i(xc + y, yc - x);
        glEnd();
        
        if (p < 0)
        {
            x = x + 1;
            p = p + (2 * x) + 1;
        }
        else
        {
            x = x + 1;
            y = y - 1;
            p = p + (2 * x) + 1 - (2 * y);
        }
    }
}

/* ============================================================================
 * CARTOON CLOUD DRAWING FUNCTIONS
 * ============================================================================
 */

/* Draw a filled ellipse (stretched circle) for cloud base */
void drawFilledEllipse(int xc, int yc, int rx, int ry, float red, float green, float blue)
{
    int x, y;
    
    glColor3f(red, green, blue);
    
    /* Simple ellipse drawing using parametric approach */
    for (y = -ry; y <= ry; y++)
    {
        /* Calculate x bounds for this y using ellipse equation: x^2/rx^2 + y^2/ry^2 = 1 */
        int xBound = (int)(rx * sqrt(1.0 - ((float)(y * y) / (float)(ry * ry))));
        
        glBegin(GL_LINES);
        glVertex2i(xc - xBound, yc + y);
        glVertex2i(xc + xBound, yc + y);
        glEnd();
    }
}

/* Draw a single cartoon cloud using Midpoint Circle Algorithm
 * Parameters:
 *   x, y: Position where cloud should be drawn
 *   scale: Size multiplier (1.0 = normal size)
 */
void drawCloud(float x, float y, float scale)
{
    /* Cloud color - soft aqua-white (as requested) */
    float cloudR = 0.90f;
    float cloudG = 0.99f;
    float cloudB = 0.99f;
    
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    
    /* Scale the entire cloud */
    int centerRadius = (int)(40 * scale);
    int leftRadius = (int)(35 * scale);
    int rightRadius = (int)(30 * scale);
    int topRadius = (int)(28 * scale);
    
    /* Set color for all cloud parts */
    glColor3f(cloudR, cloudG, cloudB);
    
    /* Draw overlapping circles to form cloud shape */
    
    /* 1. Large center circle */
    drawFilledCircle(0, 0, centerRadius, cloudR, cloudG, cloudB);
    
    /* 2. Medium circle on the left */
    drawFilledCircle((int)(-30 * scale), (int)(-5 * scale), leftRadius, cloudR, cloudG, cloudB);
    
    /* 3. Medium/small circle on the right */
    drawFilledCircle((int)(30 * scale), (int)(-5 * scale), rightRadius, cloudR, cloudG, cloudB);
    
    /* 4. Small circle on top (optional 4th circle for extra fluffiness) */
    drawFilledCircle(0, (int)(20 * scale), topRadius, cloudR, cloudG, cloudB);
    
    /* 5. Draw soft base oval (wide stretched ellipse) to smooth the bottom */
    drawFilledEllipse(0, (int)(-15 * scale), (int)(50 * scale), (int)(20 * scale), cloudR, cloudG, cloudB);
    
    glPopMatrix();
}

/* Draw a window - helper function */
void drawWindow(float wx, float wy, float ww, float wh, int isLit)
{
    glBegin(GL_QUADS);
    if (isLit)
    {
        /* Lit window - yellow/orange */
        glColor3f(0.95f, 0.85f, 0.50f);
    }
    else
    {
        /* Dark window */
        glColor3f(0.10f, 0.15f, 0.22f);
    }
    glVertex2f(wx, wy);
    glVertex2f(wx + ww, wy);
    glVertex2f(wx + ww, wy + wh);
    glVertex2f(wx, wy + wh);
    glEnd();
}

/* Draw a single building using transformations - Enhanced with window control */
void drawBuilding(float x, float y, float width, float height, float r, float g, float b, int hasWindows, int floors)
{
    int row, col;
    int numRows, numCols;
    float windowWidth, windowHeight;
    float windowSpacingX, windowSpacingY;
    float startX, startY;
    int isLit;
    int fixedValue;
    
    /* Calculate day intensity for building colors and lights */
    float dayIntensity = (sunPosition + 0.9f) / 1.5f;
    if (dayIntensity < 0.0f) dayIntensity = 0.0f;
    if (dayIntensity > 1.0f) dayIntensity = 1.0f;
    
    /* Adjust building color based on time of day (lighter during day, darker at night) */
    float dayR = r + (0.3f * dayIntensity);  /* Lighter during day */
    float dayG = g + (0.3f * dayIntensity);
    float dayB = b + (0.3f * dayIntensity);
    if (dayR > 1.0f) dayR = 1.0f;
    if (dayG > 1.0f) dayG = 1.0f;
    if (dayB > 1.0f) dayB = 1.0f;
    
    /* Draw building main body */
    glBegin(GL_QUADS);
    glColor3f(dayR, dayG, dayB);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
    
    /* Draw building outline/edges */
    glColor3f(r * 0.7f, g * 0.7f, b * 0.7f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
    
    /* Draw windows if requested */
    if (hasWindows)
    {
        /* Use floors parameter if specified, otherwise calculate */
        if (floors > 0)
        {
            numRows = floors;
        }
        else
        {
            numRows = (int)(height / 20.0f);  /* Default: ~20 pixels per floor */
            if (numRows < 3) numRows = 3;
        }
        
        /* Calculate window dimensions */
        windowHeight = (height * 0.7f) / numRows;  /* 70% of height for windows */
        windowWidth = width * 0.12f;  /* Window width proportional to building */
        
        /* Calculate number of columns based on width */
        numCols = (int)(width / (windowWidth + 10.0f));
        if (numCols < 2) numCols = 2;
        if (numCols > 8) numCols = 8;  /* Maximum 8 columns */
        
        /* Calculate spacing */
        windowSpacingX = (width - (numCols * windowWidth)) / (numCols + 1);
        windowSpacingY = (height - (numRows * windowHeight)) / (numRows + 1);
        
        /* Draw windows in nested loops (rows and columns) */
        for (row = 0; row < numRows; row++)
        {
            for (col = 0; col < numCols; col++)
            {
                /* Calculate window position in absolute coordinates */
                startX = x + windowSpacingX + (col * (windowWidth + windowSpacingX));
                startY = y + windowSpacingY + (row * (windowHeight + windowSpacingY));
                
                /* Use fixed deterministic pattern based on position - NO randomness */
                fixedValue = ((int)(startX * 7 + startY * 13 + row * 11 + col * 5)) % 100;
                
                /* 55-65% of windows are lit at night, all off during day */
                isLit = (fixedValue < 60 && dayIntensity < 0.3f) ? 1 : 0;
                
                /* Draw the window directly at absolute position */
                glBegin(GL_QUADS);
                if (isLit)
                {
                    /* Lit window - warm yellow/orange glow (night only) */
                    glColor3f(0.95f, 0.85f, 0.50f);
                }
                else if (dayIntensity > 0.3f)
                {
                    /* Daytime window - light blue/white (glass reflection) */
                    glColor3f(0.70f, 0.85f, 0.95f);
                }
                else
                {
                    /* Dark window - very dark blue/gray (night, unlit) */
                    glColor3f(0.08f, 0.12f, 0.18f);
                }
                glVertex2f(startX, startY);
                glVertex2f(startX + windowWidth, startY);
                glVertex2f(startX + windowWidth, startY + windowHeight);
                glVertex2f(startX, startY + windowHeight);
                glEnd();
                
                /* Draw window frame */
                glColor3f(r * 0.5f, g * 0.5f, b * 0.5f);
                glLineWidth(1.0f);
                glBegin(GL_LINE_LOOP);
                glVertex2f(startX, startY);
                glVertex2f(startX + windowWidth, startY);
                glVertex2f(startX + windowWidth, startY + windowHeight);
                glVertex2f(startX, startY + windowHeight);
                glEnd();
            }
        }
    }
    
    glLineWidth(1.0f);  /* Reset line width */
}

/* Mid-Point Circle Algorithm implementation (float version) */
void drawCircleMidpoint(float cx, float cy, float r, float red, float green, float blue)
{
    float x = 0.0f;
    float y = r;
    float p = 1.0f - r;
    
    glColor3f(red, green, blue);
    glBegin(GL_POINTS);
    
    while (x <= y)
    {
        /* Plot 8 symmetrical points */
        glVertex2f(cx + x, cy + y);
        glVertex2f(cx - x, cy + y);
        glVertex2f(cx + x, cy - y);
        glVertex2f(cx - x, cy - y);
        glVertex2f(cx + y, cy + x);
        glVertex2f(cx - y, cy + x);
        glVertex2f(cx + y, cy - x);
        glVertex2f(cx - y, cy - x);
        
        if (p < 0)
        {
            x = x + 1.0f;
            p = p + (2.0f * x) + 1.0f;
        }
        else
        {
            x = x + 1.0f;
            y = y - 1.0f;
            p = p + (2.0f * x) + 1.0f - (2.0f * y);
        }
    }
    
    glEnd();
}

/* DDA Line Algorithm implementation */
void drawLineDDA(float x1, float y1, float x2, float y2, float red, float green, float blue)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    float steps, xIncrement, yIncrement;
    float x = x1;
    float y = y1;
    int i;
    
    /* Determine number of steps */
    if (fabs(dx) > fabs(dy))
        steps = fabs(dx);
    else
        steps = fabs(dy);
    
    xIncrement = dx / steps;
    yIncrement = dy / steps;
    
    glColor3f(red, green, blue);
    glBegin(GL_POINTS);
    
    for (i = 0; i <= steps; i++)
    {
        glVertex2f(x, y);
        x = x + xIncrement;
        y = y + yIncrement;
    }
    
    glEnd();
}

/* ============================================================================
 * DDA (DIGITAL DIFFERENTIAL ANALYZER) LINE ALGORITHM
 * ============================================================================
 * Purpose: Draw smooth lines using incremental calculations
 * Complexity: O(max(dx, dy))
 * Algorithm: Uses floating-point increments for smooth line rendering
 * Advantage: Simpler than Bresenham, produces smooth lines
 * Disadvantage: Slower due to floating-point operations
 * ============================================================================
 */

/* DDA Line Algorithm - pure C implementation for lines */
void ddaLine(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    float steps, xIncrement, yIncrement;
    float x = x1;
    float y = y1;
    int i;
    
    /* Determine number of steps (maximum of |dx| or |dy|) */
    if (fabs(dx) > fabs(dy))
        steps = fabs(dx);
    else
        steps = fabs(dy);
    
    /* Calculate increments for each step */
    xIncrement = dx / steps;
    yIncrement = dy / steps;
    
    glBegin(GL_POINTS);
    
    /* Draw line by incrementing position */
    for (i = 0; i <= (int)steps; i++)
    {
        glVertex2f(x, y);
        x = x + xIncrement;
        y = y + yIncrement;
    }
    
    glEnd();
}

/* Draw a tree with trunk and circular leaves */
void drawTree(float x, float y, float scale)
{
    float trunkWidth = 12.0f * scale;
    float trunkHeight = 40.0f * scale;
    float leavesRadius = 25.0f * scale;
    
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    
    /* Draw trunk - brown rectangle */
    glColor3f(0.35f, 0.25f, 0.15f);
    glBegin(GL_QUADS);
    glVertex2f(-trunkWidth / 2.0f, 0.0f);
    glVertex2f(trunkWidth / 2.0f, 0.0f);
    glVertex2f(trunkWidth / 2.0f, trunkHeight);
    glVertex2f(-trunkWidth / 2.0f, trunkHeight);
    glEnd();
    
    /* Draw leaves - three overlapping circles using Midpoint Circle */
    /* Dark green base */
    glColor3f(0.15f, 0.35f, 0.20f);
    drawFilledCircle(0, (int)(trunkHeight + leavesRadius * 0.3f), (int)leavesRadius, 0.15f, 0.35f, 0.20f);
    
    /* Medium green layer */
    glColor3f(0.20f, 0.45f, 0.25f);
    drawFilledCircle((int)(-leavesRadius * 0.4f), (int)(trunkHeight + leavesRadius * 0.5f), (int)(leavesRadius * 0.8f), 0.20f, 0.45f, 0.25f);
    drawFilledCircle((int)(leavesRadius * 0.4f), (int)(trunkHeight + leavesRadius * 0.5f), (int)(leavesRadius * 0.8f), 0.20f, 0.45f, 0.25f);
    
    /* Lighter green highlights */
    glColor3f(0.25f, 0.55f, 0.30f);
    drawFilledCircle((int)(-leavesRadius * 0.3f), (int)(trunkHeight + leavesRadius * 0.7f), (int)(leavesRadius * 0.6f), 0.25f, 0.55f, 0.30f);
    drawFilledCircle((int)(leavesRadius * 0.3f), (int)(trunkHeight + leavesRadius * 0.7f), (int)(leavesRadius * 0.6f), 0.25f, 0.55f, 0.30f);
    
    glPopMatrix();
}

/* Draw a bush - smaller rounded foliage */
void drawBush(float x, float y, float scale)
{
    float bushRadius = 18.0f * scale;
    
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    
    /* Draw overlapping circles for bushy appearance */
    /* Dark green base */
    glColor3f(0.18f, 0.38f, 0.22f);
    drawFilledCircle(0, (int)bushRadius, (int)bushRadius, 0.18f, 0.38f, 0.22f);
    
    /* Side clusters */
    glColor3f(0.22f, 0.48f, 0.26f);
    drawFilledCircle((int)(-bushRadius * 0.6f), (int)(bushRadius * 0.8f), (int)(bushRadius * 0.7f), 0.22f, 0.48f, 0.26f);
    drawFilledCircle((int)(bushRadius * 0.6f), (int)(bushRadius * 0.8f), (int)(bushRadius * 0.7f), 0.22f, 0.48f, 0.26f);
    
    /* Top highlight */
    glColor3f(0.28f, 0.58f, 0.32f);
    drawFilledCircle(0, (int)(bushRadius * 1.2f), (int)(bushRadius * 0.5f), 0.28f, 0.58f, 0.32f);
    
    glPopMatrix();
}

/* Draw beach umbrella with DDA line pole and polygon canopy */
void drawUmbrella(float x, float y, float canopyR, float canopyG, float canopyB, float angle)
{
    int i;
    float poleHeight = 35.0f;
    float canopyRadius = 20.0f;
    int numSegments = 8;
    float angleStep;
    
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glRotatef(angle, 0.0f, 0.0f, 1.0f);  /* Apply rotation for tilted umbrella */
    
    /* Draw pole using DDA line algorithm */
    glColor3f(0.30f, 0.25f, 0.20f);  /* Brown pole */
    glPointSize(3.0f);
    ddaLine(0.0f, 0.0f, 0.0f, poleHeight);
    
    /* Draw thicker pole with lines */
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.0f, poleHeight);
    glEnd();
    
    /* Draw umbrella canopy - dome shape using polygon */
    angleStep = 3.14159f / numSegments;
    
    /* Main canopy color */
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(canopyR, canopyG, canopyB);
    glVertex2f(0.0f, poleHeight + 12.0f);  /* Top center point */
    
    for (i = 0; i <= numSegments; i++)
    {
        float angle = i * angleStep;
        float canopyX = canopyRadius * cos(angle);
        float canopyY = poleHeight + (canopyRadius * 0.4f * sin(angle));
        
        /* Slightly darker at edges */
        glColor3f(canopyR * 0.85f, canopyG * 0.85f, canopyB * 0.85f);
        glVertex2f(canopyX, canopyY);
    }
    glEnd();
    
    /* Draw canopy stripes for detail */
    glColor3f(canopyR * 0.7f, canopyG * 0.7f, canopyB * 0.7f);
    glLineWidth(2.0f);
    for (i = 0; i <= numSegments; i++)
    {
        float angle = i * angleStep;
        float stripX = canopyRadius * cos(angle);
        float stripY = poleHeight + (canopyRadius * 0.4f * sin(angle));
        
        glBegin(GL_LINES);
        glVertex2f(0.0f, poleHeight + 12.0f);
        glVertex2f(stripX, stripY);
        glEnd();
    }
    
    /* Draw canopy outline */
    glColor3f(canopyR * 0.6f, canopyG * 0.6f, canopyB * 0.6f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_STRIP);
    for (i = 0; i <= numSegments; i++)
    {
        float angle = i * angleStep;
        float outlineX = canopyRadius * cos(angle);
        float outlineY = poleHeight + (canopyRadius * 0.4f * sin(angle));
        glVertex2f(outlineX, outlineY);
    }
    glEnd();
    
    /* Pole top cap */
    glColor3f(0.25f, 0.20f, 0.15f);
    drawFilledCircle(0, (int)poleHeight, 3, 0.25f, 0.20f, 0.15f);
    
    glPopMatrix();
    glLineWidth(1.0f);
    glPointSize(1.0f);
}

/* Draw a car with body, roof, wheels, and headlights */
void drawCar(float x, float y, float scale, float r, float g, float b)
{
    int i;
    float angle;
    
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    
    /* ========== MAIN CAR BODY - Smooth curved design ========== */
    
    /* Lower body - darker shade for depth */
    glColor3f(r * 0.75f, g * 0.75f, b * 0.75f);
    glBegin(GL_POLYGON);
    /* Rounded front bumper using curve approximation */
    glVertex2f(5.0f, 2.0f);
    glVertex2f(10.0f, 0.0f);
    glVertex2f(100.0f, 0.0f);   /* Bottom line */
    glVertex2f(105.0f, 2.0f);   /* Rounded rear */
    glVertex2f(107.0f, 5.0f);
    glVertex2f(108.0f, 10.0f);
    glVertex2f(108.0f, 18.0f);  /* Rear side */
    glVertex2f(100.0f, 20.0f);
    glVertex2f(10.0f, 20.0f);   /* Lower body top */
    glVertex2f(5.0f, 18.0f);
    glVertex2f(3.0f, 15.0f);
    glVertex2f(2.0f, 10.0f);
    glVertex2f(2.0f, 5.0f);     /* Front curve */
    glEnd();
    
    /* Upper body - main car color */
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
    glVertex2f(10.0f, 20.0f);
    glVertex2f(100.0f, 20.0f);
    glVertex2f(105.0f, 22.0f);
    glVertex2f(107.0f, 25.0f);
    glVertex2f(108.0f, 28.0f);  /* Rear upper curve */
    glVertex2f(108.0f, 30.0f);
    glVertex2f(105.0f, 32.0f);
    glVertex2f(85.0f, 32.0f);   /* Start rear window slope */
    glVertex2f(25.0f, 32.0f);   /* Start front window slope */
    glVertex2f(10.0f, 32.0f);
    glVertex2f(5.0f, 30.0f);
    glVertex2f(3.0f, 26.0f);
    glVertex2f(2.0f, 22.0f);    /* Front hood curve */
    glVertex2f(3.0f, 18.0f);
    glVertex2f(5.0f, 18.0f);
    glVertex2f(10.0f, 20.0f);
    glEnd();
    
    /* ========== ROOF - Curved top ========== */
    glColor3f(r * 0.9f, g * 0.9f, b * 0.9f);
    glBegin(GL_POLYGON);
    glVertex2f(30.0f, 32.0f);   /* Front windshield base */
    glVertex2f(40.0f, 42.0f);   /* Front roof rise */
    glVertex2f(70.0f, 42.0f);   /* Roof top */
    glVertex2f(80.0f, 32.0f);   /* Rear windshield slope */
    glEnd();
    
    /* ========== WINDSHIELD - Slanted front glass ========== */
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.35f, 0.50f, 0.60f, 0.7f);  /* Semi-transparent blue tint */
    glBegin(GL_QUADS);
    glVertex2f(30.0f, 32.0f);
    glVertex2f(40.0f, 42.0f);
    glVertex2f(45.0f, 42.0f);
    glVertex2f(35.0f, 32.0f);
    glEnd();
    
    /* ========== SIDE WINDOWS ========== */
    /* Driver/Passenger windows */
    glColor4f(0.30f, 0.45f, 0.55f, 0.75f);
    glBegin(GL_QUADS);
    glVertex2f(48.0f, 32.0f);
    glVertex2f(50.0f, 42.0f);
    glVertex2f(68.0f, 42.0f);
    glVertex2f(70.0f, 32.0f);
    glEnd();
    
    /* ========== REAR WINDSHIELD ========== */
    glColor4f(0.35f, 0.50f, 0.60f, 0.7f);
    glBegin(GL_QUADS);
    glVertex2f(73.0f, 32.0f);
    glVertex2f(70.0f, 42.0f);
    glVertex2f(75.0f, 42.0f);
    glVertex2f(80.0f, 32.0f);
    glEnd();
    glDisable(GL_BLEND);
    
    /* ========== WHEELS - Realistic circular tires ========== */
    /* Front wheel */
    /* Outer tire - dark rubber */
    glColor3f(0.08f, 0.08f, 0.08f);
    drawFilledCircle(25, 0, 11, 0.08f, 0.08f, 0.08f);
    
    /* Tire inner ring - slightly lighter */
    glColor3f(0.12f, 0.12f, 0.12f);
    drawFilledCircle(25, 0, 9, 0.12f, 0.12f, 0.12f);
    
    /* Wheel hub - metallic gray */
    glColor3f(0.55f, 0.55f, 0.58f);
    drawFilledCircle(25, 0, 6, 0.55f, 0.55f, 0.58f);
    
    /* Hub center - darker */
    glColor3f(0.30f, 0.30f, 0.32f);
    drawFilledCircle(25, 0, 3, 0.30f, 0.30f, 0.32f);
    
    /* Rear wheel */
    /* Outer tire - dark rubber */
    glColor3f(0.08f, 0.08f, 0.08f);
    drawFilledCircle(85, 0, 11, 0.08f, 0.08f, 0.08f);
    
    /* Tire inner ring */
    glColor3f(0.12f, 0.12f, 0.12f);
    drawFilledCircle(85, 0, 9, 0.12f, 0.12f, 0.12f);
    
    /* Wheel hub - metallic gray */
    glColor3f(0.55f, 0.55f, 0.58f);
    drawFilledCircle(85, 0, 6, 0.55f, 0.55f, 0.58f);
    
    /* Hub center */
    glColor3f(0.30f, 0.30f, 0.32f);
    drawFilledCircle(85, 0, 3, 0.30f, 0.30f, 0.32f);
    
    /* ========== HEADLIGHTS - Rounded rectangular ========== */
    glColor3f(0.95f, 0.93f, 0.75f);
    /* Top headlight */
    glBegin(GL_POLYGON);
    glVertex2f(107.0f, 24.0f);
    glVertex2f(110.0f, 24.5f);
    glVertex2f(110.0f, 28.5f);
    glVertex2f(107.0f, 28.0f);
    glEnd();
    
    /* Bottom headlight */
    glBegin(GL_POLYGON);
    glVertex2f(107.0f, 10.0f);
    glVertex2f(110.0f, 10.5f);
    glVertex2f(110.0f, 14.5f);
    glVertex2f(107.0f, 14.0f);
    glEnd();
    
    /* ========== HEADLIGHT GLOW - Cone-shaped yellow light ========== */
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    /* Top headlight glow */
    glBegin(GL_TRIANGLES);
    glColor4f(1.0f, 0.98f, 0.65f, 0.25f);
    glVertex2f(110.0f, 26.0f);
    glColor4f(1.0f, 0.98f, 0.65f, 0.0f);
    glVertex2f(145.0f, 32.0f);
    glVertex2f(145.0f, 20.0f);
    glEnd();
    
    /* Bottom headlight glow */
    glBegin(GL_TRIANGLES);
    glColor4f(1.0f, 0.98f, 0.65f, 0.25f);
    glVertex2f(110.0f, 12.0f);
    glColor4f(1.0f, 0.98f, 0.65f, 0.0f);
    glVertex2f(145.0f, 18.0f);
    glVertex2f(145.0f, 6.0f);
    glEnd();
    
    glDisable(GL_BLEND);
    
    /* ========== TAILLIGHTS - Red rear lights ========== */
    glColor3f(0.85f, 0.12f, 0.12f);
    glBegin(GL_QUADS);
    glVertex2f(2.0f, 10.0f);
    glVertex2f(4.0f, 10.5f);
    glVertex2f(4.0f, 13.5f);
    glVertex2f(2.0f, 13.0f);
    glEnd();
    
    glBegin(GL_QUADS);
    glVertex2f(2.0f, 24.0f);
    glVertex2f(4.0f, 24.5f);
    glVertex2f(4.0f, 27.5f);
    glVertex2f(2.0f, 27.0f);
    glEnd();
    
    /* ========== CAR DETAILS - Door lines and accents ========== */
    glColor3f(r * 0.6f, g * 0.6f, b * 0.6f);
    glLineWidth(1.5f);
    /* Door separator line */
    glBegin(GL_LINES);
    glVertex2f(55.0f, 20.0f);
    glVertex2f(55.0f, 32.0f);
    glEnd();
    
    /* Bottom accent line */
    glBegin(GL_LINES);
    glVertex2f(15.0f, 18.0f);
    glVertex2f(95.0f, 18.0f);
    glEnd();
    
    glPopMatrix();
    glLineWidth(1.0f);
}

/* ============================================================================
 * SUN ANIMATION UPDATE - Controls day/night cycle
 * ============================================================================
 */
void updateSun(int value)
{
    if (!isPaused)
    {
        /* If at top position, pause for 10 seconds (100 updates * 100ms) */
        if (sunPosition >= 0.8f && dayNightDirection == 1)
        {
            sunPauseCounter++;
            if (sunPauseCounter >= 15)  /* Reduced from 100 to 20 - shorter pause */
            {
                sunPauseCounter = 0;
                dayNightDirection = -1;  /* Start setting */
            }
        }
        /* If at bottom, stay there while moon is up */
        else if (sunPosition <= -0.9f && dayNightDirection == -1)
        {
            sunPosition = -0.9f;
            /* Sun stays here while moon is up, will rise when moon sets */
        }
        else
        {
            /* Normal movement with time speed multiplier */
            sunPosition += sunSpeed * dayNightDirection * timeSpeed;
        }
    }
    
    glutPostRedisplay();
    glutTimerFunc(100, updateSun, 0);
}

/* ============================================================================
 * MOON ANIMATION UPDATE - Rises when sun sets
 * ============================================================================
 */
void updateMoon(int value)
{
    if (!isPaused)
    {
        /* Moon moves opposite to sun */
        int moonDirection = -dayNightDirection;
        
        /* If at top position (0.8 = peak, higher than sun), pause for 10 seconds */
        if (moonPosition >= 0.8f && moonDirection == 1)
        {
            moonPauseCounter++;
            if (moonPauseCounter >= 20)  /* Reduced from 100 to 20 - shorter pause */
            {
                moonPauseCounter = 0;
                dayNightDirection = 1;  /* Trigger sun to rise (makes moon set) */
                dayCounter++;           /* New day starts when moon sets */
            }
        }
        /* If at bottom, stay there while sun is up */
        else if (moonPosition <= -0.8f && moonDirection == -1)
        {
            moonPosition = -0.8f;
        }
        else
        {
            /* Normal movement with time speed multiplier */
            moonPosition += moonSpeed * moonDirection * timeSpeed;
        }
    }
    
    glutPostRedisplay();
    glutTimerFunc(100, updateMoon, 0);
}

/* ============================================================================
 * ANIMATION UPDATE FUNCTION
 * ============================================================================
 */
void update(int value)
{
    if (!isPaused)
    {
        /* Move first car from left to right */
        carX += 3.0f;
        if (carX > 2000.0f)
        {
            carX = -150.0f;  /* Reset to left side when off screen */
        }
        
        /* Move second car from left to right (slower) */
        car2X += 2.0f;
        if (car2X > 2000.0f)
        {
            car2X = -150.0f;  /* Reset to left side when off screen */
        }
        
        /* Increment frame counter for lamp blinking animation */
        frameCounter++;
        
        /* Update ocean wave animation phase */
        oceanWavePhase += 3.5f;
        if (oceanWavePhase > 360.0f)
        {
            oceanWavePhase = 0.0f;
        }
    }
    
    /* Request display update */
    glutPostRedisplay();
    
    /* Call timer again for continuous animation (60 FPS) */
    glutTimerFunc(16, update, 0);
}

/* ============================================================================
 * KEYBOARD CONTROLS - Day/Night cycle and animation controls
 * ============================================================================
 */
void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
        case ' ':  /* Spacebar - Toggle pause */
            isPaused = !isPaused;
            printf("Animation %s\n", isPaused ? "PAUSED" : "RESUMED");
            break;
            
        case '+':  /* Speed up time */
        case '=':  /* Also '+' without shift */
            timeSpeed += 0.5f;
            if (timeSpeed > 5.0f) timeSpeed = 5.0f;
            printf("Time Speed: %.1fx\n", timeSpeed);
            break;
            
        case '-':  /* Slow down time */
        case '_':  /* Also '-' without shift */
            timeSpeed -= 0.5f;
            if (timeSpeed < 0.5f) timeSpeed = 0.5f;
            printf("Time Speed: %.1fx\n", timeSpeed);
            break;
            
        case 'd':  /* Display day counter */
        case 'D':
            printf("Day: %d | Sun: %.2f | Moon: %.2f | Speed: %.1fx\n", 
                   dayCounter, sunPosition, moonPosition, timeSpeed);
            break;
            
        case 27:  /* ESC key - Exit */
            exit(0);
            break;
    }
    
    glutPostRedisplay();
}

/* ============================================================================
 * MAIN FUNCTION
 * ============================================================================
 */
int main(int argc, char** argv)
{
    /* Initialize GLUT */
    glutInit(&argc, argv);
    
    /* Set display mode: Double buffering for smooth animation, RGB color */
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    
    /* Create window with HD resolution */
    glutInitWindowSize(1920, 1080);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("2D City Scene with Ocean - Day/Night Cycle");
    
    /* Initialize OpenGL settings */
    init();
    
    /* Print controls */
    printf("============================================\n");
    printf("  2D CITY SCENE - DAY/NIGHT CYCLE\n");
    printf("============================================\n");
    printf("Controls:\n");
    printf("  SPACE  - Pause/Resume animation\n");
    printf("  +      - Speed up time (faster day/night)\n");
    printf("  -      - Slow down time (slower day/night)\n");
    printf("  D      - Display day counter and info\n");
    printf("  ESC    - Exit\n");
    printf("============================================\n\n");
    
    /* Register callback functions */
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    
    /* Start animation timers */
    glutTimerFunc(16, update, 0);     /* Main animation (60 FPS) */
    glutTimerFunc(100, updateSun, 0);  /* Sun movement (10 FPS) */
    glutTimerFunc(100, updateMoon, 0); /* Moon movement (10 FPS) */
    
    /* Enter main event loop */
    glutMainLoop();
    
    return 0;
}
