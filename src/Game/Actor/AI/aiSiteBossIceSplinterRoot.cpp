// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossIceSplinterRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SiteBossIceSplinterRoot::loadParams_() {
    botw::abi::call<void>(0x02640d0cu, this); // uking::ai::GanonFlameBall::loadParams_
    getStaticParam(&mReflectAtkPower_s, "ReflectAtkPower");
    getStaticParam(&mChaseAngleMin_s, "ChaseAngleMin");
    getStaticParam(&mRotateSpeed_s, "RotateSpeed");
    getStaticParam(&mBindNodeName0_s, "BindNodeName0");
    getStaticParam(&mBindNodeName1_s, "BindNodeName1");
    getStaticParam(&mChaseParentNode_s, "ChaseParentNode");
    getStaticParam(&mBindOffset0_s, "BindOffset0");
    getStaticParam(&mBindOffset1_s, "BindOffset1");
    getStaticParam(&mBindOffset2_s, "BindOffset2");
    getStaticParam(&mBindOffset3_s, "BindOffset3");
    getStaticParam(&mBindOffset4_s, "BindOffset4");
    getStaticParam(&mBindOffset5_s, "BindOffset5");
    getStaticParam(&mBindOffset6_s, "BindOffset6");
    getStaticParam(&mBindOffset7_s, "BindOffset7");
    getStaticParam(&mBindOffset8_s, "BindOffset8");
    getStaticParam(&mRotateSpeedAtHit_s, "RotateSpeedAtHit");
    getStaticParam(&mRotateSpeedAtFall_s, "RotateSpeedAtFall");
    getMapUnitParam(&mCount_m, "Count");
}

void SiteBossIceSplinterRoot::leave_() { botw::abi::call<void>(0x02640d08u, this); }

bool SiteBossIceSplinterRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db04u, 0x1048db00u, 0x10155c9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488fc8u, 0x1048c144u, 0x10155c5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10155c4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10155c3cu>>(type);
}

BOTW_EXPORT(0x028b4218, &SiteBossIceSplinterRoot::loadParams_);

BOTW_EXPORT(0x028b3080, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0263e390u>);
BOTW_EXPORT(0x028b4214, &SiteBossIceSplinterRoot::leave_);
BOTW_EXPORT(0x028b6260, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028b6350, &SiteBossIceSplinterRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
