// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LandTeleport : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x38]{};
    gptr<const be<f32>> mDistXZ_s{};
    gptr<const be<f32>> mDistY_s{};
    gptr<const be<f32>> mSearchClosestPointRadius_s{};
    gptr<const be<bool>> mIsNormalizeAxisY_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LandTeleport, mDistXZ_s, 0x48);
        BOTW_CHECK_OFFSET(LandTeleport, mDistY_s, 0x4c);
        BOTW_CHECK_OFFSET(LandTeleport, mSearchClosestPointRadius_s, 0x50);
        BOTW_CHECK_OFFSET(LandTeleport, mIsNormalizeAxisY_s, 0x54);
    }
};
BOTW_CHECK_SIZE(LandTeleport, 0x58);

} // namespace uking::action
