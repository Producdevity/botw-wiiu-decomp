// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossBowHoldTurn : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x50);
    gptr<const be<f32>> mSpineControlOffsetAngleLR_s{};
    gptr<const be<f32>> mSpineControlOffsetAngleUD_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossBowHoldTurn, mSpineControlOffsetAngleLR_s, 0x60);
        BOTW_CHECK_OFFSET(SiteBossBowHoldTurn, mSpineControlOffsetAngleUD_s, 0x64);
        BOTW_CHECK_OFFSET(SiteBossBowHoldTurn, mASName_s, 0x68);
    }
};
BOTW_CHECK_SIZE(SiteBossBowHoldTurn, 0x70);

} // namespace uking::action
