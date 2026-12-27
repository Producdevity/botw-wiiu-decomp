// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SandwormNoticeSound : public ksys::act::ai::Ai {
  public:
    static SandwormNoticeSound* construct(SandwormNoticeSound* self, const InitArg* arg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mRetryDist_s{};
    gptr<const be<f32>> mTargetActorLockOnDist_s{};
    gptr<const be<f32>> mTargetPosLockOnDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormNoticeSound, mRetryDist_s, 0x20);
        BOTW_CHECK_OFFSET(SandwormNoticeSound, mTargetActorLockOnDist_s, 0x24);
        BOTW_CHECK_OFFSET(SandwormNoticeSound, mTargetPosLockOnDist_s, 0x28);
        BOTW_CHECK_OFFSET(SandwormNoticeSound, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(SandwormNoticeSound, mTargetActor_d, 0x30);
    }
};
BOTW_CHECK_SIZE(SandwormNoticeSound, 0x34);

} // namespace uking::ai
