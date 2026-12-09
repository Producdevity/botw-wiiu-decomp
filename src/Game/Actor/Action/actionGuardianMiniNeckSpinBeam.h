// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianMiniNeckSpinBeam : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xec]{};
    gptr<const be<s32>> mSpinNum_s{};
    gptr<const be<s32>> mMaxLengthTime_s{};
    gptr<const be<bool>> mIsStraight_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniNeckSpinBeam, mSpinNum_s, 0xfc);
        BOTW_CHECK_OFFSET(GuardianMiniNeckSpinBeam, mMaxLengthTime_s, 0x100);
        BOTW_CHECK_OFFSET(GuardianMiniNeckSpinBeam, mIsStraight_s, 0x104);
    }
};
BOTW_CHECK_SIZE(GuardianMiniNeckSpinBeam, 0x108);

} // namespace uking::action
