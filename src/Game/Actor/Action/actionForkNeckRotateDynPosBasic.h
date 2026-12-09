// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkNeckRotateDynPosBasic : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<bool>> mUseSimpleOffset_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkNeckRotateDynPosBasic, mUseSimpleOffset_s, 0x10);
        BOTW_CHECK_OFFSET(ForkNeckRotateDynPosBasic, mTargetPos_d, 0x14);
    }
};
BOTW_CHECK_SIZE(ForkNeckRotateDynPosBasic, 0x18);

} // namespace uking::action
