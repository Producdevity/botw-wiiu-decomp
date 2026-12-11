// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include <math/seadVector.h>

namespace uking::action {

class CollaboShootingStartFlying : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mMaxTime_s{};
    gptr<const be<f32>> mMinTime_s{};
    BOTW_PAD(0x18, 0x24);
    sead::Vector3f mVec3c{};
    be<f32> mDuration48{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CollaboShootingStartFlying, mMaxTime_s, 0x10);
        BOTW_CHECK_OFFSET(CollaboShootingStartFlying, mMinTime_s, 0x14);
        BOTW_CHECK_OFFSET(CollaboShootingStartFlying, mVec3c, 0x3c);
        BOTW_CHECK_OFFSET(CollaboShootingStartFlying, mDuration48, 0x48);
    }
};
BOTW_CHECK_SIZE(CollaboShootingStartFlying, 0x4c);

} // namespace uking::action
