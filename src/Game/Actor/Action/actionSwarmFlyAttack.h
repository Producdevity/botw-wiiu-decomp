// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwarmFlyAttack : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xd8]{};
    gptr<const be<s32>> mFailTimeInClosePos_s{};
    gptr<const be<s32>> mApplyMaterialAnimNumPerFrame_s{};
    gptr<const be<f32>> mApplyMaterialAnimDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwarmFlyAttack, mFailTimeInClosePos_s, 0xe8);
        BOTW_CHECK_OFFSET(SwarmFlyAttack, mApplyMaterialAnimNumPerFrame_s, 0xec);
        BOTW_CHECK_OFFSET(SwarmFlyAttack, mApplyMaterialAnimDist_s, 0xf0);
    }
};
BOTW_CHECK_SIZE(SwarmFlyAttack, 0xf4);

} // namespace uking::action
