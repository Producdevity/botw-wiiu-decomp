// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnmTimingBackWalk : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x80);
    gptr<const be<f32>> mAngReduceRatio_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnmTimingBackWalk, mAngReduceRatio_s, 0x90);
        BOTW_CHECK_OFFSET(AnmTimingBackWalk, mPosReduceRatio_s, 0x94);
    }
};
BOTW_CHECK_SIZE(AnmTimingBackWalk, 0x98);

} // namespace uking::action
