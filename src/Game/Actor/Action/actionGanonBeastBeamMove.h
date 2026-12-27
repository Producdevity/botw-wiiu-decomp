// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GanonBeastBeamMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x1cc]{};
    gptr<const be<s32>> mRestDistTime_s{};
    gptr<const be<s32>> mRestDistTimeAdd_s{};
    gptr<const be<s32>> mRestNumMax_s{};
    gptr<const be<f32>> mRestDistLimit_s{};
    gptr<const be<f32>> mRestDistMinLimit_s{};
    gptr<const be<f32>> mRestDistInterval_s{};
    sead::SafeString mRestActor_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonBeastBeamMove, mRestDistTime_s, 0x1dc);
        BOTW_CHECK_OFFSET(GanonBeastBeamMove, mRestDistTimeAdd_s, 0x1e0);
        BOTW_CHECK_OFFSET(GanonBeastBeamMove, mRestNumMax_s, 0x1e4);
        BOTW_CHECK_OFFSET(GanonBeastBeamMove, mRestDistLimit_s, 0x1e8);
        BOTW_CHECK_OFFSET(GanonBeastBeamMove, mRestDistMinLimit_s, 0x1ec);
        BOTW_CHECK_OFFSET(GanonBeastBeamMove, mRestDistInterval_s, 0x1f0);
        BOTW_CHECK_OFFSET(GanonBeastBeamMove, mRestActor_s, 0x1f4);
    }
};
BOTW_CHECK_SIZE(GanonBeastBeamMove, 0x1fc);

} // namespace uking::action
