// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class StalEnemyNoHeadWait : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mRebootDistance_s{};
    gptr<const be<f32>> mRebootTimer_s{};
    gptr<be<bool>> mIsExistLivingHead_d{};
    gptr<be<bool>> mIsExistActiveActor_d{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StalEnemyNoHeadWait, mRebootDistance_s, 0x20);
        BOTW_CHECK_OFFSET(StalEnemyNoHeadWait, mRebootTimer_s, 0x24);
        BOTW_CHECK_OFFSET(StalEnemyNoHeadWait, mIsExistLivingHead_d, 0x28);
        BOTW_CHECK_OFFSET(StalEnemyNoHeadWait, mIsExistActiveActor_d, 0x2c);
        BOTW_CHECK_OFFSET(StalEnemyNoHeadWait, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(StalEnemyNoHeadWait, 0x34);

} // namespace uking::ai
