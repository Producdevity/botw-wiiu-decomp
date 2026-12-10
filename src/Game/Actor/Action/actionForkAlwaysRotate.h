// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAlwaysRotate : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<bool>> mOnEndForceStop_s{};
    gptr<const sead::Vector3f> mRotAxis_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkAlwaysRotate, mRotSpd_s, 0x10);
        BOTW_CHECK_OFFSET(ForkAlwaysRotate, mOnEndForceStop_s, 0x14);
        BOTW_CHECK_OFFSET(ForkAlwaysRotate, mRotAxis_s, 0x18);
    }
};
BOTW_CHECK_SIZE(ForkAlwaysRotate, 0x1c);

} // namespace uking::action
