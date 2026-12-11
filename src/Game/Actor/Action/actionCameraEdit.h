// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CameraEdit : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const char> mNormal_s{};
    gptr<const char> mLockOn_s{};
    gptr<const char> mWall_s{};
    gptr<const char> mNormalSubject_s{};
    gptr<const char> mBow_s{};
    gptr<const char> mBowSquat_s{};
    gptr<const char> mBowLockOn_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CameraEdit, mNormal_s, 0x10);
        BOTW_CHECK_OFFSET(CameraEdit, mLockOn_s, 0x14);
        BOTW_CHECK_OFFSET(CameraEdit, mWall_s, 0x18);
        BOTW_CHECK_OFFSET(CameraEdit, mNormalSubject_s, 0x1c);
        BOTW_CHECK_OFFSET(CameraEdit, mBow_s, 0x20);
        BOTW_CHECK_OFFSET(CameraEdit, mBowSquat_s, 0x24);
        BOTW_CHECK_OFFSET(CameraEdit, mBowLockOn_s, 0x28);
    }
};
BOTW_CHECK_SIZE(CameraEdit, 0x2c);

} // namespace uking::action
