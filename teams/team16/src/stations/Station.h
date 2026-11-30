
#pragma once

namespace team16 {

class Station {
public:
    Station(float x, float z);

    void draw() const;

private:
    float x_;
    float z_;

    void drawPlatform() const;
    void drawColumns() const;
    void drawWalls() const;
    void drawRoof() const;
    void drawSupportStructure() const;
    void drawElevators() const;
};

} // namespace team16
