// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwimMoveASHoldEvent : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x8c);
    gptr<const be<f32>> mPosReduceRatio_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwimMoveASHoldEvent, mPosReduceRatio_s, 0x9c);
        BOTW_CHECK_OFFSET(SwimMoveASHoldEvent, mASName_s, 0xa0);
    }
};
BOTW_CHECK_SIZE(SwimMoveASHoldEvent, 0xa8);

} // namespace uking::action
