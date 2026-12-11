// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventSetCharaMainLightScale : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<f32>> mRscale_d{};
    gptr<be<f32>> mGscale_d{};
    gptr<be<f32>> mBscale_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventSetCharaMainLightScale, mRscale_d, 0x10);
        BOTW_CHECK_OFFSET(EventSetCharaMainLightScale, mGscale_d, 0x14);
        BOTW_CHECK_OFFSET(EventSetCharaMainLightScale, mBscale_d, 0x18);
    }
};
BOTW_CHECK_SIZE(EventSetCharaMainLightScale, 0x1c);

} // namespace uking::action
