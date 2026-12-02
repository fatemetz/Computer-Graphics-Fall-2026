
#include "Station.h"
#include <citylab/CityLab.h>

constexpr float STATION_BASE_HEIGHT = 7.0f;
constexpr float ELEVATOR_CABIN_HEIGHT = 2.0f;
constexpr float ELEVATOR_SHAFT_CLEARANCE = 0.5f;

constexpr float ORANGE_R = 0.88f;
constexpr float ORANGE_G = 0.22f;
constexpr float ORANGE_B = 0.08f;

constexpr float ELEVATOR_TOP_HEIGHT =
    STATION_BASE_HEIGHT + ELEVATOR_CABIN_HEIGHT
    + ELEVATOR_SHAFT_CLEARANCE;

    constexpr float METAL_R = 0.19f;
    constexpr float METAL_G = 0.20f;
    constexpr float METAL_B = 0.22f;

namespace team16 {

using namespace citylab;

Station::Station(float x, float z)
    : x_(x), z_(z) {
}

void Station::draw() const {
    drawPlatform();
    drawColumns();
    drawWalls();
    drawRoof();
    drawSupportStructure();
    drawElevators();
}

void drawBox(float x, float y, float z,
             float width, float height, float depth) {

    float w = width / 2.0f;
    float h = height / 2.0f;
    float d = depth / 2.0f;

    glBegin(GL_QUADS);

    // Front
    glVertex3f(x-w, y-h, z+d);
    glVertex3f(x+w, y-h, z+d);
    glVertex3f(x+w, y+h, z+d);
    glVertex3f(x-w, y+h, z+d);

    // Back
    glVertex3f(x+w, y-h, z-d);
    glVertex3f(x-w, y-h, z-d);
    glVertex3f(x-w, y+h, z-d);
    glVertex3f(x+w, y+h, z-d);

    // Left
    glVertex3f(x-w, y-h, z-d);
    glVertex3f(x-w, y-h, z+d);
    glVertex3f(x-w, y+h, z+d);
    glVertex3f(x-w, y+h, z-d);

    // Right
    glVertex3f(x+w, y-h, z+d);
    glVertex3f(x+w, y-h, z-d);
    glVertex3f(x+w, y+h, z-d);
    glVertex3f(x+w, y+h, z+d);

    // Top
    glVertex3f(x-w, y+h, z-d);
    glVertex3f(x-w, y+h, z+d);
    glVertex3f(x+w, y+h, z+d);
    glVertex3f(x+w, y+h, z-d);

    // Bottom
    glVertex3f(x-w, y-h, z+d);
    glVertex3f(x-w, y-h, z-d);
    glVertex3f(x+w, y-h, z-d);
    glVertex3f(x+w, y-h, z+d);

    glEnd();
}

void Station::drawSupportStructure() const {

    glPushMatrix();
    glTranslatef(x_, 0.0f, z_);

glColor3f(ORANGE_R, ORANGE_G, ORANGE_B);

    // Six vertical support columns
    const float supportX[] = {-9.2f, 9.2f};
    const float supportZ[] = {-5.8f, 0.0f, 5.8f};

    for (float px : supportX) {
        for (float pz : supportZ) {

            drawBox(
                px,
                STATION_BASE_HEIGHT / 2.0f,
                pz,
                0.55f,
                STATION_BASE_HEIGHT,
                0.55f
            );
        }
    }

    // Beams under the platform - front and back
for (float pz : {-5.8f, 5.8f}) {
    drawBox(0.0f, STATION_BASE_HEIGHT, pz,
            19.0f, 0.5f, 0.55f);
}

// Beams under the platform - left and right
for (float px : {-9.2f, 9.2f}) {
    drawBox(px, STATION_BASE_HEIGHT, 0.0f,
            0.55f, 0.5f, 11.6f);
}

    glPopMatrix();
}

void Station::drawElevators() const {

    const bool lowerStation = (z_ > 0.0f);

    const float elevatorX[] = {-7.2f, 7.2f};
    const float elevatorZ = 9.5f;

    const float shaftWidth = 2.5f;
    const float shaftDepth = 2.5f;
    const float shaftHeight = ELEVATOR_TOP_HEIGHT;

    glPushMatrix();
    glTranslatef(x_, 0.0f, z_);

    for (float ex : elevatorX) {

 
// =========================================
// 1. FULLY ENCLOSED GLASS ACCESS BRIDGE
// =========================================

const float bridgeCenterZ = 6.825f;
const float bridgeWidth = 2.5f;
const float bridgeDepth = 2.85f;

// Bridge floor
const float bridgeFloorTop =
    STATION_BASE_HEIGHT + 0.22f + 0.275f;

// Glass roof just below the elevator top frame
const float bridgeRoofY =
    ELEVATOR_TOP_HEIGHT - 0.12f;

// Glass wall dimensions
const float bridgeWallHeight =
    bridgeRoofY - bridgeFloorTop;

const float bridgeWallCenterY =
    (bridgeRoofY + bridgeFloorTop) / 2.0f;


// -----------------------------------------
// Bridge floor
// -----------------------------------------

glColor3f(0.38f, 0.41f, 0.45f);

drawBox(
    ex,
    STATION_BASE_HEIGHT + 0.22f,
    bridgeCenterZ,
    bridgeWidth,
    0.55f,
    bridgeDepth
);


// -----------------------------------------
// Glass walls and glass roof
// -----------------------------------------

glEnable(GL_BLEND);
glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
glDepthMask(GL_FALSE);

glColor4f(0.65f, 0.88f, 0.95f, 0.30f);

// Left glass wall
drawBox(
    ex - 1.18f,
    bridgeWallCenterY,
    bridgeCenterZ,
    0.06f,
    bridgeWallHeight,
    bridgeDepth
);

// Right glass wall
drawBox(
    ex + 1.18f,
    bridgeWallCenterY,
    bridgeCenterZ,
    0.06f,
    bridgeWallHeight,
    bridgeDepth
);

// Glass roof
glColor3f(0.88f, 0.22f, 0.08f);

drawBox(
    ex,
    bridgeRoofY,
    bridgeCenterZ,
    bridgeWidth,
    0.08f,
    bridgeDepth
);



// =============================================
// GLASS WALL ABOVE ELEVATOR ACCESS BRIDGE
// WITH ORANGE METAL FRAME
// =============================================

const float upperWallBottom = ELEVATOR_TOP_HEIGHT;
const float upperWallTop = STATION_BASE_HEIGHT + 5.5f;

const float upperWallHeight = upperWallTop - upperWallBottom;
const float upperWallCenterY =
    (upperWallBottom + upperWallTop) / 2.0f;

const float wallFrameThickness = 0.12f;
const float wallFrameDepth = 0.14f;

// Glass panel
glColor4f(0.65f, 0.88f, 0.95f, 0.30f);

drawBox(
    ex, upperWallCenterY,
    5.4f,
    bridgeWidth, upperWallHeight, 0.06f
);

// Orange-red metal frame
glColor3f(0.88f, 0.22f, 0.08f);

// Left vertical frame
drawBox(
    ex - bridgeWidth / 2.0f,
    upperWallCenterY,
    5.4f,
    wallFrameThickness,
    upperWallHeight,
    wallFrameDepth
);

// Right vertical frame
drawBox(
    ex + bridgeWidth / 2.0f,
    upperWallCenterY,
    5.4f,
    wallFrameThickness,
    upperWallHeight,
    wallFrameDepth
);

// Bottom horizontal frame
drawBox(
    ex,
    upperWallBottom,
    5.4f,
    bridgeWidth,
    wallFrameThickness,
    wallFrameDepth
);

// Top horizontal frame
drawBox(
    ex,
    upperWallTop,
    5.4f,
    bridgeWidth,
    wallFrameThickness,
    wallFrameDepth
);



// -----------------------------------------
// Orange-red bridge frame
// -----------------------------------------

glColor3f(0.88f, 0.22f, 0.08f);

// Four vertical corner posts
for (float dx : {-1.18f, 1.18f}) {

    for (float dz : {5.45f, 8.20f}) {

        drawBox(
            ex + dx,
            bridgeWallCenterY,
            dz,
            0.13f,
            bridgeWallHeight,
            0.13f
        );
    }
}

        // =================================
        // 2. ELEVATOR SHAFT GLASS
        // =================================

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);

        glColor4f(0.65f, 0.88f, 0.95f, 0.30f);

        float hw = shaftWidth / 2.0f;
        float hd = shaftDepth / 2.0f;

        glBegin(GL_QUADS);

        // Front glass
        glVertex3f(ex-hw, 0.0f, elevatorZ+hd);
        glVertex3f(ex+hw, 0.0f, elevatorZ+hd);
        glVertex3f(ex+hw, shaftHeight, elevatorZ+hd);
        glVertex3f(ex-hw, shaftHeight, elevatorZ+hd);

        // Back glass - leave a central opening for elevator doors

// Left glass panel
glVertex3f(ex - hw, 0.0f, elevatorZ - hd);
glVertex3f(ex - 0.9f, 0.0f, elevatorZ - hd);
glVertex3f(ex - 0.9f, shaftHeight, elevatorZ - hd);
glVertex3f(ex - hw, shaftHeight, elevatorZ - hd);

// Right glass panel
glVertex3f(ex + 0.9f, 0.0f, elevatorZ - hd);
glVertex3f(ex + hw, 0.0f, elevatorZ - hd);
glVertex3f(ex + hw, shaftHeight, elevatorZ - hd);
glVertex3f(ex + 0.9f, shaftHeight, elevatorZ - hd);

        // Left glass
        glVertex3f(ex-hw, 0.0f, elevatorZ-hd);
        glVertex3f(ex-hw, 0.0f, elevatorZ+hd);
        glVertex3f(ex-hw, shaftHeight, elevatorZ+hd);
        glVertex3f(ex-hw, shaftHeight, elevatorZ-hd);

        // Right glass
        glVertex3f(ex+hw, 0.0f, elevatorZ+hd);
        glVertex3f(ex+hw, 0.0f, elevatorZ-hd);
        glVertex3f(ex+hw, shaftHeight, elevatorZ-hd);
        glVertex3f(ex+hw, shaftHeight, elevatorZ+hd);

        glEnd();

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);

