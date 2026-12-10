// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OnetimeMoveASPlay : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<bool>> mIsChangable_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(OnetimeMoveASPlay, mIsChangable_s, 0x24); }
};
BOTW_CHECK_SIZE(OnetimeMoveASPlay, 0x28);

} // namespace uking::action
