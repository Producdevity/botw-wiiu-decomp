// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerBeamMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x64);
    be<u32> mBeamHandleHi{};
    be<u32> mBeamHandleLo{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerBeamMove, mBeamHandleHi, 0x74);
        BOTW_CHECK_OFFSET(PlayerBeamMove, mBeamHandleLo, 0x78);
    }
};
BOTW_CHECK_SIZE(PlayerBeamMove, 0x7c);

} // namespace uking::action
