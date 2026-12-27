// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class OnCliffSurfaceSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<bool>> mOnCliff_m{};
    gptr<be<bool>> mIsCliffFreeze_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OnCliffSurfaceSelect, mOnCliff_m, 0x20);
        BOTW_CHECK_OFFSET(OnCliffSurfaceSelect, mIsCliffFreeze_a, 0x24);
    }
};
BOTW_CHECK_SIZE(OnCliffSurfaceSelect, 0x28);

} // namespace uking::ai
