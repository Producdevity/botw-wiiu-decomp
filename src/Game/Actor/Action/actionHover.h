// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Hover : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x18);
    gptr<const be<s32>> mTime_s{};
    gptr<const be<s32>> mTimeRand_s{};
    sead::SafeString mASName_s{};
    be<f32> mHoverTime{};
    be<f32> mHoverTimeCopy{};
    be<f32> mHoverDir{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Hover, mTime_s, 0x28);
        BOTW_CHECK_OFFSET(Hover, mTimeRand_s, 0x2c);
        BOTW_CHECK_OFFSET(Hover, mASName_s, 0x30);
        BOTW_CHECK_OFFSET(Hover, mHoverTime, 0x38);
        BOTW_CHECK_OFFSET(Hover, mHoverTimeCopy, 0x3c);
        BOTW_CHECK_OFFSET(Hover, mHoverDir, 0x40);
    }
};
BOTW_CHECK_SIZE(Hover, 0x44);

} // namespace uking::action
