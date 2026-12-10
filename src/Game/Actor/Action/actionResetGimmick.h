// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ResetGimmick : public ksys::act::ai::Action {
  public:
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mSystemResetOption_d{};
    gptr<be<bool>> mIsResetCamera_d{};
    sead::SafeString mAdditionalResetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ResetGimmick, mSystemResetOption_d, 0x10);
        BOTW_CHECK_OFFSET(ResetGimmick, mIsResetCamera_d, 0x14);
        BOTW_CHECK_OFFSET(ResetGimmick, mAdditionalResetActor_d, 0x18);
    }
};
BOTW_CHECK_SIZE(ResetGimmick, 0x20);

} // namespace uking::action
