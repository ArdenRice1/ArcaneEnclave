#include "World.h"

void World::InitializeTestWorld() {
    nodes = {
        { WorldNodeType::ManaWell, Vector2D(200.0f, 200.0f), Vector2D(40.0f, 40.0f) },
        { WorldNodeType::Workshop, Vector2D(700.0f, 400.0f), Vector2D(40.0f, 40.0f) },
        { WorldNodeType::House, Vector2D(350.0f, 600.0f), Vector2D(40.0f, 40.0f) }
    };
}

void World::InitializeTestCharacters() {
    
    characters = {
        {
            1,
            Species::Human,
            Faction::ArcaneEnclave,
            CharacterRole::Wizard,
            Vector2D(0.0f, 0.0f),
            Vector2D(400.0f, 300.0f),
            Vector2D(32.0f, 32.0f)
        },
        {
            2,
            Species::Human,
            Faction::DarkCovenant,
            CharacterRole::Wizard,
            Vector2D(32.0f, 0.0f),
            Vector2D(500.0f, 300.0f),
            Vector2D(32.0f, 32.0f)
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
