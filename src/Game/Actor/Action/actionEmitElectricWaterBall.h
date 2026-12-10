// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EmitElectricWaterBall : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mActorName_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EmitElectricWaterBall, mActorName_s, 0x10); }
};
BOTW_CHECK_SIZE(EmitElectricWaterBall, 0x18);

} // namespace uking::action
