// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class IchigekiHeartDecrease : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mUseFrame_d{};
    gptr<be<s32>> mIsUseConstSpeed_d{};
    be<f32> mElapsedTime{};
    be<s32> mStartLife{};
    be<s32> mTargetLife{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(IchigekiHeartDecrease, mUseFrame_d, 0x10);
        BOTW_CHECK_OFFSET(IchigekiHeartDecrease, mIsUseConstSpeed_d, 0x14);
        BOTW_CHECK_OFFSET(IchigekiHeartDecrease, mElapsedTime, 0x18);
        BOTW_CHECK_OFFSET(IchigekiHeartDecrease, mStartLife, 0x1c);
        BOTW_CHECK_OFFSET(IchigekiHeartDecrease, mTargetLife, 0x20);
    }
};
BOTW_CHECK_SIZE(IchigekiHeartDecrease, 0x24);

} // namespace uking::action
