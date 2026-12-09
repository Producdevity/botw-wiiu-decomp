// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GroundAngleSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<f32>> mSlopeAngle_s{};
    gptr<const be<bool>> mIsCheckEveryFrame_s{};
    gptr<const be<bool>> mIsCheckActorMtx_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GroundAngleSelect, mSlopeAngle_s, 0x20);
        BOTW_CHECK_OFFSET(GroundAngleSelect, mIsCheckEveryFrame_s, 0x24);
        BOTW_CHECK_OFFSET(GroundAngleSelect, mIsCheckActorMtx_s, 0x28);
    }
};
BOTW_CHECK_SIZE(GroundAngleSelect, 0x2c);

} // namespace uking::ai
