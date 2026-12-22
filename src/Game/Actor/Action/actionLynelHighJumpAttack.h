// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LynelHighJumpAttack : public ksys::act::ai::Action {
  public:
    static void destroy(LynelHighJumpAttack* self, u32 flags);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x58);
    be<f32> mSavedGravity68{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(LynelHighJumpAttack, mSavedGravity68, 0x68); }
};
BOTW_CHECK_SIZE(LynelHighJumpAttack, 0x6c);

} // namespace uking::action
