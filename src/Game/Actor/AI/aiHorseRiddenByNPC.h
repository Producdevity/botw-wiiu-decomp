// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseRiddenByNPC : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<f32>> mNavMeshCharacterScaleAtPrecise_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRiddenByNPC, mNavMeshCharacterScaleAtPrecise_s, 0x28);
    }
};
BOTW_CHECK_SIZE(HorseRiddenByNPC, 0x2c);

} // namespace uking::ai
