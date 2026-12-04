
#pragma once

namespace team16 {

class Cabin {
public:
    Cabin(float x, float z, float cableHeight);

    void draw() const;

private:
    float x_;
    float z_;
    float cableHeight_;
};

}