        // Horizontal orange beams around the elevator shaft
glColor3f(0.88f, 0.22f, 0.08f);

const float horizontalLevels[] = {2.0f, 5.0f, 8.0f};

for (float y : horizontalLevels) {

    // Front and back beams
    for (float dz : {-shaftDepth / 2.0f, shaftDepth / 2.0f}) {
        drawBox(
            ex, y, elevatorZ + dz,
            shaftWidth, 0.12f, 0.12f
        );
    }

    // Left and right beams
    for (float dx : {-shaftWidth / 2.0f, shaftWidth / 2.0f}) {
        drawBox(
            ex + dx, y, elevatorZ,
            0.12f, 0.12f, shaftDepth
        );
    }
}

        // =================================
        // 3. ORANGE-RED METAL FRAME
        // =================================

        glColor3f(0.88f, 0.22f, 0.08f);

        // Four vertical frame columns
        for (float dx : {-hw, hw}) {
            for (float dz : {-hd, hd}) {

                drawBox(
                    ex + dx,
                    shaftHeight / 2.0f,
                    elevatorZ + dz,
                    0.15f,
                    shaftHeight,
                    0.15f
                );
            }
        }

       // Top frame
drawBox(
    ex,
    ELEVATOR_TOP_HEIGHT,
    elevatorZ,
    shaftWidth + 0.15f,
    0.15f,
    shaftDepth + 0.15f
);

