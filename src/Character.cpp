#include "Character.h"

std::string SpeciesToString(Species species) {

    switch (species) {
        case Species::Human:
            return "Human";
    
        case Species::Homunculus:
            return "Homunculus";
    }

    return "Unknown";
}

std::string FactionToString(Faction faction) {

    switch (faction) {
        case Faction::ArcaneEnclave:
            return "Arcane Enclave";

        case Faction::DarkCovenant:
            return "Dark Covenant";

        case Faction::Deepkin:
            return "Deepkin";

        case Faction::Unaffiliated:
            return "Unaffiliated";
    }
    return "Unknown";
}

std::string MagicalPathToString(MagicalPath magicalPath) {

    switch (magicalPath) {
        case MagicalPath::Apprentice:
            return "Apprentice";

        case MagicalPath::Cultist:
            return "Cultist";

        case MagicalPath::DarkWizard:
            return "Dark Wizard";

        case MagicalPath::Wizard:
            return "Wizard";

        case MagicalPath::None:
            return "None";
    }
    return "Unknown";
}

std::string JobToString(Job job) {
    switch (job) {
        case Job::Builder:
            return "Builder";
        case Job::Laborer:
            return "Laborer";
        case Job::ManaTender:
            return "Mana Tender";
        case Job::Professor:
            return "Professor";
        case Job::Storekeeper:
            return "Storekeeper";
        case Job::None:
            return "None";
    }
    return "Unknown";
}


