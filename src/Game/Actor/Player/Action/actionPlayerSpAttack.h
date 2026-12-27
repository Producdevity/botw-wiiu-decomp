// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerSpAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool isChangeable() const;
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<const be<f32>> mSwordSearchFrame_s{};
    gptr<const be<f32>> mSwordSearchAngle_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerSpAttack, mSwordSearchFrame_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerSpAttack, mSwordSearchAngle_s, 0x18);
    }
};
BOTW_CHECK_SIZE(PlayerSpAttack, 0x1c);

} // namespace uking::action
