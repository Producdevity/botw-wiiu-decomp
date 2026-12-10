// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class IgniteToTargetSimple : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x14);
    gptr<const be<f32>> mIgniteSpeed_s{};
    gptr<const be<f32>> mOffsetHeight_s{};
    gptr<const be<bool>> mIsConnectChild_s{};
    sead::SafeString mBaseNode_s{};
    gptr<const sead::Vector3f> mIgniteOffset_s{};
    gptr<const sead::Vector3f> mIgniteRotate_s{};
    gptr<const sead::Vector3f> mIgniteRotSpeed_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<gptr<ksys::act::BaseProcHandle>> mIgniteHandle_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(IgniteToTargetSimple, mIgniteSpeed_s, 0x24);
        BOTW_CHECK_OFFSET(IgniteToTargetSimple, mOffsetHeight_s, 0x28);
        BOTW_CHECK_OFFSET(IgniteToTargetSimple, mIsConnectChild_s, 0x2c);
        BOTW_CHECK_OFFSET(IgniteToTargetSimple, mBaseNode_s, 0x30);
        BOTW_CHECK_OFFSET(IgniteToTargetSimple, mIgniteOffset_s, 0x38);
        BOTW_CHECK_OFFSET(IgniteToTargetSimple, mIgniteRotate_s, 0x3c);
        BOTW_CHECK_OFFSET(IgniteToTargetSimple, mIgniteRotSpeed_s, 0x40);
        BOTW_CHECK_OFFSET(IgniteToTargetSimple, mTargetPos_d, 0x44);
        BOTW_CHECK_OFFSET(IgniteToTargetSimple, mIgniteHandle_d, 0x48);
    }
};
BOTW_CHECK_SIZE(IgniteToTargetSimple, 0x4c);

} // namespace uking::action
