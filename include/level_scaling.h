#ifndef GUARD_LEVEL_SCALING_H
#define GUARD_LEVEL_SCALING_H

enum LevelScalingMode
{
    LEVEL_SCALING_INHERIT,
    LEVEL_SCALING_NONE,
    LEVEL_SCALING_TO_LEVEL_CAP,
    LEVEL_SCALING_PARTY_AVG,
    LEVEL_SCALING_PARTY_HIGHEST,
    LEVEL_SCALING_PARTY_LOWEST
};

struct LevelScalingConfig
{
    u8 mode;
    s8 levelAugmentAdd;
    u8 levelVariationPct;
    u8 minLevel;
    u8 maxLevel;
    bool8 manageEvolutions;
    bool8 excludeFainted;
};

struct TrainerLevelScalingOverride
{
    u16 trainerId;
    struct LevelScalingConfig config;
};

struct EvolutionOverride
{
    u16 species;
    u8 minimumLevel;
    u8 padding;
};

#define LEVEL_SCALING_CONFIG_NONE \
    { .mode = LEVEL_SCALING_NONE }

struct LevelScalingConfig GetTrainerLevelScalingConfig(u16 trainerId);
u8 CalculateScaledLevel(u8 level, const struct LevelScalingConfig *config);
u8 CalculateWildScaledLevel(u8 level);
enum Species CalculateWildScaledSpecies(enum Species species, u8 level);
enum Species ValidateSpeciesForLevel(enum Species species, u8 level);
enum Species EvolveTrainerSpeciesForLevel(enum Species species, u8 level);
u8 CalculatePlayerPartyBaseLevel(u8 mode, bool8 excludeFainted);
const struct EvolutionOverride *GetEvolutionOverride(enum Species species);
enum Ability GetScaledTrainerAbility(enum Species originalSpecies, enum Species scaledSpecies, enum Ability ability);

#endif // GUARD_LEVEL_SCALING_H