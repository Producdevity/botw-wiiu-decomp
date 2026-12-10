// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SpinFlyAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x8c);
    gptr<const be<f32>> mRotSpeed_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SpinFlyAttack, mRotSpeed_s, 0x9c); }
};
BOTW_CHECK_SIZE(SpinFlyAttack, 0xa0);

} // namespace uking::action
