// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaitOnObj : public ksys::act::ai::Action {
  public:
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x8c);
    gptr<const be<s32>> mTime_s{};
    gptr<const be<s32>> mTimeRand_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaitOnObj, mTime_s, 0x9c);
        BOTW_CHECK_OFFSET(WaitOnObj, mTimeRand_s, 0xa0);
        BOTW_CHECK_OFFSET(WaitOnObj, mASName_s, 0xa4);
    }
};
BOTW_CHECK_SIZE(WaitOnObj, 0xac);

} // namespace uking::action
