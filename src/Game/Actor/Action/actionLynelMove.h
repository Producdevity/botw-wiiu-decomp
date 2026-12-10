// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LynelMove : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x34);
    u8 mMoveHelper[0x04]{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(LynelMove, mMoveHelper, 0x44); }
};
BOTW_CHECK_SIZE(LynelMove, 0x48);

} // namespace uking::action
