// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadVector.h"

namespace uking::action {

class Fall : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mInWaterDepth_s{};
    sead::SafeString mASName_s{};
    be<f32> mSpeed{};
    be<f32> mTargetSpeed{};
    u8 mPad24[0x4]{};
    sead::Vector3f mStartAngularVelocity{};
    sead::Vector3f mAngularVelocity{};
    u8 mPad40[0xc]{};
    sead::Vector3f mMoveDir{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Fall, mInWaterDepth_s, 0x10);
        BOTW_CHECK_OFFSET(Fall, mASName_s, 0x14);
        BOTW_CHECK_OFFSET(Fall, mSpeed, 0x1c);
        BOTW_CHECK_OFFSET(Fall, mTargetSpeed, 0x20);
        BOTW_CHECK_OFFSET(Fall, mStartAngularVelocity, 0x28);
        BOTW_CHECK_OFFSET(Fall, mAngularVelocity, 0x34);
        BOTW_CHECK_OFFSET(Fall, mMoveDir, 0x4c);
    }
};
BOTW_CHECK_SIZE(Fall, 0x58);

} // namespace uking::action
