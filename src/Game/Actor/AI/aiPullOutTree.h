// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PullOutTree : public ksys::act::ai::Ai {
  public:
    static PullOutTree* construct(PullOutTree* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct ActorLinkSlot {
        u8 mData[0x1c]{};
        u8 mFlag{};
        u8 mPad[3]{};
        be<u32> mVtable{};
    };
    BOTW_CHECK_SIZE(ActorLinkSlot, 0x24);

    gptr<const be<f32>> mTurnAng_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    u8 mField28[0x20]{};
    ActorLinkSlot mTreeLink{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PullOutTree, mTurnAng_s, 0x20);
        BOTW_CHECK_OFFSET(PullOutTree, mTargetActor_d, 0x24);
        BOTW_CHECK_OFFSET(PullOutTree, mTreeLink, 0x48);
    }
};
BOTW_CHECK_SIZE(PullOutTree, 0x6c);

} // namespace uking::ai
