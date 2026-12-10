// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkSetSwarmMaterialAnimByDist : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mApplyMaterialAnimNumPerFrame_s{};
    gptr<const be<s32>> mSetState_s{};
    gptr<const be<f32>> mApplyMaterialAnimDist_s{};
    gptr<const be<f32>> mMaterialAnimFrame_s{};
    sead::SafeString mMaterialAnimName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkSetSwarmMaterialAnimByDist, mApplyMaterialAnimNumPerFrame_s, 0x10);
        BOTW_CHECK_OFFSET(ForkSetSwarmMaterialAnimByDist, mSetState_s, 0x14);
        BOTW_CHECK_OFFSET(ForkSetSwarmMaterialAnimByDist, mApplyMaterialAnimDist_s, 0x18);
        BOTW_CHECK_OFFSET(ForkSetSwarmMaterialAnimByDist, mMaterialAnimFrame_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkSetSwarmMaterialAnimByDist, mMaterialAnimName_s, 0x20);
        BOTW_CHECK_OFFSET(ForkSetSwarmMaterialAnimByDist, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(ForkSetSwarmMaterialAnimByDist, 0x2c);

} // namespace uking::action
