// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossLswordPreWarp : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x38]{};
    sead::SafeString mSleepPartsName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossLswordPreWarp, mSleepPartsName_s, 0x48);
    }
};
BOTW_CHECK_SIZE(SiteBossLswordPreWarp, 0x50);

} // namespace uking::action