        // =================================
        // 4. VISIBLE ELEVATOR CABIN
        // =================================

        glColor3f(0.88f, 0.22f, 0.08f);

        // Cabin floor
    glColor3f(METAL_R, METAL_G, METAL_B);

drawBox(
    ex,
    STATION_BASE_HEIGHT + 0.06f,
    elevatorZ,
    2.15f, 0.12f, 2.15f
);

        // Cabin ceiling
        drawBox(ex, STATION_BASE_HEIGHT + ELEVATOR_CABIN_HEIGHT - 0.06f,
                elevatorZ, 1.9f, 0.12f, 1.9f);

        // Cabin vertical frames
    glColor3f(METAL_R, METAL_G, METAL_B);

for (float dx : {-1.0f, 1.0f}) {
    for (float dz : {-1.0f, 1.0f}) {
        drawBox(
            ex + dx,
            STATION_BASE_HEIGHT + ELEVATOR_CABIN_HEIGHT / 2.0f,
            elevatorZ + dz,
            0.09f,
            ELEVATOR_CABIN_HEIGHT - 0.12f,
            0.09f
        );
    }
}

       // =================================
// 5. DOUBLE GLASS ENTRANCE DOORS
// =================================

const float doorWidth = 0.9f;
const float doorHeight = 2.2f;
const float doorThickness = 0.05f;
const float doorY = doorHeight / 2.0f;

glEnable(GL_BLEND);
glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
glDepthMask(GL_FALSE);

glColor4f(0.65f, 0.88f, 0.95f, 0.45f);

if (lowerStation) {

    // Lower station: doors face +Z
    const float doorZ = elevatorZ + hd;

    // Left glass leaf
    drawBox(
        ex - doorWidth / 2.0f,
        doorY,
        doorZ,
        doorWidth,
        doorHeight,
        doorThickness
    );

    // Right glass leaf
    drawBox(
        ex + doorWidth / 2.0f,
        doorY,
        doorZ,
        doorWidth,
        doorHeight,
        doorThickness
    );
}
else if (ex < 0.0f) {

    // Upper-left elevator: doors face -X
    const float doorX = ex - hw;

    drawBox(
        doorX,
        doorY,
        elevatorZ - doorWidth / 2.0f,
        doorThickness,
        doorHeight,
        doorWidth
    );

    drawBox(
        doorX,
        doorY,
        elevatorZ + doorWidth / 2.0f,
        doorThickness,
        doorHeight,
        doorWidth
    );
}
else {

    // Upper-right elevator: doors face +X
    const float doorX = ex + hw;

    drawBox(
        doorX,
        doorY,
        elevatorZ - doorWidth / 2.0f,
        doorThickness,
        doorHeight,
        doorWidth
    );

    drawBox(
        doorX,
        doorY,
        elevatorZ + doorWidth / 2.0f,
        doorThickness,
        doorHeight,
        doorWidth
    );
}

glDepthMask(GL_TRUE);
glDisable(GL_BLEND);

// Orange door frames
glColor3f(0.88f, 0.22f, 0.08f);

if (lowerStation) {

    const float doorZ = elevatorZ + hd;

    // Side frames
    drawBox(ex - 0.95f, doorY, doorZ,
            0.10f, doorHeight, 0.10f);

    drawBox(ex + 0.95f, doorY, doorZ,
            0.10f, doorHeight, 0.10f);

    // Top frame
    drawBox(ex, doorHeight, doorZ,
            2.0f, 0.10f, 0.10f);
}
else {

    const float doorX = (ex < 0.0f)
        ? ex - hw
        : ex + hw;

    // Side frames
    drawBox(doorX, doorY, elevatorZ - 0.95f,
            0.10f, doorHeight, 0.10f);

    drawBox(doorX, doorY, elevatorZ + 0.95f,
            0.10f, doorHeight, 0.10f);

    // Top frame
    drawBox(doorX, doorHeight, elevatorZ,
            0.10f, 0.10f, 2.0f);
}

// =================================
// 6. UPPER CABIN DOORS (STATION SIDE)
// =================================

// Door dimensions
const float upperDoorWidth = 0.9f;
const float upperDoorHeight = 2.2f;
const float upperDoorThickness = 0.05f;

// Door center at station floor level
const float upperDoorY =
    STATION_BASE_HEIGHT + upperDoorHeight / 2.0f;

// Door faces the station bridge (-Z)
const float upperDoorZ = elevatorZ - hd;

// Glass panels
glEnable(GL_BLEND);
glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
glDepthMask(GL_FALSE);

glColor4f(0.65f, 0.88f, 0.95f, 0.45f);

// Left door leaf
drawBox(
    ex - upperDoorWidth / 2.0f,
    upperDoorY,
    upperDoorZ,
    upperDoorWidth,
    upperDoorHeight,
    upperDoorThickness
);

// Right door leaf
drawBox(
    ex + upperDoorWidth / 2.0f,
    upperDoorY,
    upperDoorZ,
    upperDoorWidth,
    upperDoorHeight,
    upperDoorThickness
);

glDepthMask(GL_TRUE);
glDisable(GL_BLEND);

// Orange frame
glColor3f(0.88f, 0.22f, 0.08f);

// Left frame
drawBox(
    ex - 0.95f,
    upperDoorY,
    upperDoorZ,
    0.10f,
    upperDoorHeight,
    0.10f
);

// Right frame
drawBox(
    ex + 0.95f,
    upperDoorY,
    upperDoorZ,
    0.10f,
    upperDoorHeight,
    0.10f
);

// Top frame
drawBox(
    ex,
    STATION_BASE_HEIGHT + upperDoorHeight,
    upperDoorZ,
    2.0f,
    0.10f,
    0.10f
);
    }

    glPopMatrix();
}

