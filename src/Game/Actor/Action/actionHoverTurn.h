// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HoverTurn : public ksys::act::ai::Action {
  public:
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x50);
    gptr<const be<bool>> mIsIgnoreSameAS_s{};
    sead::SafeString mASKeyName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HoverTurn, mIsIgnoreSameAS_s, 0x60);
        BOTW_CHECK_OFFSET(HoverTurn, mASKeyName_s, 0x64);
    }
};
BOTW_CHECK_SIZE(HoverTurn, 0x6c);

} // namespace uking::action
