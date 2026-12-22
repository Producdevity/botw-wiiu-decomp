// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class BeeSwarmNormal : public ksys::act::ai::Ai {
  public:
    static BeeSwarmNormal* construct(BeeSwarmNormal* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    bool handleMessage_(const ksys::Message& msg);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mEnemyNormalPad[0x284]{};
    gptr<ksys::act::Actor> mSwarm{};
    u8 mMessageHandler[0x1c]{};
    u8 mIsActive{};
    u8 mPad2c5[0x7]{};
    u8 mEffectParam[0x24]{};
    sead::Vector3f mReceivedPos{};
    u8 mPad2fc[0x4]{};
    sead::Vector3f mInitPos{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BeeSwarmNormal, mSwarm, 0x2a4);
        BOTW_CHECK_OFFSET(BeeSwarmNormal, mMessageHandler, 0x2a8);
        BOTW_CHECK_OFFSET(BeeSwarmNormal, mIsActive, 0x2c4);
        BOTW_CHECK_OFFSET(BeeSwarmNormal, mEffectParam, 0x2cc);
        BOTW_CHECK_OFFSET(BeeSwarmNormal, mReceivedPos, 0x2f0);
        BOTW_CHECK_OFFSET(BeeSwarmNormal, mInitPos, 0x300);
    }
};

} // namespace uking::ai
