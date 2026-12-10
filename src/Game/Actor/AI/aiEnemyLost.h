// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyLost : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<s32>> mRailCheckInterval_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<f32>> mForceReturnNoCameraRad_s{};
    gptr<const be<bool>> mSealForceReturn_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyLost, mRailCheckInterval_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyLost, mTargetPos_d, 0x24);
        BOTW_CHECK_OFFSET(EnemyLost, mForceReturnNoCameraRad_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyLost, mSealForceReturn_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(EnemyLost, 0x30);

} // namespace uking::ai
