// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AscendingCurrent : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool hasUpdateForPreDeleteCb();

  protected:
    gptr<const be<f32>> mWindSpeed_s{};
    be<u32> mState14{};
    gptr<void> mWindArea{};
    BOTW_PAD(0x1c, 0x1c);
    be<u32> mEffectHandleHi{};
    be<u32> mEffectHandleLo{};
    gptr<void> mSecondaryEffectHandle{};
    be<u32> mSecondaryEffectId{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AscendingCurrent, mWindSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(AscendingCurrent, mState14, 0x14);
        BOTW_CHECK_OFFSET(AscendingCurrent, mWindArea, 0x18);
        BOTW_CHECK_OFFSET(AscendingCurrent, mEffectHandleHi, 0x38);
        BOTW_CHECK_OFFSET(AscendingCurrent, mEffectHandleLo, 0x3c);
        BOTW_CHECK_OFFSET(AscendingCurrent, mSecondaryEffectHandle, 0x40);
        BOTW_CHECK_OFFSET(AscendingCurrent, mSecondaryEffectId, 0x44);
    }
};
BOTW_CHECK_SIZE(AscendingCurrent, 0x48);

} // namespace uking::action
