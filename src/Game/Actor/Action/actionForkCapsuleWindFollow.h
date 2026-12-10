// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkCapsuleWindFollow : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mRadius_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mLength_s{};
    gptr<const sead::Vector3f> mDir_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkCapsuleWindFollow, mRadius_s, 0x10);
        BOTW_CHECK_OFFSET(ForkCapsuleWindFollow, mSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(ForkCapsuleWindFollow, mLength_s, 0x18);
        BOTW_CHECK_OFFSET(ForkCapsuleWindFollow, mDir_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(ForkCapsuleWindFollow, 0x20);

} // namespace uking::action
