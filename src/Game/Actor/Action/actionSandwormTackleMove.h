// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SandwormTackleMove : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFailed() const;
    void loadParams_();
    void calc_();

  protected:
    u8 mStatePad[0x6c]{};
    gptr<const be<f32>> mTargetSandOffset_s{};
    gptr<const be<f32>> mSandOffsetSpeed_s{};
    gptr<const be<f32>> mEatRadius_s{};
    sead::SafeString mEatNode_s{};
    gptr<const sead::Vector3f> mEatOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormTackleMove, mTargetSandOffset_s, 0x7c);
        BOTW_CHECK_OFFSET(SandwormTackleMove, mSandOffsetSpeed_s, 0x80);
        BOTW_CHECK_OFFSET(SandwormTackleMove, mEatRadius_s, 0x84);
        BOTW_CHECK_OFFSET(SandwormTackleMove, mEatNode_s, 0x88);
        BOTW_CHECK_OFFSET(SandwormTackleMove, mEatOffset_s, 0x90);
    }
};
BOTW_CHECK_SIZE(SandwormTackleMove, 0x94);

} // namespace uking::action
