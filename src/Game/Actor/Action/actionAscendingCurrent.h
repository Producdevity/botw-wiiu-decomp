// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AscendingCurrent : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool hasUpdateForPreDeleteCb();

  protected:
    gptr<const be<f32>> mWindSpeed_s{};
    BOTW_PAD(0x14, 0x04);
    gptr<void> mWindArea{};
    BOTW_PAD(0x1c, 0x1c);
    be<u32> mEffectHandleHi{};
    be<u32> mEffectHandleLo{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AscendingCurrent, mWindSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(AscendingCurrent, mWindArea, 0x18);
        BOTW_CHECK_OFFSET(AscendingCurrent, mEffectHandleHi, 0x38);
        BOTW_CHECK_OFFSET(AscendingCurrent, mEffectHandleLo, 0x3c);
    }
};
BOTW_CHECK_SIZE(AscendingCurrent, 0x40);

} // namespace uking::action
