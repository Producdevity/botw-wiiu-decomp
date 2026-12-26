// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadVector.h"

namespace uking::action {

class ShutterClose : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();
    void calc_();

  protected:
    sead::SafeString mASName_s{};
    gptr<const be<s32>> mMoveAxis_m{};
    gptr<const be<f32>> mMoveDis_m{};
    gptr<const be<f32>> mMoveSpeed_m{};
    sead::Vector3f mOffset{};
    sead::Vector3f mTargetOffset{};
    u8 mPad3c[0xc]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ShutterClose, mASName_s, 0x10);
        BOTW_CHECK_OFFSET(ShutterClose, mMoveAxis_m, 0x18);
        BOTW_CHECK_OFFSET(ShutterClose, mMoveDis_m, 0x1c);
        BOTW_CHECK_OFFSET(ShutterClose, mMoveSpeed_m, 0x20);
        BOTW_CHECK_OFFSET(ShutterClose, mOffset, 0x24);
        BOTW_CHECK_OFFSET(ShutterClose, mTargetOffset, 0x30);
    }
};
BOTW_CHECK_SIZE(ShutterClose, 0x48);

} // namespace uking::action
