// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimalLegTurnAutoSpeed : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x24);
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AnimalLegTurnAutoSpeed, mTargetPos_d, 0x34); }
};
BOTW_CHECK_SIZE(AnimalLegTurnAutoSpeed, 0x38);

} // namespace uking::action
