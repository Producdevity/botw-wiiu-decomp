// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalRangeKeepMove.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool AnimalRangeKeepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b2e0u, 0x1048b2dcu, 0x100ca628u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ca618u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ca608u>>(type);
}

bool AnimalRangeKeepMove::init_(sead::Heap* heap) { return true; }

void AnimalRangeKeepMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const s32 maxVal = static_cast<s32>(*rawPtr(mBattleEndTimerMax_s));
    const s32 minVal = static_cast<s32>(*rawPtr(mBattleEndTimerMin_s));
    const s32 lo = (minVal < maxVal) ? minVal : maxVal;
    const s32 hi = (maxVal > minVal) ? maxVal : minVal;
    mTimerMin = lo;
    mTimerMax = hi;

    s32 chosen = lo;
    if (lo != hi) {
        void* rng = rawPtr(botw::global_at<gptr<void>, 0x1046c948u>());
        const u32 range = static_cast<u32>(hi - lo);
        const u32 randBits = botw::abi::call<u32>(0x030c499cu, rng);
        chosen = static_cast<s32>(static_cast<u32>(lo) +
                                  static_cast<u32>((static_cast<u64>(randBits) * range) >> 32));
    }
    mBattleEndTimer = static_cast<f32>(chosen);

    const auto* pos = botw::abi::call<const sead::Vector3f*>(0x0294e940u, rawPtr(mActor));
    mStartPos.x = pos->x;
    mStartPos.y = pos->y;
    mStartPos.z = pos->z;

    if (botw::abi::call<u32>(0x030e9a80u, this, 0) != 0) {
        botw::abi::call<void>(0x024d7378u, this);
        return;
    }

    if (botw::abi::call<u32>(0x024d74e4u, this) != 0) {
        botw::abi::call<void>(0x024d7524u, this);
    } else if (botw::abi::call<f32>(0x024d7420u, this) <
               static_cast<f32>(*rawPtr(mLeaveEndDist_s))) {
        botw::abi::call<void>(0x024d7378u, this);
    } else {
        botw::abi::call<void>(0x024d75ccu, this);
    }
}

void AnimalRangeKeepMove::leave_() {}

void AnimalRangeKeepMove::loadParams_() {
    getStaticParam(&mBattleEndTimerMin_s, "BattleEndTimerMin");
    getStaticParam(&mBattleEndTimerMax_s, "BattleEndTimerMax");
    getStaticParam(&mCloseStartDist_s, "CloseStartDist");
    getStaticParam(&mCloseEndDist_s, "CloseEndDist");
    getStaticParam(&mLeaveStartDist_s, "LeaveStartDist");
    getStaticParam(&mLeaveEndDist_s, "LeaveEndDist");
    getStaticParam(&mBattleEndDist_s, "BattleEndDist");
}

BOTW_EXPORT(0x024d8374, &AnimalRangeKeepMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024d731c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024d7370, &AnimalRangeKeepMove::init_);
BOTW_EXPORT(0x024d7674, &AnimalRangeKeepMove::enter_);
BOTW_EXPORT(0x024d7eb0, &AnimalRangeKeepMove::leave_);
BOTW_EXPORT(0x024d7eb4, &AnimalRangeKeepMove::loadParams_);

} // namespace uking::ai