void Station::drawPlatform() const {

    glPushMatrix();
    glTranslatef(x_, STATION_BASE_HEIGHT + 0.25f, z_);
    glColor3f(0.38f, 0.41f, 0.45f);

    glBegin(GL_QUADS);

    // Top
    glNormal3f(0.0f, 1.0f, 0.0f);

    glVertex3f(-10.0f, 0.25f, -6.5f);
    glVertex3f( 10.0f, 0.25f, -6.5f);
    glVertex3f( 10.0f, 0.25f,  6.5f);
    glVertex3f(-10.0f, 0.25f,  6.5f);

    // Front
    glVertex3f(-10.0f, -0.25f, 6.5f);
    glVertex3f( 10.0f, -0.25f, 6.5f);
    glVertex3f( 10.0f,  0.25f, 6.5f);
    glVertex3f(-10.0f,  0.25f, 6.5f);

    glEnd();

    glPopMatrix();
}



void Station::drawColumns() const {

    const float positionsX[] = {-9.2f, 9.2f};
    const float positionsZ[] = {-5.7f, 5.7f};

    glColor3f(0.88f, 0.22f, 0.08f);

    for (float px : positionsX) {
        for (float pz : positionsZ) {

            glPushMatrix();

            glTranslatef(x_ + px, STATION_BASE_HEIGHT + 3.25f, z_ + pz);

            glBegin(GL_QUADS);

            float w = 0.25f;
            float h = 2.75f;
            float d = 0.25f;

            // Front
            glVertex3f(-w, -h, d);
            glVertex3f(w, -h, d);
            glVertex3f(w, h, d);
            glVertex3f(-w, h, d);

            // Back
            glVertex3f(w, -h, -d);
            glVertex3f(-w, -h, -d);
            glVertex3f(-w, h, -d);
            glVertex3f(w, h, -d);

            // Left
            glVertex3f(-w, -h, -d);
            glVertex3f(-w, -h, d);
            glVertex3f(-w, h, d);
            glVertex3f(-w, h, -d);

            // Right
            glVertex3f(w, -h, d);
            glVertex3f(w, -h, -d);
            glVertex3f(w, h, -d);
            glVertex3f(w, h, d);

            // Top
            glVertex3f(-w, h, -d);
            glVertex3f(-w, h, d);
            glVertex3f(w, h, d);
            glVertex3f(w, h, -d);

            // Bottom
            glVertex3f(-w, -h, d);
            glVertex3f(-w, -h, -d);
            glVertex3f(w, -h, -d);
            glVertex3f(w, -h, d);

            glEnd();

            glPopMatrix();
        }
    }
}





