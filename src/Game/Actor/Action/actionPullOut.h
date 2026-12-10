// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PullOut : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const sead::Vector3f> mAnimGrabPos_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PullOut, mAnimGrabPos_s, 0x18);
        BOTW_CHECK_OFFSET(PullOut, mTargetActor_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(PullOut, 0x20);

} // namespace uking::action
