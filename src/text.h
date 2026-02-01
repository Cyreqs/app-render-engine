#ifndef TEXT_H
#define TEXT_H

#include <cglm/cglm.h>


struct Character {
    unsigned int TextureID;
    vec2 Size;
    vec2 Bearing;
    unsigned int Advance;
};



#endif