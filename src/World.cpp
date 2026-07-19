#include "World.h"
#include "NameGenerator.h"
#include <algorithm>

void World::InitializeTestWorld() {
    nodes = {
        { WorldNodeType::ManaWell, Vector2D(200.0f, 200.0f), Vector2D(40.0f, 40.0f) },
        { WorldNodeType::Workshop, Vector2D(700.0f, 400.0f), Vector2D(40.0f, 40.0f) },
        { WorldNodeType::House, Vector2D(350.0f, 600.0f), Vector2D(40.0f, 40.0f) }
    };
}

void World::InitializeTestCharacters() {
    
    NameGenerator nameGenerator{1};
    characters = {
        {
            1,
            nameGenerator.RandomHumanName(),
            Species::Human,
            Faction::ArcaneEnclave,
            MagicalPath::Wizard,
            Job::Professor,
            Vector2D(0.0f, 0.0f),
            Vector2D(400.0f, 300.0f)
            
        },
        {
            2,
            nameGenerator.RandomHumanName(),
            Species::Human,
            Faction::DarkCovenant,
            MagicalPath::Wizard,
            Job::Storekeeper,
            Vector2D(32.0f, 0.0f),
            Vector2D(500.0f, 300.0f),

        },
        {
            3,
            nameGenerator.RandomHumanName(),
            Species::Human,
            Faction::Unaffiliated,
            MagicalPath::Apprentice,
            Job::Laborer,
            Vector2D(64.0f, 0.0f),
            Vector2D(200.0f, 300.0f),


        },
        {
            4, 
            nameGenerator.RandomHumanName(),
            Species::Human,
            Faction::DarkCovenant,
            MagicalPath::Cultist,
            Job::None,
            Vector2D(96.0f, 0.0f),
            Vector2D(100.0f, 400.0f),

        },
        {
            5,
            nameGenerator.RandomHomunculusName(),
            Species::Homunculus,
            Faction::Deepkin,
            MagicalPath::None,
            Job::Builder,
            Vector2D(128.0f, 0.0f),
            Vector2D(300.0f, 200.0f),

        }
    };
}



const std::vector<Character>& World::GetCharacters() const {
    return characters;
}

const std::vector<WorldNode>& World::GetNodes() const {
    return nodes;
}

const WorldNode* World::GetNodeAtPosition(const Vector2D& position) const {
    for (const WorldNode& node : nodes) {
        bool isInside = 
            position.x >= node.position.x &&
            position.x <= node.position.x + node.size.x &&
            position.y >= node.position.y &&
            position.y <= node.position.y + node.size.y;
    
        if (isInside) {
            return &node;
        }

    }
    return nullptr;
}

const Character* World::GetCharacterAtPosition(const Vector2D& position) const {
    for (const Character& character : characters) {
        bool isInside = 
            position.x >= character.worldPos.x &&
            position.x <= character.worldPos.x + character.size.x &&
            position.y >= character.worldPos.y &&
            position.y <= character.worldPos.y + character.size.y;
    
        if (isInside) {
            return &character;
        }

    }
    return nullptr;
}

void World::Update(float deltaTime) {
    const float manaDrainRate = 5.0f;

    for (Character& character : characters) {
        character.currentMana = std::clamp(
            character.currentMana - (manaDrainRate * deltaTime),
            0.0f,
            character.maximumMana
        );
    }
}