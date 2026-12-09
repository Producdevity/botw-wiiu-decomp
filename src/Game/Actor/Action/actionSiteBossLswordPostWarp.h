// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossLswordPostWarp : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x6c]{};
    sead::SafeString mCancelSleepPartsName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossLswordPostWarp, mCancelSleepPartsName_s, 0x7c);
    }
};
BOTW_CHECK_SIZE(SiteBossLswordPostWarp, 0x84);

} // namespace uking::action