void Station::drawWalls() const {

    // =============================================
    // 1. DIMENSIONS
    // =============================================

    const float leftX  = -8.9f;
    const float rightX =  8.9f;

    const float bottomY = 0.5f;
    const float topY    = 5.5f;

    const float frontZ =  5.4f;
    const float backZ  = -5.4f;

    // Elevator centers and dimensions
    const float elevatorInner = 5.95f;
    const float elevatorOuter = 8.45f;

    // Identify upper station
    const bool isUpperStation = (z_ < 0.0f);

    // Glass appearance
    const float glassR = 0.65f;
    const float glassG = 0.88f;
    const float glassB = 0.95f;
    const float glassA = 0.30f;

    // Orange-red frame appearance
    const float frameR = 0.88f;
    const float frameG = 0.22f;
    const float frameB = 0.08f;

    glPushMatrix();
    glTranslatef(x_, STATION_BASE_HEIGHT, z_);

    // =============================================
    // 2. GLASS PANEL HELPERS
    // =============================================

    auto glassFrontBack = [](float x1, float x2,
                             float y1, float y2,
                             float z) {

        glVertex3f(x1, y1, z);
        glVertex3f(x2, y1, z);
        glVertex3f(x2, y2, z);
        glVertex3f(x1, y2, z);
    };

    auto glassSide = [](float x,
                        float z1, float z2,
                        float y1, float y2) {

        glVertex3f(x, y1, z1);
        glVertex3f(x, y1, z2);
        glVertex3f(x, y2, z2);
        glVertex3f(x, y2, z1);
    };

    // =============================================
    // 3. GLASS WALLS
    // =============================================

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    glColor4f(glassR, glassG, glassB, glassA);

    glBegin(GL_QUADS);

    // ---------------------------------------------
    // LEFT SIDE WALL
    // ---------------------------------------------

    glassSide(
        leftX,
        backZ, frontZ,
        bottomY, topY
    );

    // ---------------------------------------------
    // RIGHT SIDE WALL
    // ---------------------------------------------

    glassSide(
        rightX,
        backZ, frontZ,
        bottomY, topY
    );

    // ---------------------------------------------
    // FRONT WALL
    // ---------------------------------------------

    // Left panel
    glassFrontBack(
        leftX, -elevatorOuter,
        bottomY, topY,
        frontZ
    );

    // Central panel:
    // Present only in the lower station.
    // Upper station stays open between elevators.
    if (!isUpperStation) {
        glassFrontBack(
            -elevatorInner, elevatorInner,
            bottomY, topY,
            frontZ
        );
    }

    // Right panel
    glassFrontBack(
        elevatorOuter, rightX,
        bottomY, topY,
        frontZ
    );

    // ---------------------------------------------
    // BACK WALL
    // ---------------------------------------------

    if (isUpperStation) {

        // Upper station: completely covered back wall
        glassFrontBack(
            leftX, rightX,
            bottomY, topY,
            backZ
        );

    } else {

        // Lower station: two side panels,
        // central passage remains open.

        glassFrontBack(
            leftX, -elevatorInner,
            bottomY, topY,
            backZ
        );

        glassFrontBack(
            elevatorInner, rightX,
            bottomY, topY,
            backZ
        );
    }

    glEnd();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    // =============================================
    // 4. FRAME HELPERS
    // =============================================

    auto verticalFrame = [](float x, float y1,
                            float y2, float z) {

        const float t = 0.09f;

        glVertex3f(x - t / 2, y1, z);
        glVertex3f(x + t / 2, y1, z);
        glVertex3f(x + t / 2, y2, z);
        glVertex3f(x - t / 2, y2, z);
    };

    auto horizontalFrame = [](float x1, float x2,
                              float y, float z) {

        const float t = 0.10f;

        glVertex3f(x1, y, z);
        glVertex3f(x2, y, z);
        glVertex3f(x2, y + t, z);
        glVertex3f(x1, y + t, z);
    };

    // =============================================
    // 5. ORANGE-RED METAL FRAMES
    // =============================================

    glColor3f(frameR, frameG, frameB);

    glBegin(GL_QUADS);

    // ---------------------------------------------
    // SIDE WALL VERTICAL FRAMES
    // ---------------------------------------------

    for (int i = 0; i <= 4; ++i) {

        const float z = backZ + i * 2.7f;

        // Left side
        glVertex3f(leftX - 0.045f, bottomY, z - 0.045f);
        glVertex3f(leftX + 0.045f, bottomY, z - 0.045f);
        glVertex3f(leftX + 0.045f, topY, z - 0.045f);
        glVertex3f(leftX - 0.045f, topY, z - 0.045f);

        // Right side
        glVertex3f(rightX - 0.045f, bottomY, z + 0.045f);
        glVertex3f(rightX + 0.045f, bottomY, z + 0.045f);
        glVertex3f(rightX + 0.045f, topY, z + 0.045f);
        glVertex3f(rightX - 0.045f, topY, z + 0.045f);
    }

    // ---------------------------------------------
    // SIDE WALL HORIZONTAL FRAMES
    // ---------------------------------------------

    for (float y : {0.55f, 5.45f}) {

        // Left side
        glVertex3f(leftX - 0.045f, y, backZ);
        glVertex3f(leftX + 0.045f, y, backZ);
        glVertex3f(leftX + 0.045f, y + 0.10f, backZ);
        glVertex3f(leftX - 0.045f, y + 0.10f, backZ);

        glVertex3f(leftX - 0.045f, y, frontZ);
        glVertex3f(leftX + 0.045f, y, frontZ);
        glVertex3f(leftX + 0.045f, y + 0.10f, frontZ);
        glVertex3f(leftX - 0.045f, y + 0.10f, frontZ);

        // Right side
        glVertex3f(rightX - 0.045f, y, backZ);
        glVertex3f(rightX + 0.045f, y, backZ);
        glVertex3f(rightX + 0.045f, y + 0.10f, backZ);
        glVertex3f(rightX - 0.045f, y + 0.10f, backZ);

        glVertex3f(rightX - 0.045f, y, frontZ);
        glVertex3f(rightX + 0.045f, y, frontZ);
        glVertex3f(rightX + 0.045f, y + 0.10f, frontZ);
        glVertex3f(rightX - 0.045f, y + 0.10f, frontZ);
    }

    
    // =============================================
    // 6. FRONT WALL FRAMES
    // =============================================

    // Outer panel boundaries
    verticalFrame(leftX, bottomY, topY, frontZ);
    verticalFrame(-elevatorOuter, bottomY, topY, frontZ);
    verticalFrame(-elevatorInner, bottomY, topY, frontZ);
    verticalFrame(elevatorInner, bottomY, topY, frontZ);
    verticalFrame(elevatorOuter, bottomY, topY, frontZ);
    verticalFrame(rightX, bottomY, topY, frontZ);

    // Left narrow panel horizontal frames
    horizontalFrame(leftX, -elevatorOuter,
                    0.55f, frontZ);

    horizontalFrame(leftX, -elevatorOuter,
                    5.45f, frontZ);

    // Central panel:
    // Only the lower station has glass between elevators.
    if (!isUpperStation) {

        const int centralSegments = 5;

        const float centralWidth =
            (2.0f * elevatorInner) / centralSegments;

        // Equally spaced vertical frames
        for (int i = 1; i < centralSegments; ++i) {

            const float x =
                -elevatorInner + i * centralWidth;

            verticalFrame(x, bottomY, topY, frontZ);
        }

        // Top and bottom horizontal frames
        horizontalFrame(-elevatorInner, elevatorInner,
                        0.55f, frontZ);

        horizontalFrame(-elevatorInner, elevatorInner,
                        5.45f, frontZ);
    }

    // Right narrow panel horizontal frames
    horizontalFrame(elevatorOuter, rightX,
                    0.55f, frontZ);

    horizontalFrame(elevatorOuter, rightX,
                    5.45f, frontZ);


    // =============================================
    // 7. BACK WALL FRAMES
    // =============================================

    if (isUpperStation) {

        // -----------------------------------------
        // UPPER STATION:
        // Complete back wall divided into 7 equal
        // glass sections.
        // -----------------------------------------

        const int backSegments = 7;

        const float backWidth =
            (rightX - leftX) / backSegments;

        for (int i = 0; i <= backSegments; ++i) {

            const float x = leftX + i * backWidth;

            verticalFrame(x, bottomY, topY, backZ);
        }

        // Horizontal frames across the entire wall
        horizontalFrame(leftX, rightX,
                        0.55f, backZ);

        horizontalFrame(leftX, rightX,
                        5.45f, backZ);

    } else {

        // -----------------------------------------
        // LOWER STATION:
        // Two side panels, each divided into
        // 2 equal glass sections.
        // Central passage remains open.
        // -----------------------------------------

        const float leftPanelCenter =
            (leftX - elevatorInner) / 2.0f;

        const float rightPanelCenter =
            (rightX + elevatorInner) / 2.0f;

        // Left panel vertical frames
        verticalFrame(leftX, bottomY, topY, backZ);
        verticalFrame(leftPanelCenter, bottomY, topY, backZ);
        verticalFrame(-elevatorInner, bottomY, topY, backZ);

        // Right panel vertical frames
        verticalFrame(elevatorInner, bottomY, topY, backZ);
        verticalFrame(rightPanelCenter, bottomY, topY, backZ);
        verticalFrame(rightX, bottomY, topY, backZ);

        // Left panel horizontal frames
        horizontalFrame(leftX, -elevatorInner,
                        0.55f, backZ);

        horizontalFrame(leftX, -elevatorInner,
                        5.45f, backZ);

        // Right panel horizontal frames
        horizontalFrame(elevatorInner, rightX,
                        0.55f, backZ);

        horizontalFrame(elevatorInner, rightX,
                        5.45f, backZ);
    }

    glEnd();

    glPopMatrix();
}




