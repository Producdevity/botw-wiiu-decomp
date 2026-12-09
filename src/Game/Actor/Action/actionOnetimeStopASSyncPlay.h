// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OnetimeStopASSyncPlay : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<s32>> mSyncASSlot_s{};
    gptr<const be<s32>> mSyncASSequenceBank_s{};
    sead::SafeString mSyncASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OnetimeStopASSyncPlay, mSyncASSlot_s, 0x24);
        BOTW_CHECK_OFFSET(OnetimeStopASSyncPlay, mSyncASSequenceBank_s, 0x28);
        BOTW_CHECK_OFFSET(OnetimeStopASSyncPlay, mSyncASName_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(OnetimeStopASSyncPlay, 0x34);

} // namespace uking::action
