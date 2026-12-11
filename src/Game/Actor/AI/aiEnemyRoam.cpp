// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyRoam.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

template <u32 Addr> bool isChild(const ksys::act::ai::Ai* self, const char* literal) {
    botw::GuestLocal<sead::SafeString> key(rodataStr<Addr>(literal));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) != 0u;
}

} // namespace

void EnemyRoam::calc_() {
    void* child = virtualCall<void*>(this, 0x0cu, 25);
    if (virtualCall<u32>(child, 0x0cu, 4) == 0u && virtualCall<u32>(child, 0x0cu, 3) == 0u)
        return;

    if (isChild<0x100f0dacu>(this, "Move")) {
        void* cur = virtualCall<void*>(this, 0x0cu, 25);
        if (virtualCall<u32>(cur, 0x0cu, 3) != 0u)
            mMoveFailed = 1u;
        botw::abi::call<void>(0x025e3100u, this);
        return;
    }

    if (isChild<0x100f0dbcu>(this, "Wait")) {
        const u32 roll = randomU32(globalRandom(), 100u);
        if (static_cast<s32>(*rawPtr(mSearchPer_s)) > static_cast<s32>(roll)) {
            botw::abi::call<void>(0x025e313cu, this);
            return;
        }
    }

    if (botw::abi::call<u32>(0x025e32a0u, this) != 0u) {
        botw::GuestLocal<sead::Vector3f> pos{};
        if (botw::abi::call<u32>(0x025e337cu, this, pos.ptr()) != 0u) {
            botw::abi::call<void>(0x025e3cc0u, this, pos.ptr());
            return;
        }
    }
    botw::abi::call<void>(0x025e3100u, this);
}

bool EnemyRoam::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be10u, 0x1048be0cu, 0x100f0d20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f0d10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f0d00u>>(type);
}

void EnemyRoam::loadParams_() {
    getStaticParam(&mSearchPer_s, "SearchPer");
    getStaticParam(&mTerritoryRadius_s, "TerritoryRadius");
    getStaticParam(&mTerritoryRadiusRnd_s, "TerritoryRadiusRnd");
    getStaticParam(&mMinMoveDist_s, "MinMoveDist");
    getDynamicParam(&mCentralPos_d, "CentralPos");
}

BOTW_EXPORT(0x025e450c, &EnemyRoam::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025e45c8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025e3d74, &EnemyRoam::calc_);
BOTW_EXPORT(0x025e3f54, &EnemyRoam::loadParams_);

} // namespace uking::ai
