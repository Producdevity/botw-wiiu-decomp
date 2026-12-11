// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ReflectableThrown : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFailed() const;

  protected:
    gptr<const be<bool>> mIsReflectByGuard_s{};
    gptr<const be<bool>> mIsReflectByArrow_s{};
    sead::SafeString mHitColName_s{};
    gptr<const be<f32>> mRefSpeedRatioByJustGuard_s{};
    sead::Vector3f mStartPos{};
    be<f32> mStartSpeed{};
    u8 mSubobject44[0x1c]{};
    be<u8> mFlag60{};
    BOTW_PAD(0x61, 0x03);
    gptr<const void> mSubobjectVtbl{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ReflectableThrown, mIsReflectByGuard_s, 0x20);
        BOTW_CHECK_OFFSET(ReflectableThrown, mIsReflectByArrow_s, 0x24);
        BOTW_CHECK_OFFSET(ReflectableThrown, mHitColName_s, 0x28);
        BOTW_CHECK_OFFSET(ReflectableThrown, mRefSpeedRatioByJustGuard_s, 0x30);
        BOTW_CHECK_OFFSET(ReflectableThrown, mStartPos, 0x34);
        BOTW_CHECK_OFFSET(ReflectableThrown, mStartSpeed, 0x40);
        BOTW_CHECK_OFFSET(ReflectableThrown, mSubobject44, 0x44);
        BOTW_CHECK_OFFSET(ReflectableThrown, mFlag60, 0x60);
        BOTW_CHECK_OFFSET(ReflectableThrown, mSubobjectVtbl, 0x64);
    }
};
BOTW_CHECK_SIZE(ReflectableThrown, 0x68);

} // namespace uking::ai
