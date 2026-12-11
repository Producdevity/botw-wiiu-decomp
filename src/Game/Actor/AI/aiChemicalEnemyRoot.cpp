// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChemicalEnemyRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct ChemicalActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mField394{};
};
BOTW_CHECK_OFFSET(ChemicalActorView, mField394, 0x394);

} // namespace

void ChemicalEnemyRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025e754cu, this, params);
    u8 no_hit_raw{};
    std::memcpy(&no_hit_raw, rawPtr(mIsElementNoHit_s), sizeof(no_hit_raw));
    const bool no_hit = no_hit_raw != 0u;
    if (void* chem = virtualCall<void*>(rawPtr(mActor), 0xe8u, 96u)) {
        botw::abi::call<void>(0x031982f0u, chem, no_hit ? 1u : 0u);
    }
    mField141 = 0u;
    const char* color_as = mColorASName_s.cstr();
    mHasColorAS = (color_as[0] != '\0') ? 1u : 0u;
    auto* actor = reinterpret_cast<const ChemicalActorView*>(rawPtr(mActor));
    if (void* sub = rawPtr(actor->mField394)) {
        botw::abi::call<void>(0x0370e02cu, sub);
        botw::abi::call<void>(0x0370de48u, sub, 1u);
    }
}

void ChemicalEnemyRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mIsElementNoHit_s, "IsElementNoHit");
    getStaticParam(&mIsElectricWater_s, "IsElectricWater");
    getStaticParam(&mColorASName_s, "ColorASName");
}

bool ChemicalEnemyRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b798u, 0x1048b79cu, 0x100d95a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100d9590u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d9580u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d9570u>>(type);
}

BOTW_EXPORT(0x0253c5b4, &ChemicalEnemyRoot::enter_);
BOTW_EXPORT(0x0253ca18, &ChemicalEnemyRoot::loadParams_);

BOTW_EXPORT(0x0253c560, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025e7324u>);
BOTW_EXPORT(0x0253cb4c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0253ccfc, &ChemicalEnemyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
