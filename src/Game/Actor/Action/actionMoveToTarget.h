// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MoveToTarget : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x14);
    gptr<const be<f32>> mRailMoveSpeed_m{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(MoveToTarget, mRailMoveSpeed_m, 0x24); }
};
BOTW_CHECK_SIZE(MoveToTarget, 0x28);

} // namespace uking::action
