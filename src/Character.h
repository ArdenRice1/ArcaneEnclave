#pragma once
#include "Vector2D.h"
#include <string>



enum class Species {
    Human,
    Homunculus
    
};

enum class Faction {
    ArcaneEnclave,
    DarkCovenant,
    Unaffiliated,
    Deepkin
    
};

enum class MagicalPath {
    Wizard,
    Apprentice,
    Cultist,
    DarkWizard,
    None
    
};

enum class Job {
    None,
    Laborer,
    Professor, 
    ManaTender,
    Builder,
    Storekeeper
};

std::string SpeciesToString(Species species);
std::string FactionToString(Faction faction);
std::string MagicalPathToString(MagicalPath magicalPath);
std::string JobToString(Job job);

struct Character {
    int id; 
    std::string name;
    Species species;
    Faction faction;
    MagicalPath magicalPath;  
    Job job;
    Vector2D spritePos;
    Vector2D worldPos;
    Vector2D size = Vector2D(32.0f, 32.0f);
    float currentMana {100.0f};
    float maximumMana {100.0f};
};
