// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorHorseNoise.h"
#include "Game/Actor/Behavior/behaviorCommon.h"
#include "Game/Actor/Behavior/behaviorHorseCommon.h"

namespace uking::behavior {

namespace {
f32 max(f32 a, f32 b) { return a >= b ? a : b; }

/// Name of the animation that the actor plays.
const sead::SafeString& getAnimationName(void* as_list) {
    return *botw::abi::call<const sead::SafeString*>(0x0370e458u, as_list, 0u, 0u);
}
} // namespace

void HorseNoise::calc() {
    auto* const horse = detail::ptrOf(mActor);
    const auto* horse_info =
        detail::vcallAt<const HorseInfo*>(horse, ActorView::kVtableOffset, 0x41c);
    if (horse_info == nullptr)
        return;

    f32 noise = 0.0f;
    switch (horse_info->getGear()) {
    case 0:
        noise = *mNoiseWait_s;
        break;
    case 1:
        noise = *mNoiseGear1_s;
        break;
    case 2:
        noise = *mNoiseGear2_s;
        break;
    case 3:
        noise = *mNoiseGear3_s;
        break;
    case 4:
        noise = *mNoiseGearTop_s;
        break;
    default:
        break;
    }

    const auto& animation = getAnimationName(detail::ptrOf(actorView(mActor)->mASList));
    const auto is_playing = [&animation](u32 name) {
        return animation.isEqual(*detail::globalPtr<const sead::SafeString>(name));
    };
    if (is_playing(HorseAnimation::kCourbette) || is_playing(HorseAnimation::kCourbetteForRodeo))
        noise = max(*mNoiseCourbette_s, noise);
    else if (is_playing(HorseAnimation::kDamage))
        noise = max(*mNoiseDamage_s, noise);
    else if (is_playing(HorseAnimation::kMoveShift))
        noise = max(*mNoiseMoveShift_s, noise);
    else if (is_playing(HorseAnimation::kMoveBack))
        noise = max(*mNoiseMoveBack_s, noise);

    botw::abi::call<void>(0x0294e104u, detail::ptrOf(mActor), noise, 1u, 0u);
}

BOTW_EXPORT(0x029c25c8, &HorseNoise::calc);

} // namespace uking::behavior