void Station::drawRoof() const {

    glPushMatrix();
    glTranslatef(x_, STATION_BASE_HEIGHT, z_);

    // =================================
    // 1. CURVED ORANGE ROOF SURFACE
    // =================================

    const float halfWidth = 10.2f;
    const float halfDepth = 6.4f;

    const int widthSegments = 40;
    const int depthSegments = 32;

    // Curved roof profile
    auto roofHeight = [](float x) {
    const float t = x / 10.2f;
    return 6.0f + 1.0f * (1.0f - t * t);
};

    // Solid orange roof
    glColor3f(0.88f, 0.22f, 0.08f);

    glBegin(GL_QUADS);

    for (int i = 0; i < widthSegments; ++i) {

        float x0 = -halfWidth +
            (2.0f * halfWidth * i / widthSegments);

        float x1 = -halfWidth +
            (2.0f * halfWidth * (i + 1) / widthSegments);

        float y0 = roofHeight(x0);
        float y1 = roofHeight(x1);

        for (int j = 0; j < depthSegments; ++j) {

            float z0 = -halfDepth +
                (2.0f * halfDepth * j / depthSegments);

            float z1 = -halfDepth +
                (2.0f * halfDepth * (j + 1) / depthSegments);

            glVertex3f(x0, y0, z0);
            glVertex3f(x1, y1, z0);
            glVertex3f(x1, y1, z1);
            glVertex3f(x0, y0, z1);
        }
    }

    glEnd();

    // =================================
    // 2. DARK GRAY LONGITUDINAL LINES
    // Parallel to cable car direction
    // =================================

    glColor3f(0.20f, 0.21f, 0.23f);

    const float linePositions[] = {
        -8.4f, -5.6f, -2.8f,
         0.0f,
         2.8f, 5.6f, 8.4f
    };

    const float lineWidth = 0.10f;
    const float lineOffset = 0.025f;

    for (float lineX : linePositions) {

        float leftX = lineX - lineWidth / 2.0f;
        float rightX = lineX + lineWidth / 2.0f;

        glBegin(GL_QUADS);

        for (int j = 0; j < depthSegments; ++j) {

            float z0 = -halfDepth +
                (2.0f * halfDepth * j / depthSegments);

            float z1 = -halfDepth +
                (2.0f * halfDepth * (j + 1) / depthSegments);

            glVertex3f(
                leftX,
                roofHeight(leftX) + lineOffset,
                z0
            );

            glVertex3f(
                rightX,
                roofHeight(rightX) + lineOffset,
                z0
            );

            glVertex3f(
                rightX,
                roofHeight(rightX) + lineOffset,
                z1
            );

            glVertex3f(
                leftX,
                roofHeight(leftX) + lineOffset,
                z1
            );
        }

        glEnd();
    }

    // =================================
    // 3. ORANGE TRANSVERSE SUPPORT RIBS
    // =================================

    glColor3f(0.88f, 0.22f, 0.08f);

    const float ribPositions[] = {
        -5.5f, -2.75f, 0.0f, 2.75f, 5.5f
    };

    for (float ribZ : ribPositions) {

        glBegin(GL_QUAD_STRIP);

        for (int i = 0; i <= widthSegments; ++i) {

            float x = -halfWidth +
                (2.0f * halfWidth * i / widthSegments);

            float y = roofHeight(x) + 0.015f;

            glVertex3f(x, y, ribZ - 0.055f);
            glVertex3f(x, y, ribZ + 0.055f);
        }

        glEnd();
    }

    glPopMatrix();
}


} // namespace team16
