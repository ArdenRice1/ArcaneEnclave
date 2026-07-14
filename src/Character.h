#pragma once
#include "Vector2D.h"



enum class Species {
    Human,
    Homunculus
    
};

enum class Faction {
    ArcaneEnclave,
    DarkCovenant,
    Unaffiliated
    
};

enum class CharacterRole {
    Wizard,
    Apprentice,
    Cultist
    
};

struct Character {
    int id; 
    Species species;
    Faction faction;
    CharacterRole role;  
    Vector2D spritePos;
    Vector2D worldPos;
    Vector2D size;
};
