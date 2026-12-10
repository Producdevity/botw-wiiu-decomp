// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class InvisibleKorokWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mSpeedDecreRate_s{};
    gptr<be<f32>> mDynStopTime_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(InvisibleKorokWait, mSpeedDecreRate_s, 0x10);
        BOTW_CHECK_OFFSET(InvisibleKorokWait, mDynStopTime_d, 0x14);
    }
};
BOTW_CHECK_SIZE(InvisibleKorokWait, 0x18);

} // namespace uking::action
