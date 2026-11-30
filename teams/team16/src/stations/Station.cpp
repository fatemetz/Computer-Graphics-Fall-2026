
#include "Station.h"
#include <citylab/CityLab.h>

constexpr float STATION_BASE_HEIGHT = 4.0f;
constexpr float ELEVATOR_CABIN_HEIGHT = 2.0f;
constexpr float ELEVATOR_SHAFT_CLEARANCE = 0.5f;

constexpr float ELEVATOR_TOP_HEIGHT =
    STATION_BASE_HEIGHT + ELEVATOR_CABIN_HEIGHT
    + ELEVATOR_SHAFT_CLEARANCE;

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

    glColor3f(0.88f, 0.22f, 0.08f);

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
        drawBox(0.0f, 4.0f, pz, 19.0f, 0.5f, 0.55f);
    }

    // Beams under the platform - left and right
    for (float px : {-9.2f, 9.2f}) {
        drawBox(px, 4.0f, 0.0f, 0.55f, 0.5f, 11.6f);
    }

    glPopMatrix();
}

void Station::drawElevators() const {

    const bool lowerStation = (z_ > 0.0f);

    const float elevatorX[] = {-5.5f, 5.5f};
    const float elevatorZ = 9.5f;

    const float shaftWidth = 2.5f;
    const float shaftDepth = 2.5f;
    const float shaftHeight = ELEVATOR_TOP_HEIGHT;

    glPushMatrix();
    glTranslatef(x_, 0.0f, z_);

    for (float ex : elevatorX) {

        // =================================
// 1. ACCESS BRIDGE TO THE STATION
// =================================

glColor3f(0.38f, 0.41f, 0.45f);

// Bridge floor: connects station wall to elevator shaft
drawBox(
    ex,
    4.22f,
    6.825f,
    2.5f,
    0.55f,
    2.85f
);

// Glass safety railings
glEnable(GL_BLEND);
glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
glDepthMask(GL_FALSE);

glColor4f(0.65f, 0.88f, 0.95f, 0.35f);

// Left glass railing
drawBox(
    ex - 1.18f,
    5.05f,
    6.825f,
    0.06f,
    1.0f,
    2.75f
);

// Right glass railing
drawBox(
    ex + 1.18f,
    5.05f,
    6.825f,
    0.06f,
    1.0f,
    2.75f
);

glDepthMask(GL_TRUE);
glDisable(GL_BLEND);

// Orange corner posts and upper handrails
glColor3f(0.88f, 0.22f, 0.08f);

for (float dx : {-1.18f, 1.18f}) {

    for (float dz : {5.45f, 8.20f}) {

        drawBox(
            ex + dx,
            5.05f,
            dz,
            0.13f,
            1.1f,
            0.13f
        );
    }

    drawBox(
        ex + dx,
        5.62f,
        6.825f,
        0.13f,
        0.12f,
        2.85f
    );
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

const float horizontalLevels[] = {
    1.5f, 3.0f, 4.5f, 6.0f
};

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
glColor3f(0.38f, 0.41f, 0.45f);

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
glColor3f(0.38f, 0.41f, 0.45f);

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

    const bool lowerStation = (z_ > 0.0f);

    glPushMatrix();
    glTranslatef(x_, STATION_BASE_HEIGHT, z_);

    // Glass appearance
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    glColor4f(0.65f, 0.88f, 0.95f, 0.30f);

    glBegin(GL_QUADS);

    // Left glass wall
    glVertex3f(-8.9f, 0.5f, -5.4f);
    glVertex3f(-8.9f, 0.5f,  5.4f);
    glVertex3f(-8.9f, 5.5f,  5.4f);
    glVertex3f(-8.9f, 5.5f, -5.4f);

    // Right glass wall
    glVertex3f(8.9f, 0.5f,  5.4f);
    glVertex3f(8.9f, 0.5f, -5.4f);
    glVertex3f(8.9f, 5.5f, -5.4f);
    glVertex3f(8.9f, 5.5f,  5.4f);

    // Front wall: elevator and entrance openings

    // Far left panel
    glVertex3f(-8.9f, 0.5f, 5.4f);
    glVertex3f(-6.75f, 0.5f, 5.4f);
    glVertex3f(-6.75f, 5.5f, 5.4f);
    glVertex3f(-8.9f, 5.5f, 5.4f);

    // Between left elevator and central entrance
    glVertex3f(-4.25f, 0.5f, 5.4f);
    glVertex3f(-3.0f, 0.5f, 5.4f);
    glVertex3f(-3.0f, 5.5f, 5.4f);
    glVertex3f(-4.25f, 5.5f, 5.4f);

    // Between central entrance and right elevator
    glVertex3f(3.0f, 0.5f, 5.4f);
    glVertex3f(4.25f, 0.5f, 5.4f);
    glVertex3f(4.25f, 5.5f, 5.4f);
    glVertex3f(3.0f, 5.5f, 5.4f);

    // Far right panel
    glVertex3f(6.75f, 0.5f, 5.4f);
    glVertex3f(8.9f, 0.5f, 5.4f);
    glVertex3f(8.9f, 5.5f, 5.4f);
    glVertex3f(6.75f, 5.5f, 5.4f);

    // Back wall
    if (lowerStation) {

        // Lower station: keep the central cable-car passage open

        // Left glass panel
        glVertex3f(-8.9f, 0.5f, -5.4f);
        glVertex3f(-3.0f, 0.5f, -5.4f);
        glVertex3f(-3.0f, 5.5f, -5.4f);
        glVertex3f(-8.9f, 5.5f, -5.4f);

        // Right glass panel
        glVertex3f(3.0f, 0.5f, -5.4f);
        glVertex3f(8.9f, 0.5f, -5.4f);
        glVertex3f(8.9f, 5.5f, -5.4f);
        glVertex3f(3.0f, 5.5f, -5.4f);

    } else {

        // Upper station: fully closed back wall
        glVertex3f(-8.9f, 0.5f, -5.4f);
        glVertex3f(8.9f, 0.5f, -5.4f);
        glVertex3f(8.9f, 5.5f, -5.4f);
        glVertex3f(-8.9f, 5.5f, -5.4f);
    }

    glEnd();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    // Orange-red metal frames
    glColor3f(0.88f, 0.22f, 0.08f);

    glBegin(GL_QUADS);

    // Side wall vertical frames
    for (int i = 0; i <= 4; ++i) {
        float z = -5.4f + i * 2.7f;

        // Left
        glVertex3f(-8.95f, 0.5f, z - 0.045f);
        glVertex3f(-8.95f, 5.5f, z - 0.045f);
        glVertex3f(-8.95f, 5.5f, z + 0.045f);
        glVertex3f(-8.95f, 0.5f, z + 0.045f);

        // Right
        glVertex3f(8.95f, 0.5f, z + 0.045f);
        glVertex3f(8.95f, 5.5f, z + 0.045f);
        glVertex3f(8.95f, 5.5f, z - 0.045f);
        glVertex3f(8.95f, 0.5f, z - 0.045f);
    }

    // Side wall horizontal frames
    for (float y : {0.55f, 5.45f}) {

        glVertex3f(-8.95f, y, -5.4f);
        glVertex3f(-8.95f, y + 0.10f, -5.4f);
        glVertex3f(-8.95f, y + 0.10f, 5.4f);
        glVertex3f(-8.95f, y, 5.4f);

        glVertex3f(8.95f, y, 5.4f);
        glVertex3f(8.95f, y + 0.10f, 5.4f);
        glVertex3f(8.95f, y + 0.10f, -5.4f);
        glVertex3f(8.95f, y, -5.4f);
    }

    // Helper: vertical frame on front/back walls
    auto verticalFrame = [](float x, float z) {
        glVertex3f(x - 0.045f, 0.5f, z);
        glVertex3f(x + 0.045f, 0.5f, z);
        glVertex3f(x + 0.045f, 5.5f, z);
        glVertex3f(x - 0.045f, 5.5f, z);
    };

    // Helper: horizontal frame on front/back walls
    auto horizontalFrame = [](float x1, float x2, float y, float z) {
        glVertex3f(x1, y, z);
        glVertex3f(x2, y, z);
        glVertex3f(x2, y + 0.10f, z);
        glVertex3f(x1, y + 0.10f, z);
    };

    // Front wall vertical frames: only where glass panels exist
    const float frontFrames[] = {
        -8.9f, -6.75f, -4.25f, -3.0f,
         3.0f,  4.25f,  6.75f,  8.9f
    };

    for (float x : frontFrames) {
        verticalFrame(x, 5.45f);
    }

    // Front wall horizontal frames
    const float frontPanels[][2] = {
        {-8.9f, -6.75f},
        {-4.25f, -3.0f},
        {3.0f, 4.25f},
        {6.75f, 8.9f}
    };

    for (const auto& panel : frontPanels) {
        horizontalFrame(panel[0], panel[1], 0.55f, 5.45f);
        horizontalFrame(panel[0], panel[1], 5.45f, 5.45f);
    }

    // Back wall vertical frames
    if (lowerStation) {

        // Lower station: frames around the two panels only
        const float backFrames[] = {
            -8.9f, -6.2f, -3.0f,
             3.0f,  6.2f,  8.9f
        };

        for (float x : backFrames) {
            verticalFrame(x, -5.45f);
        }

        // Horizontal frames on both sides of the cable passage
        horizontalFrame(-8.9f, -3.0f, 0.55f, -5.45f);
        horizontalFrame(-8.9f, -3.0f, 5.45f, -5.45f);

        horizontalFrame(3.0f, 8.9f, 0.55f, -5.45f);
        horizontalFrame(3.0f, 8.9f, 5.45f, -5.45f);

    } else {

        // Upper station: frames across the complete back wall
        const float backFrames[] = {
            -8.9f, -6.2f, -3.5f, -0.8f,
             1.9f,  4.6f,  7.3f,  8.9f
        };

        for (float x : backFrames) {
            verticalFrame(x, -5.45f);
        }

        horizontalFrame(-8.9f, 8.9f, 0.55f, -5.45f);
        horizontalFrame(-8.9f, 8.9f, 5.45f, -5.45f);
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

    glColor3f(0.78f, 0.18f, 0.06f);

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
