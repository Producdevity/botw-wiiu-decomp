// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossSpearBlownOff : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xe0]{};
    gptr<const be<s32>> mDownTimeAtLater_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSpearBlownOff, mDownTimeAtLater_s, 0xf0);
    }
};
BOTW_CHECK_SIZE(SiteBossSpearBlownOff, 0xf4);

} // namespace uking::action
