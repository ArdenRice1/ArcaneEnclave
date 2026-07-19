#pragma once
#include <vector>
#include "Vector2D.h"
#include "Character.h"

enum class WorldNodeType {
    ManaWell,
    Workshop,
    House
};

struct WorldNode {
    WorldNodeType type;
    Vector2D position;
    Vector2D size;
};


class World {
    public:
    void InitializeTestWorld();
    void InitializeTestCharacters();
    void Update(float deltaTime);
    const std::vector<WorldNode>& GetNodes() const;
    const WorldNode* GetNodeAtPosition(const Vector2D& position) const;
    const std::vector<Character>& GetCharacters() const;
    const Character* GetCharacterAtPosition(const Vector2D& position) const;

    private:
    std::vector<WorldNode> nodes;
    std::vector<Character> characters;
};
