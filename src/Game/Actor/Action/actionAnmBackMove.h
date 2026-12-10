// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnmBackMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mRotReduceRatio_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnmBackMove, mPosReduceRatio_s, 0x10);
        BOTW_CHECK_OFFSET(AnmBackMove, mRotReduceRatio_s, 0x14);
        BOTW_CHECK_OFFSET(AnmBackMove, mASName_s, 0x18);
    }
};
BOTW_CHECK_SIZE(AnmBackMove, 0x20);

} // namespace uking::action
