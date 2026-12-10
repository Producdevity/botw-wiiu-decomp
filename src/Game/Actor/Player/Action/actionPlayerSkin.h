// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerSkin : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool isChangeable() const;
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<const be<f32>> mWaitTime_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerSkin, mWaitTime_s, 0x14); }
};
BOTW_CHECK_SIZE(PlayerSkin, 0x18);

} // namespace uking::action
