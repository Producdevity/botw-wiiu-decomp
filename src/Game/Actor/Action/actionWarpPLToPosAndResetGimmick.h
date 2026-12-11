// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WarpPLToPosAndResetGimmick : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<f32>> mRotationY_d{};
    gptr<sead::Vector3f> mDestination_d{};
    gptr<be<s32>> mSystemResetOption_d{};
    sead::SafeString mAdditionalResetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpPLToPosAndResetGimmick, mRotationY_d, 0x10);
        BOTW_CHECK_OFFSET(WarpPLToPosAndResetGimmick, mDestination_d, 0x14);
        BOTW_CHECK_OFFSET(WarpPLToPosAndResetGimmick, mSystemResetOption_d, 0x18);
        BOTW_CHECK_OFFSET(WarpPLToPosAndResetGimmick, mAdditionalResetActor_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(WarpPLToPosAndResetGimmick, 0x24);

} // namespace uking::action
