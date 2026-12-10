// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SandwormJumpTackle : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4c]{};
    gptr<const be<f32>> mPosReduceRate_s{};
    gptr<const be<f32>> mGravityScale_s{};
    sead::SafeString mAtkColName_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mPosReduceRate_s, 0x5c);
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mGravityScale_s, 0x60);
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mAtkColName_s, 0x64);
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mTargetActor_d, 0x6c);
    }
};
BOTW_CHECK_SIZE(SandwormJumpTackle, 0x70);

} // namespace uking::action
