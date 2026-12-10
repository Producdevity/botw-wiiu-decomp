// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossBowBlowOff : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xd0]{};
    gptr<const be<s32>> mAddForceRecoverTime_s{};
    gptr<const be<bool>> mIsRemoveCharacterController_s{};
    gptr<const sead::Vector3f> mForceRecoverDist_s{};
    gptr<const sead::Vector3f> mForceRecoverOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossBowBlowOff, mAddForceRecoverTime_s, 0xe0);
        BOTW_CHECK_OFFSET(SiteBossBowBlowOff, mIsRemoveCharacterController_s, 0xe4);
        BOTW_CHECK_OFFSET(SiteBossBowBlowOff, mForceRecoverDist_s, 0xe8);
        BOTW_CHECK_OFFSET(SiteBossBowBlowOff, mForceRecoverOffset_s, 0xec);
    }
};
BOTW_CHECK_SIZE(SiteBossBowBlowOff, 0xf0);

} // namespace uking::action
