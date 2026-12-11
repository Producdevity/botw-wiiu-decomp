// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseSwimToTargetActor : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(HorseSwimToTargetActor, mTargetActor_d, 0x10); }
};
BOTW_CHECK_SIZE(HorseSwimToTargetActor, 0x14);

} // namespace uking::action
