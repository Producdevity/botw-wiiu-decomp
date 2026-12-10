// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SetDispHeartGauge : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<bool>> mIsDisplay_d{};
    gptr<be<bool>> mIsDisplayEx_d{};
    gptr<be<bool>> mIsGetDemo_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetDispHeartGauge, mIsDisplay_d, 0x10);
        BOTW_CHECK_OFFSET(SetDispHeartGauge, mIsDisplayEx_d, 0x14);
        BOTW_CHECK_OFFSET(SetDispHeartGauge, mIsGetDemo_d, 0x18);
    }
};
BOTW_CHECK_SIZE(SetDispHeartGauge, 0x1c);

} // namespace uking::action
