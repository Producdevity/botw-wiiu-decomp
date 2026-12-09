// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DemoCookPotCook : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mMaterialTargetBone_s{};
    gptr<const be<s32>> mFairyTargetBone_s{};
    gptr<be<bool>> mIsSuccess_d{};
    gptr<void> mCurrentCookResultHolder_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DemoCookPotCook, mMaterialTargetBone_s, 0x10);
        BOTW_CHECK_OFFSET(DemoCookPotCook, mFairyTargetBone_s, 0x14);
        BOTW_CHECK_OFFSET(DemoCookPotCook, mIsSuccess_d, 0x18);
        BOTW_CHECK_OFFSET(DemoCookPotCook, mCurrentCookResultHolder_a, 0x1c);
    }
};
BOTW_CHECK_SIZE(DemoCookPotCook, 0x20);

} // namespace uking::action
