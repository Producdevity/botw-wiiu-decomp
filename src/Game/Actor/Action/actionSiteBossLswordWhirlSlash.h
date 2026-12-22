// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossLswordWhirlSlash : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void loadParams_();

  protected:
    u8 mStatePad[0x104]{};
    gptr<const be<f32>> mEmitChangeDist_s{};
    gptr<const be<f32>> mCircleEmitOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossLswordWhirlSlash, mEmitChangeDist_s, 0x114);
        BOTW_CHECK_OFFSET(SiteBossLswordWhirlSlash, mCircleEmitOffset_s, 0x118);
    }
};
BOTW_CHECK_SIZE(SiteBossLswordWhirlSlash, 0x11c);

} // namespace uking::action
