// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAlwaysForceGetUpWithOffset : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x4c);
    gptr<const sead::Vector3f> mRotCenterPos_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkAlwaysForceGetUpWithOffset, mRotCenterPos_s, 0x5c);
    }
};
BOTW_CHECK_SIZE(ForkAlwaysForceGetUpWithOffset, 0x60);

} // namespace uking::action
