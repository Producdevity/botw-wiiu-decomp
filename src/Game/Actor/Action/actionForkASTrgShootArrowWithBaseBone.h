// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkASTrgShootArrowWithBaseBone : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<f32>> mFrontDirAngle_s{};
    gptr<const be<bool>> mIsAddTargetActorAimPosHeight_s{};
    sead::SafeString mBaseBoneName_s{};
    gptr<const sead::Vector3f> mFrontDirOfBaseBone_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkASTrgShootArrowWithBaseBone, mFrontDirAngle_s, 0x3c);
        BOTW_CHECK_OFFSET(ForkASTrgShootArrowWithBaseBone, mIsAddTargetActorAimPosHeight_s, 0x40);
        BOTW_CHECK_OFFSET(ForkASTrgShootArrowWithBaseBone, mBaseBoneName_s, 0x44);
        BOTW_CHECK_OFFSET(ForkASTrgShootArrowWithBaseBone, mFrontDirOfBaseBone_s, 0x4c);
    }
};
BOTW_CHECK_SIZE(ForkASTrgShootArrowWithBaseBone, 0x50);

} // namespace uking::action
