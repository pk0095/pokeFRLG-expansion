#ifndef GUARD_LEVEL_SCALING_RULES_H
#define GUARD_LEVEL_SCALING_RULES_H

static const struct TrainerLevelScalingOverride sTrainerLevelScalingOverrides[] =
{
    // Add individual trainer overrides here.
    // Example:
    // {
    //     .trainerId = TRAINER_ROXANNE,
    //     .config = {
    //         .mode = LEVEL_SCALING_PARTY_AVG,
    //         .levelAugmentAdd = 0,
    //         .levelVariationPct = 0,
    //         .minLevel = 0,
    //         .maxLevel = 0,
    //         .manageEvolutions = TRUE,
    //         .excludeFainted = FALSE,
    //     },
    // },

    { .trainerId = TRAINERS_COUNT },
};

#endif // GUARD_LEVEL_SCALING_RULES_H
