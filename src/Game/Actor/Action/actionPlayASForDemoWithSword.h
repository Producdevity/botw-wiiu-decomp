// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayASForDemoWithSword : public ksys::act::ai::Action {
  public:
    void loadParams_();
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x68);
    gptr<be<bool>> mIsHold_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayASForDemoWithSword, mIsHold_d, 0x78); }
};
BOTW_CHECK_SIZE(PlayASForDemoWithSword, 0x7c);

} // namespace uking::action
