#include "global.h"
#include "battle.h"
#include "caps.h"
#include "level_scaling.h"
#include "pokemon.h"
#include "random.h"
#include "constants/opponents.h"
#include "data/level_scaling_evolution_overrides.h"
#include "data/level_scaling_rules.h"

u8 CalculatePlayerPartyBaseLevel(u8 mode, bool8 excludeFainted)
{
    u32 totalLevel = 0;
    u8 highestLevel = 0;
    u8 lowestLevel = MAX_LEVEL;
    u8 count = 0;
    u8 i;

    if (mode == LEVEL_SCALING_NONE)
        return 0;

    if (mode == LEVEL_SCALING_TO_LEVEL_CAP)
        return GetCurrentLevelCap() > MAX_LEVEL ? MAX_LEVEL : GetCurrentLevelCap();

    for (i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u8 level;

        if (!IsMonValidForBattle(mon))
            continue;

        if (excludeFainted && !IsMonValidAndAliveForBattle(mon))
            continue;

        level = GetMonData(mon, MON_DATA_LEVEL);
        totalLevel += level;

        if (level > highestLevel)
            highestLevel = level;
        if (level < lowestLevel)
            lowestLevel = level;

        count++;
    }

    if (count == 0)
        return 1;

    switch (mode)
    {
    case LEVEL_SCALING_PARTY_HIGHEST:
        return highestLevel;
    case LEVEL_SCALING_PARTY_LOWEST:
        return lowestLevel;
    case LEVEL_SCALING_PARTY_AVG:
    default:
        return totalLevel / count;
    }
}

static const struct LevelScalingConfig sDefaultTrainerScalingConfig =
{
    .mode = B_TRAINER_SCALING_DEFAULT_MODE,
    .levelAugmentAdd = B_TRAINER_SCALING_LEVEL_AUGMENT,
    .levelVariationPct = B_TRAINER_SCALING_LEVEL_VARIATION_PCT,
    .minLevel = B_TRAINER_SCALING_MIN_LEVEL,
    .maxLevel = B_TRAINER_SCALING_MAX_LEVEL,
    .manageEvolutions = B_TRAINER_SCALING_MANAGE_EVOLUTIONS,
    .excludeFainted = B_TRAINER_SCALING_EXCLUDE_FAINTED,
};

static const struct LevelScalingConfig sDefaultWildScalingConfig =
{
    .mode = B_WILD_SCALING_DEFAULT_MODE,
    .levelAugmentAdd = B_WILD_SCALING_LEVEL_AUGMENT,
    .levelVariationPct = B_WILD_SCALING_LEVEL_VARIATION_PCT,
    .minLevel = B_WILD_SCALING_MIN_LEVEL,
    .maxLevel = B_WILD_SCALING_MAX_LEVEL,
    .manageEvolutions = B_WILD_SCALING_MANAGE_EVOLUTIONS,
    .excludeFainted = B_WILD_SCALING_EXCLUDE_FAINTED,
};

struct LevelScalingConfig GetTrainerLevelScalingConfig(u16 trainerId)
{
#if B_SCALING_USE_OVERRIDES
    u16 i;

    for (i = 0; sTrainerLevelScalingOverrides[i].trainerId != TRAINERS_COUNT; i++)
    {
        if (sTrainerLevelScalingOverrides[i].trainerId == trainerId)
            return sTrainerLevelScalingOverrides[i].config;
    }
#endif

    return sDefaultTrainerScalingConfig;
}

u8 CalculateScaledLevel(u8 level, const struct LevelScalingConfig *config)
{
    u8 baseLevel;
    s16 scaledLevel;
    u8 maxReduction;

    if (config->mode == LEVEL_SCALING_NONE)
        return level;

    baseLevel = CalculatePlayerPartyBaseLevel(config->mode, config->excludeFainted);

    if (baseLevel == 0)
        return level;

    scaledLevel = baseLevel + config->levelAugmentAdd;

    if (scaledLevel < 1)
        scaledLevel = 1;

    maxReduction = scaledLevel * config->levelVariationPct / 100;
    if (config->levelVariationPct != 0 && maxReduction == 0)
        maxReduction = 1;

    if (maxReduction != 0)
        scaledLevel -= Random() % (maxReduction + 1);

    if (config->minLevel != 0 && scaledLevel < config->minLevel)
        scaledLevel = config->minLevel;

    if (config->maxLevel != 0 && scaledLevel > config->maxLevel)
        scaledLevel = config->maxLevel;

    if (scaledLevel < 1)
        scaledLevel = 1;
    if (scaledLevel > MAX_LEVEL)
        scaledLevel = MAX_LEVEL;

    return scaledLevel;
}

u8 CalculateWildScaledLevel(u8 level)
{
#if B_LEVEL_SCALING_ENABLED && B_WILD_SCALING_ENABLED
    return CalculateScaledLevel(level, &sDefaultWildScalingConfig);
#else
    return level;
#endif
}

