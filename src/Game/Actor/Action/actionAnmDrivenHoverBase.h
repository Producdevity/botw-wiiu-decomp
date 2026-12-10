// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnmDrivenHoverBase : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mMoveYLimit_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    sead::SafeString mASName_s{};
    gptr<be<f32>> mBaseHeight_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnmDrivenHoverBase, mMoveYLimit_s, 0x10);
        BOTW_CHECK_OFFSET(AnmDrivenHoverBase, mPosReduceRatio_s, 0x14);
        BOTW_CHECK_OFFSET(AnmDrivenHoverBase, mASName_s, 0x18);
        BOTW_CHECK_OFFSET(AnmDrivenHoverBase, mBaseHeight_d, 0x20);
    }
};
BOTW_CHECK_SIZE(AnmDrivenHoverBase, 0x24);

} // namespace uking::action
