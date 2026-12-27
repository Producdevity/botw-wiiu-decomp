// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossGetUpLinear : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xf4]{};
    gptr<const be<bool>> mIsRestoreRigidBody_s{};
    gptr<const sead::Vector3f> mForceRecoverOffset_s{};
    gptr<const sead::Vector3f> mForceRecoverDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossGetUpLinear, mIsRestoreRigidBody_s, 0x104);
        BOTW_CHECK_OFFSET(SiteBossGetUpLinear, mForceRecoverOffset_s, 0x108);
        BOTW_CHECK_OFFSET(SiteBossGetUpLinear, mForceRecoverDist_s, 0x10c);
    }
};
BOTW_CHECK_SIZE(SiteBossGetUpLinear, 0x110);

} // namespace uking::action
