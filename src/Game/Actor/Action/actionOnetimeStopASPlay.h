// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OnetimeStopASPlay : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool isFinished() const;
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x8);
    gptr<const be<bool>> mIsIgnoreSame_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OnetimeStopASPlay, mIsIgnoreSame_s, 0x18);
        BOTW_CHECK_OFFSET(OnetimeStopASPlay, mASName_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(OnetimeStopASPlay, 0x24);

} // namespace uking::action
