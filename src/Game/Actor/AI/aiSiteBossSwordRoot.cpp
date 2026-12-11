#include "Game/Actor/AI/aiSiteBossSwordRoot.h"
#include "Game/Actor/AI/aiGuest.h"

#include <cstring>

namespace uking::ai {

namespace {

struct SiteBossSwordActorView {
    BOTW_PAD(0x0, 0xedc);
    be<s32> mSwordMode;
    BOTW_PAD(0xee0, 0xa9);
    u8 mSwordFlag;
    BOTW_PAD(0xf8a, 0x98e);
    u8 mSub1918[0x4];
};
BOTW_CHECK_OFFSET(SiteBossSwordActorView, mSwordMode, 0xedc);
BOTW_CHECK_OFFSET(SiteBossSwordActorView, mSwordFlag, 0xf89);
BOTW_CHECK_OFFSET(SiteBossSwordActorView, mSub1918, 0x1918);

u8 readRawBool(const be<bool>* ptr) {
    u8 v = 0u;
    std::memcpy(&v, ptr, sizeof(v));
    return v;
}

} // namespace

bool SiteBossSwordRoot::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x028c5430u, this, heap))
        return false;

    using SiteBossType = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x1015b100u>;
    auto* boss =
        reinterpret_cast<SiteBossSwordActorView*>(dynamicCast<SiteBossType>(rawPtr(mActor), 0xe8u));
    if (boss != nullptr) {
        if (botw::abi::call<s32>(0x03394870u, rawPtr(mActor), 0xd459613au) != 0) {
            boss->mSwordMode = 10;
            boss->mSwordFlag = 0u;
        } else {
            const s32 mode = (readRawBool(mField44) != 0u) ? 2 : 6;
            boss->mSwordMode = mode;
            boss->mSwordFlag = (static_cast<u32>(mode - 4) < 4u) ? 1u : 0u;
        }

        const gptr<const be<s32>> param = mField24;
        const s32 mult = botw::abi::call<s32>(0x024865a8u);
        const s32 total = static_cast<s32>(*param) * mult + 24;
        const s32 scaled = static_cast<s32>(static_cast<f32>(total) * 0.8f);
        botw::abi::call<void>(0x02b57a7cu, boss->mSub1918, 2, total, scaled);
    }
    return true;
}

void SiteBossSwordRoot::leave_() { botw::abi::call<void>(0x028c63c0u, this); }

bool SiteBossSwordRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db98u, 0x1048db9cu, 0x1015b0b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dae0u, 0x1048dae4u, 0x1015b0a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015b090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015b080u>>(type);
}

void SiteBossSwordRoot::loadParams_() { botw::abi::call<void>(0x028c65a8u, this); }

BOTW_EXPORT(0x028e327c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028c5388u>);
BOTW_EXPORT(0x028e32d0, &SiteBossSwordRoot::init_);
BOTW_EXPORT(0x028e3724, &SiteBossSwordRoot::leave_);
BOTW_EXPORT(0x028e398c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028e39c8, &aiPostLeave);
BOTW_EXPORT(0x028e39dc, &SiteBossSwordRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028e3728, &SiteBossSwordRoot::loadParams_);

} // namespace uking::ai
