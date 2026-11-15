#pragma once
#include <cstdint>


struct AbilityScores {
    uint32_t strength     = 10;
    uint32_t agility      = 10;
    uint32_t stamina      = 10;
    uint32_t constitution = 10;
    uint32_t knowledge    = 10;
    uint32_t insight      = 10;
    uint32_t charisma     = 10;
    uint32_t presence     = 10;
};

struct EntityStats {
    uint32_t level = 1;

    float movement;

    AbilityScores scores;
    AbilityScores scores_current;

    uint32_t gold = 100;

    uint32_t max_hp() const;
    float max_movement() const;

    void reset_turn();
};

