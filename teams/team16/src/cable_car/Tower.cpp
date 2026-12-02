
#include "Tower.h"

#include <citylab/CityLab.h>
#include <cmath>

namespace team16 {

using namespace citylab;

namespace {
    constexpr float TOWER_HEIGHT = 13.2f;

    // Station floor color
    constexpr float METAL_R = 0.19f;
    constexpr float METAL_G = 0.20f;
    constexpr float METAL_B = 0.22f;
}

Tower::Tower(float x, float z)
    : x_(x), z_(z) {
}


// Draw a rectangular metal beam between two points.
void Tower::drawBeam(float x1, float y1, float z1,
                     float x2, float y2, float z2,
                     float width, float depth) const {

    const float dx = x2 - x1;
    const float dy = y2 - y1;
    const float dz = z2 - z1;

    const float length =
        std::sqrt(dx * dx + dy * dy + dz * dz);

    if (length < 0.001f)
        return;

    const float dirX = dx / length;
    const float dirY = dy / length;
    const float dirZ = dz / length;

    // Reference vector
    float refX = 0.0f;
    float refY = 1.0f;
    float refZ = 0.0f;

    if (std::fabs(dirY) > 0.95f) {
        refY = 0.0f;
        refZ = 1.0f;
    }

    // First perpendicular vector
    float ux = dirY * refZ - dirZ * refY;
    float uy = dirZ * refX - dirX * refZ;
    float uz = dirX * refY - dirY * refX;

    const float uLength =
        std::sqrt(ux * ux + uy * uy + uz * uz);

    ux /= uLength;
    uy /= uLength;
    uz /= uLength;

    // Second perpendicular vector
    const float vx = dirY * uz - dirZ * uy;
    const float vy = dirZ * ux - dirX * uz;
    const float vz = dirX * uy - dirY * ux;

    float vertices[8][3];

    const float points[2][3] = {
        {x1 + x_, y1, z1 + z_},
        {x2 + x_, y2, z2 + z_}
    };

    for (int end = 0; end < 2; ++end) {
        for (int side = 0; side < 4; ++side) {

            const float signU = (side < 2) ? -1.0f : 1.0f;
            const float signV = (side % 2 == 0) ? -1.0f : 1.0f;

            const int index = end * 4 + side;

            vertices[index][0] =
                points[end][0] +
                signU * ux * width / 2.0f +
                signV * vx * depth / 2.0f;

            vertices[index][1] =
                points[end][1] +
                signU * uy * width / 2.0f +
                signV * vy * depth / 2.0f;

            vertices[index][2] =
                points[end][2] +
                signU * uz * width / 2.0f +
                signV * vz * depth / 2.0f;
        }
    }

    const int faces[6][4] = {
        {0, 1, 3, 2},
        {4, 6, 7, 5},
        {0, 4, 5, 1},
        {2, 3, 7, 6},
        {0, 2, 6, 4},
        {1, 5, 7, 3}
    };

    glBegin(GL_QUADS);

    for (int i = 0; i < 6; ++i) {
        for (int j = 0; j < 4; ++j) {
            glVertex3fv(vertices[faces[i][j]]);
        }
    }

    glEnd();
}


// Main inclined legs
void Tower::drawLegs() const {

    const float baseX = 1.35f;
    const float topX = 0.75f;

    const float baseZ = 1.0f;
    const float topZ = 0.65f;

    for (int sideX : {-1, 1}) {
        for (int sideZ : {-1, 1}) {

            drawBeam(
                sideX * baseX, 0.15f, sideZ * baseZ,
                sideX * topX, TOWER_HEIGHT, sideZ * topZ,
                0.35f, 0.35f
            );
        }
    }
}


// Diagonal structural bracing
void Tower::drawBracing() const {

    for (int sideZ : {-1, 1}) {

        const float frontZ = sideZ * 0.88f;

        // Lower X bracing
        drawBeam(-1.15f, 4.2f, frontZ,
                  1.15f, 7.8f, frontZ,
                  0.22f, 0.22f);

        drawBeam(1.15f, 4.2f, frontZ,
                -1.15f, 7.8f, frontZ,
                 0.22f, 0.22f);

        // Upper X bracing
        const float upperZ = sideZ * 0.78f;

        drawBeam(-0.95f, 9.0f, upperZ,
                  0.95f, 12.6f, upperZ,
                  0.22f, 0.22f);

        drawBeam(0.95f, 9.0f, upperZ,
                -0.95f, 12.6f, upperZ,
                 0.22f, 0.22f);
    }
}

// Horizontal cross members
void Tower::drawCrossMembers() const {

    for (float y : {4.0f, 8.0f, 12.0f})  {

        const float t = y / TOWER_HEIGHT;

        const float currentX =
            1.35f + (0.75f - 1.35f) * t;

        const float currentZ =
            1.0f + (0.65f - 1.0f) * t;

        // Front and back
        drawBeam(-currentX, y, -currentZ,
                  currentX, y, -currentZ,
                  0.25f, 0.25f);

        drawBeam(-currentX, y, currentZ,
                  currentX, y, currentZ,
                  0.25f, 0.25f);

        // Left and right
        drawBeam(-currentX, y, -currentZ,
                 -currentX, y, currentZ,
                  0.25f, 0.25f);

        drawBeam(currentX, y, -currentZ,
                 currentX, y, currentZ,
                  0.25f, 0.25f);
    }
}


// Upper structure for future pulley installation
void Tower::drawTopStructure() const {

    //  lower transverse beam
    drawBeam(
        -1.5f, 13.2f, 0.0f,
         1.5f, 13.2f, 0.0f,
         0.45f, 0.55f
    );

// Vertical support posts
for (int sideX : {-1, 1}) {

    drawBeam(
        sideX * 1.5f, 13.2f, 0.0f,
        sideX * 1.5f, 14.8f, 0.0f,
        0.3f, 0.3f
    );
}

    // Upper beam for cable support
// Shorter upper beam for cable support
drawBeam(
    -2.9f, 14.8f, 0.0f,
     2.9f, 14.8f, 0.0f,
     0.3f, 0.4f
);
}

// Draw complete tower
void Tower::draw() const {

    glColor3f(METAL_R, METAL_G, METAL_B);

    drawLegs();
    drawBracing();
    drawCrossMembers();
    drawTopStructure();
}

} // namespace team16
