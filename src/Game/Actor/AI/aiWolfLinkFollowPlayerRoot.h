// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WolfLinkFollowPlayerRoot : public ksys::act::ai::Ai {
  public:
    static WolfLinkFollowPlayerRoot* construct(WolfLinkFollowPlayerRoot* self, const InitArg* arg);
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x5c]{};
    gptr<const be<f32>> mLateralDistance_s{};
    gptr<const be<f32>> mAnteriorDistanceStop_s{};
    gptr<const be<f32>> mAnteriorDistanceRun_s{};
    gptr<const be<f32>> mAnteriorDistanceSprint_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WolfLinkFollowPlayerRoot, mLateralDistance_s, 0x7c);
        BOTW_CHECK_OFFSET(WolfLinkFollowPlayerRoot, mAnteriorDistanceStop_s, 0x80);
        BOTW_CHECK_OFFSET(WolfLinkFollowPlayerRoot, mAnteriorDistanceRun_s, 0x84);
        BOTW_CHECK_OFFSET(WolfLinkFollowPlayerRoot, mAnteriorDistanceSprint_s, 0x88);
    }
};
BOTW_CHECK_SIZE(WolfLinkFollowPlayerRoot, 0x8c);

} // namespace uking::ai
