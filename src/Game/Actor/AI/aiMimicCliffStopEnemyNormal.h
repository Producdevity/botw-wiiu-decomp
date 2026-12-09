// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MimicCliffStopEnemyNormal : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x120]{};
    gptr<const be<f32>> mJumpDistXZ_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MimicCliffStopEnemyNormal, mJumpDistXZ_s, 0x140);
    }
};
BOTW_CHECK_SIZE(MimicCliffStopEnemyNormal, 0x144);

} // namespace uking::ai
