// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class CheckLineOfSightSelector : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mDirectionNum_s{};
    gptr<const be<f32>> mDirectionAngle_s{};
    gptr<const be<f32>> mDistance_s{};
    gptr<const be<f32>> mRadiusScale_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckLineOfSightSelector, mDirectionNum_s, 0x20);
        BOTW_CHECK_OFFSET(CheckLineOfSightSelector, mDirectionAngle_s, 0x24);
        BOTW_CHECK_OFFSET(CheckLineOfSightSelector, mDistance_s, 0x28);
        BOTW_CHECK_OFFSET(CheckLineOfSightSelector, mRadiusScale_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(CheckLineOfSightSelector, 0x30);

} // namespace uking::ai
