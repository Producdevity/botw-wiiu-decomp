// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseRideTurn : public ksys::act::ai::Ai {
  public:
    static HorseRideTurn* construct(HorseRideTurn* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mFinAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRideTurn, mFinAngle_s, 0x20);
        BOTW_CHECK_OFFSET(HorseRideTurn, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(HorseRideTurn, 0x28);

} // namespace uking::ai
