// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianMiniBeamMove : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x34]{};
    gptr<const be<f32>> mReboundDeccel_s{};
    u8 mHandle48[0x8]{};
    u8 mHandle50[0x8]{};
    be<u32> mState58{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniBeamMove, mReboundDeccel_s, 0x44);
        BOTW_CHECK_OFFSET(GuardianMiniBeamMove, mHandle48, 0x48);
        BOTW_CHECK_OFFSET(GuardianMiniBeamMove, mHandle50, 0x50);
        BOTW_CHECK_OFFSET(GuardianMiniBeamMove, mState58, 0x58);
    }
};
BOTW_CHECK_SIZE(GuardianMiniBeamMove, 0x5c);

} // namespace uking::action
