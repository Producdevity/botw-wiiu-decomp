// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OnEnterSwapDropTableActor : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x50);
    gptr<const be<s32>> mDieType_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(OnEnterSwapDropTableActor, mDieType_s, 0x60); }
};
BOTW_CHECK_SIZE(OnEnterSwapDropTableActor, 0x64);

} // namespace uking::action
