// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkASTrgForceDirAerialTurn : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x28);
    gptr<const be<s32>> mDir_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForkASTrgForceDirAerialTurn, mDir_s, 0x38); }
};
BOTW_CHECK_SIZE(ForkASTrgForceDirAerialTurn, 0x3c);

} // namespace uking::action
