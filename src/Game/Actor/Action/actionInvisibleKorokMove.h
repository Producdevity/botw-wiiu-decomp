// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadVector.h"

namespace uking::action {

class InvisibleKorokMove : public ksys::act::ai::Action {
  public:
    void loadParams_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<f32>> mSpeed_d{};
    gptr<be<bool>> mIsBezier_d{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(InvisibleKorokMove, mSpeed_d, 0x10);
        BOTW_CHECK_OFFSET(InvisibleKorokMove, mIsBezier_d, 0x14);
        BOTW_CHECK_OFFSET(InvisibleKorokMove, mTargetPos_d, 0x18);
    }
};
BOTW_CHECK_SIZE(InvisibleKorokMove, 0x1c);

} // namespace uking::action
