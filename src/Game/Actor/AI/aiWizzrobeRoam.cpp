// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWizzrobeRoam.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct SafeStringView {
    gptr<const char> cstr{};
    be<u32> vtable{};
};
BOTW_CHECK_SIZE(SafeStringView, 0x08);

} // namespace

bool WizzrobeRoam::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e30cu, 0x1048e308u, 0x10174508u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101744f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101744e8u>>(type);
}

bool WizzrobeRoam::init_(sead::Heap* heap) { return true; }

void WizzrobeRoam::calc_() {
    void* child = vcallSelf<void*, 0xd4u>(this);
    if (virtualCall<u32>(child, 0x0cu, 4) == 0 && virtualCall<u32>(child, 0x0cu, 3) == 0)
        return;

    botw::GuestLocal<SafeStringView> childName;
    childName->vtable = 0x10263910u;
    childName->cstr = rodataStr<0x10174584u>("Move");
    if (botw::abi::call<u32>(0x037b82e8u, this, childName.ptr()) == 0) {
        mHeightLevel = botw::abi::call<s32>(0x02986da8u, this);
        botw::abi::call<void>(0x02986e20u, this);
        botw::abi::call<void>(0x029875f0u, this);
        return;
    }

    if (static_cast<s32>(mMoveCount) < static_cast<s32>(mMoveCountLimit)) {
        botw::abi::call<void>(0x029875f0u, this);
        return;
    }

    void* rng = rawPtr(botw::global_at<gptr<void>, 0x1046c948u>());
    const u32 randBits = botw::abi::call<u32>(0x030c499cu, rng);
    const s32 roll = static_cast<s32>((static_cast<u64>(randBits) * 100ull) >> 32);
    if (static_cast<s32>(*rawPtr(mChangeHeightPer_s)) > roll) {
        botw::abi::call<void>(0x0298778cu, this);
    } else {
        botw::abi::call<void>(0x02986e20u, this);
        botw::abi::call<void>(0x029875f0u, this);
    }
}

void WizzrobeRoam::leave_() {}

void WizzrobeRoam::loadParams_() {
    getStaticParam(&mMoveCountMin_s, "MoveCountMin");
    getStaticParam(&mMoveCountMax_s, "MoveCountMax");
    getStaticParam(&mChangeHeightPer_s, "ChangeHeightPer");
    getStaticParam(&mMexHeightLevel_s, "MexHeightLevel");
    getStaticParam(&mTerritoryRadius_s, "TerritoryRadius");
    getStaticParam(&mTerritoryRadiusRnd_s, "TerritoryRadiusRnd");
    getStaticParam(&mRetryLength_s, "RetryLength");
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getDynamicParam(&mCentralPos_d, "CentralPos");
    getAITreeVariable(&mWizzrobeMagicWeatherUnit_a, "WizzrobeMagicWeatherUnit");
}

BOTW_EXPORT(0x02988058, &WizzrobeRoam::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02986d4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02986da0, &WizzrobeRoam::init_);
BOTW_EXPORT(0x029878c8, &WizzrobeRoam::calc_);
BOTW_EXPORT(0x02987a20, &WizzrobeRoam::leave_);
BOTW_EXPORT(0x02987a24, &WizzrobeRoam::loadParams_);

} // namespace uking::ai
