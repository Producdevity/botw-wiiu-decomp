// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalPartRoot.h"
#include <limits>
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool StalPartRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc8cu, 0x1048dc90u, 0x1015eef4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015eee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015eed4u>>(type);
}

bool StalPartRoot::init_(sead::Heap* heap) { return true; }

void StalPartRoot::loadParams_() { getStaticParam(&mInvincibleTime_s, "InvincibleTime"); }

void StalPartRoot::calc_() {
    constexpr actor::RuntimeType kEnemyType{0x104867bcu, 0x104867b8u, 0x1015ef5cu};
    constexpr f32 kEpsilon = std::numeric_limits<f32>::epsilon();
    constexpr s32 kGetChemical = 0x30c;
    constexpr s32 kGetWeakPoints = 0x4fc;
    constexpr s32 kDisableWeakPoint = 0x6c;
    constexpr u32 kWeakPointNum = 12;
    constexpr s32 kChemicalFlags = 0x04;
    constexpr u32 kIsBurning = 2;
    if (!(*mInvincibleTime_s > 0.0f) || !(mInvincibleTimer > kEpsilon))
        return;
    auto* chemical = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, kGetChemical);
    if (auto* enemy = actor::dynamicCast<void, kEnemyType>(detail::ptrOf(mActor))) {
        if (auto* weak_points = detail::vcallAt<void*>(enemy, 0xe8, kGetWeakPoints)) {
            for (u32 i = 0; i < kWeakPointNum; ++i)
                detail::vcallAt<void>(weak_points, 0x0c, kDisableWeakPoint, i);
        }
    }
    if (chemical != nullptr)
        botw::abi::call<void>(0x03195b04u, chemical);
    botw::abi::call<void>(0x037924b4u, &mInvincibleTimer);
    if (!(mInvincibleTimer > kEpsilon)) {
        botw::abi::call<void>(0x028fed24u, this, 0);
    } else if (chemical != nullptr &&
               (detail::readField<u8>(chemical, kChemicalFlags) & kIsBurning) != 0u) {
        botw::abi::call<void>(0x02b17404u, chemical);
    }
}

BOTW_EXPORT(0x028ff5d4, &StalPartRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028fec94, &StalPartRoot::init_);
BOTW_EXPORT(0x028ff250, &StalPartRoot::loadParams_);
BOTW_EXPORT(0x028ff058, &StalPartRoot::calc_);

} // namespace uking::ai
