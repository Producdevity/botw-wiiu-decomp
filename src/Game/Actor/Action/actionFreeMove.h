// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FreeMove : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x40]{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mSpeedAddRate_s{};
    gptr<const be<f32>> mAngleSpeed_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    gptr<const be<bool>> mIsIgnoreSameAS_s{};
    gptr<const be<bool>> mAllowPitchRotation_s{};
    sead::SafeString mASKeyName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FreeMove, mSpeed_s, 0x50);
        BOTW_CHECK_OFFSET(FreeMove, mSpeedAddRate_s, 0x54);
        BOTW_CHECK_OFFSET(FreeMove, mAngleSpeed_s, 0x58);
        BOTW_CHECK_OFFSET(FreeMove, mIsChangeable_s, 0x5c);
        BOTW_CHECK_OFFSET(FreeMove, mIsIgnoreSameAS_s, 0x60);
        BOTW_CHECK_OFFSET(FreeMove, mAllowPitchRotation_s, 0x64);
        BOTW_CHECK_OFFSET(FreeMove, mASKeyName_s, 0x68);
    }
};
BOTW_CHECK_SIZE(FreeMove, 0x70);

} // namespace uking::action
