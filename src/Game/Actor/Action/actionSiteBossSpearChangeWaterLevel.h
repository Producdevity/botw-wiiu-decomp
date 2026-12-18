// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossSpearChangeWaterLevel : public ksys::act::ai::Action {
  public:
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsSignalOn_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSpearChangeWaterLevel, mIsSignalOn_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossSpearChangeWaterLevel, mASName_s, 0x14);
    }
};
BOTW_CHECK_SIZE(SiteBossSpearChangeWaterLevel, 0x1c);

} // namespace uking::action
