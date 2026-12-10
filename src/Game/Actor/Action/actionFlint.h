// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Flint : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mRadius_s{};
    gptr<const be<f32>> mLife_s{};
    gptr<const be<bool>> mSetDelete_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Flint, mRadius_s, 0x10);
        BOTW_CHECK_OFFSET(Flint, mLife_s, 0x14);
        BOTW_CHECK_OFFSET(Flint, mSetDelete_s, 0x18);
    }
};
BOTW_CHECK_SIZE(Flint, 0x1c);

} // namespace uking::action
