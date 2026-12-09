// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ArrowShootMoveWithStickOffset : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xe4]{};
    gptr<const be<f32>> mStickOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ArrowShootMoveWithStickOffset, mStickOffset_s, 0xf4);
    }
};
BOTW_CHECK_SIZE(ArrowShootMoveWithStickOffset, 0xf8);

} // namespace uking::action
