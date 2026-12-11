// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMoveAroundTarget.h"
#include "Game/Actor/AI/aiGuest.h"
#include "botw/globals.h"

namespace uking::ai {

bool MoveAroundTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ccf0u, 0x1048ccecu, 0x1012a288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012a278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012a268u>>(type);
}

bool MoveAroundTarget::init_(sead::Heap* heap) { return true; }

void MoveAroundTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mVec38[0] = -1.0f;
    mVec38[1] = -1.0f;
    mVec38[2] = -1.0f;

    const f32 startRange = static_cast<f32>(static_cast<f64>(static_cast<f32>(*mStartRange_s)));
    const f32 changeRate =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(*mChangeRangeRate_s)));
    mRange50 = startRange;
    mRange54 = startRange;
    mRangeRate58 = changeRate;

    const s32 base = static_cast<s32>(*mTurnTimeBase_s);
    const s32 sum = static_cast<s32>(static_cast<u32>(base) +
                                     static_cast<u32>(static_cast<s32>(*mTurnTimeRand_s)));
    const s32 lo = (base < sum) ? base : sum;
    const s32 hi = (sum > base) ? sum : base;
    mTurnMin60 = lo;
    mTurnMax64 = hi;

    u32 picked = static_cast<u32>(lo);
    if (lo != hi) {
        const u32 r =
            botw::abi::call<u32>(0x030c499cu, rawPtr(botw::global_at<gptr<void>, 0x1046c948u>()));
        const u32 range = static_cast<u32>(hi) - static_cast<u32>(lo);
        picked = static_cast<u32>((static_cast<u64>(r) * static_cast<u64>(range)) >> 32) +
                 static_cast<u32>(lo);
    }
    mTurnTimer5C = static_cast<f32>(static_cast<s32>(picked));
    botw::abi::call<void>(0x02774bd4u, this);
}

void MoveAroundTarget::leave_() {}

void MoveAroundTarget::loadParams_() {
    getStaticParam(&mTurnTimeBase_s, "TurnTimeBase");
    getStaticParam(&mTurnTimeRand_s, "TurnTimeRand");
    getStaticParam(&mStartRange_s, "StartRange");
    getStaticParam(&mEndRange_s, "EndRange");
    getStaticParam(&mChangeRangeRate_s, "ChangeRangeRate");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02775764, &MoveAroundTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02773ccc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02773d20, &MoveAroundTarget::init_);
BOTW_EXPORT(0x02774c88, &MoveAroundTarget::enter_);
BOTW_EXPORT(0x02774fc4, &MoveAroundTarget::leave_);
BOTW_EXPORT(0x02774fc8, &MoveAroundTarget::loadParams_);

} // namespace uking::ai
