// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ReflectableThrown : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFailed() const;

  protected:
    gptr<const be<bool>> mIsReflectByGuard_s{};
    gptr<const be<bool>> mIsReflectByArrow_s{};
    sead::SafeString mHitColName_s{};
    gptr<const be<f32>> mRefSpeedRatioByJustGuard_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ReflectableThrown, mIsReflectByGuard_s, 0x20);
        BOTW_CHECK_OFFSET(ReflectableThrown, mIsReflectByArrow_s, 0x24);
        BOTW_CHECK_OFFSET(ReflectableThrown, mHitColName_s, 0x28);
        BOTW_CHECK_OFFSET(ReflectableThrown, mRefSpeedRatioByJustGuard_s, 0x30);
    }
};
BOTW_CHECK_SIZE(ReflectableThrown, 0x34);

} // namespace uking::ai
