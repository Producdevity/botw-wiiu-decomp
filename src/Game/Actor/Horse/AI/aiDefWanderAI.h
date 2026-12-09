// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DefWanderAI : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mFinishChangeCount_s{};
    gptr<const be<f32>> mChangeWaitRate_s{};
    gptr<const be<f32>> mMaxWaitTime_s{};
    gptr<const be<f32>> mMinWaitTime_s{};
    gptr<const be<bool>> mCheckWaitIsChangable_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DefWanderAI, mFinishChangeCount_s, 0x20);
        BOTW_CHECK_OFFSET(DefWanderAI, mChangeWaitRate_s, 0x24);
        BOTW_CHECK_OFFSET(DefWanderAI, mMaxWaitTime_s, 0x28);
        BOTW_CHECK_OFFSET(DefWanderAI, mMinWaitTime_s, 0x2c);
        BOTW_CHECK_OFFSET(DefWanderAI, mCheckWaitIsChangable_s, 0x30);
    }
};
BOTW_CHECK_SIZE(DefWanderAI, 0x34);

} // namespace uking::ai