enum Species CalculateWildScaledSpecies(enum Species species, u8 level)
{
#if B_LEVEL_SCALING_ENABLED && B_WILD_SCALING_ENABLED
    if (sDefaultWildScalingConfig.manageEvolutions)
    {
        // Babies stay babies in the wild
        if (species == SPECIES_WYNAUT || species == SPECIES_SMOOCHUM
         || species == SPECIES_ELEKID || species == SPECIES_MAGBY)
            return species;
        return EvolveTrainerSpeciesForLevel(ValidateSpeciesForLevel(species, level), level);
    }
#endif
    return species;
}

const struct EvolutionOverride *GetEvolutionOverride(enum Species species)
{
    u16 i;

    for (i = 0; gEvolutionOverrides[i].species != SPECIES_NONE; i++)
    {
        if (gEvolutionOverrides[i].species == species)
            return &gEvolutionOverrides[i];
    }

    return NULL;
}

static bool8 IsSpeciesLegalAtLevel(enum Species species, u8 level, u8 depth)
{
    const struct EvolutionOverride *override;
    const struct Evolution *evolutions;
    bool8 hasPreEvolution = FALSE;
    u16 i, j;
    u8 minimumLevel;

    if (depth >= 10)
        return FALSE;

    override = GetEvolutionOverride(species);

    for (i = SPECIES_BULBASAUR; i < NUM_SPECIES; i++)
    {
        if (!IsSpeciesEnabled(i))
            continue;

        evolutions = GetSpeciesEvolutions(i);
        if (evolutions == NULL)
            continue;

        for (j = 0; evolutions[j].method != EVOLUTIONS_END; j++)
        {
            if (SanitizeSpeciesId(evolutions[j].targetSpecies) != species)
                continue;

            hasPreEvolution = TRUE;

            if ((evolutions[j].method == EVO_LEVEL
              || evolutions[j].method == EVO_LEVEL_BATTLE_ONLY)
             && evolutions[j].param != 0)
                minimumLevel = evolutions[j].param;
            else if (override != NULL)
                minimumLevel = override->minimumLevel;
            else
                minimumLevel = 1;

            if (level >= minimumLevel
             && IsSpeciesLegalAtLevel(i, level, depth + 1))
                return TRUE;
        }
    }

    return !hasPreEvolution;
}

static enum Species FindLegalSpeciesForLevel(enum Species species, u8 level, u8 depth)
{
    const struct Evolution *evolutions;
    enum Species result;
    u16 i, j;

    if (IsSpeciesLegalAtLevel(species, level, 0))
        return species;

    if (depth >= 10)
        return SPECIES_NONE;

    for (i = SPECIES_BULBASAUR; i < NUM_SPECIES; i++)
    {
        if (!IsSpeciesEnabled(i))
            continue;

        evolutions = GetSpeciesEvolutions(i);
        if (evolutions == NULL)
            continue;

        for (j = 0; evolutions[j].method != EVOLUTIONS_END; j++)
        {
            if (SanitizeSpeciesId(evolutions[j].targetSpecies) != species)
                continue;

            result = FindLegalSpeciesForLevel(i, level, depth + 1);
            if (result != SPECIES_NONE)
                return result;
        }
    }

    return SPECIES_NONE;
}

enum Species ValidateSpeciesForLevel(enum Species species, u8 level)
{
    enum Species result = FindLegalSpeciesForLevel(species, level, 0);

    return result != SPECIES_NONE ? result : species;
}

enum Species EvolveTrainerSpeciesForLevel(enum Species species, u8 level)
{
    const struct Evolution *evolutions;
    enum Species evolvedSpecies;
    u16 i;
    u8 depth = 0;

    while (depth < 10)
    {
        evolutions = GetSpeciesEvolutions(species);
        evolvedSpecies = SPECIES_NONE;
        if (evolutions == NULL)
            break;

        if (evolutions == NULL)
            break;

        for (i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
        {
            // Only apply unconditional, level-based evolutions.
            if (evolutions[i].method != EVO_LEVEL
             || evolutions[i].params != NULL
             || level < evolutions[i].param)
                continue;

            if (!IsSpeciesEnabled(evolutions[i].targetSpecies))
                continue;

            evolvedSpecies = SanitizeSpeciesId(evolutions[i].targetSpecies);
            break;
        }

        if (evolvedSpecies == SPECIES_NONE)
            break;

        species = evolvedSpecies;
        depth++;
    }

    return species;
}

enum Ability GetScaledTrainerAbility(enum Species originalSpecies, enum Species scaledSpecies, enum Ability ability)
{
    u8 slot;

    if (GetSpeciesAbility(scaledSpecies, 0) == ability
     || GetSpeciesAbility(scaledSpecies, 1) == ability)
        return ability;

    for (slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
    {
        if (GetSpeciesAbility(originalSpecies, slot) == ability)
            return GetSpeciesAbility(scaledSpecies, slot);
    }

    return GetSpeciesAbility(scaledSpecies, 0);
}