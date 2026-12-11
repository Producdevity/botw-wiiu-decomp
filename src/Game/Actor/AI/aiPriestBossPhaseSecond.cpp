// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossPhaseSecond.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct PoolNode {
    gptr<PoolNode> next;
    be<f32> weight;
    be<f32> score;
    be<u32> flags;
};
BOTW_CHECK_SIZE(PoolNode, 0x10);

struct PoolEntry {
    be<s32> id;
    be<f32> weight;
    be<f32> score;
    be<u32> flags;
};
BOTW_CHECK_SIZE(PoolEntry, 0x10);

} // namespace

bool PriestBossPhaseSecond::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x02834c04u, this, heap) == 0u)
        return false;

    auto* buf = botw::abi::call<PoolNode*>(0x0308e60cu, 80u, heap, 4u, 0x10142280u);
    if (buf != nullptr) {
        mPoolFreeHead = buf;
        for (u32 i = 0; i < 3u; ++i)
            buf[i].next = &buf[i + 1];
        buf[3].next = nullptr;
        mPoolBuf = buf;
        botw::abi::call<void>(0x0308ea24u, &mPoolCount, 4u, &buf[4]);
    }

    for (s32 id = 1; id < 5; ++id) {
        if (static_cast<s32>(mPoolCount) >= static_cast<s32>(mPoolCapacity))
            continue;
        auto* node = reinterpret_cast<PoolNode*>(rawPtr(mPoolFreeHead));
        if (node != nullptr)
            mPoolFreeHead = rawPtr(node->next);
        if (static_cast<s32>(mPoolCount) < static_cast<s32>(mPoolCapacity)) {
            rawPtr(mPoolArray)[static_cast<s32>(mPoolCount)] = node;
            mPoolCount = static_cast<s32>(mPoolCount) + 1;
        }
        if (node != nullptr) {
            auto* entry = reinterpret_cast<PoolEntry*>(node);
            entry->weight = 0.25f;
            entry->score = 0.0f;
            entry->id = id;
            entry->flags = 0u;
        }
    }

    void* sub1 = botw::abi::call<void*>(0x0282feb4u, this);
    botw::abi::call<void>(0x02b4cf14u, mSub4ec, sub1);
    void* sub2 = botw::abi::call<void*>(0x0282feb4u, this);
    botw::abi::call<void>(0x02b4cf14u, mSub6fc, sub2);
    return true;
}

void PriestBossPhaseSecond::loadParams_() {
    botw::abi::call<void>(0x028354c8u, this); // uking::ai::PriestBossPhase::loadParams_
    getStaticParam(&mModeChangeLife_s, "ModeChangeLife");
    getStaticParam(&mSimAtkMax_s, "SimAtkMax");
    getStaticParam(&mBowEquipMax_s, "BowEquipMax");
    getStaticParam(&mSyncAtkMax_s, "SyncAtkMax");
    getStaticParam(&mModeChangeBlockTime_s, "ModeChangeBlockTime");
    getStaticParam(&mRespawnSpan_s, "RespawnSpan");
    getStaticParam(&mRespawnBaseSpace_s, "RespawnBaseSpace");
    getStaticParam(&mRespawnBaseMoveTime_s, "RespawnBaseMoveTime");
    getStaticParam(&mRespawnBaseInterval_s, "RespawnBaseInterval");
    getStaticParam(&mCircleFormRange_s, "CircleFormRange");
    getStaticParam(&mCircleFormRushWait_s, "CircleFormRushWait");
    getStaticParam(&mCircleFormRushInterval_s, "CircleFormRushInterval");
    getStaticParam(&mCircleFormShootWait_s, "CircleFormShootWait");
    getStaticParam(&mCircleFormShootInterval_s, "CircleFormShootInterval");
    getStaticParam(&mLineFormDistFromPlayer_s, "LineFormDistFromPlayer");
    getStaticParam(&mLineFormSpace_s, "LineFormSpace");
    getStaticParam(&mLineFormRushWait_s, "LineFormRushWait");
    getStaticParam(&mLineFormRushInterval_s, "LineFormRushInterval");
    getStaticParam(&mLineFormFallWait_s, "LineFormFallWait");
    getStaticParam(&mLineFormFallInterval_s, "LineFormFallInterval");
    getMapUnitParam(&mPriestBossStartPhase_m, "PriestBossStartPhase");
}

BOTW_EXPORT(0x02839168, &PriestBossPhaseSecond::init_);
BOTW_EXPORT(0x0283a558, &PriestBossPhaseSecond::loadParams_);

BOTW_EXPORT(0x0283ab18, &aiHandlePendingChildChange);

} // namespace uking::ai
