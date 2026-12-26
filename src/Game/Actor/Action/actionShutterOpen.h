// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ShutterOpen : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    void calc_();

  protected:
    gptr<const be<bool>> mOnLink_s{};
    gptr<const be<bool>> mIsPreOpen_s{};
    sead::SafeString mASName_s{};
    gptr<const be<s32>> mMoveAxis_m{};
    gptr<const be<f32>> mMoveDis_m{};
    gptr<const be<f32>> mMoveSpeed_m{};
    sead::Vector3f mCurOffset{};
    sead::Vector3f mTargetOffset{};
    sead::Vector3f mMoveDir{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ShutterOpen, mOnLink_s, 0x10);
        BOTW_CHECK_OFFSET(ShutterOpen, mIsPreOpen_s, 0x14);
        BOTW_CHECK_OFFSET(ShutterOpen, mASName_s, 0x18);
        BOTW_CHECK_OFFSET(ShutterOpen, mMoveAxis_m, 0x20);
        BOTW_CHECK_OFFSET(ShutterOpen, mMoveDis_m, 0x24);
        BOTW_CHECK_OFFSET(ShutterOpen, mMoveSpeed_m, 0x28);
        BOTW_CHECK_OFFSET(ShutterOpen, mCurOffset, 0x2c);
        BOTW_CHECK_OFFSET(ShutterOpen, mTargetOffset, 0x38);
        BOTW_CHECK_OFFSET(ShutterOpen, mMoveDir, 0x44);
    }
};
BOTW_CHECK_SIZE(ShutterOpen, 0x50);

} // namespace uking::action
