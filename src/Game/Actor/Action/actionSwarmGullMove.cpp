// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmGullMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SwarmGullMove::init_(sead::Heap* heap) {
    auto* nodes =
        botw::abi::call<GullNode*>(0x0308e60cu, 72u, heap, 4u, detail::globalPtr(0x100ac184u));
    if (!nodes)
        return false;
    mPoolBuffer = nodes;
    for (s32 i = 0; i < 2; ++i)
        nodes[i].mNext = &nodes[i + 1];
    nodes[2].mNext = nullptr;
    mFreeHead = nodes;
    mPoolCapacity = 3;
    return true;
}

bool SwarmGullMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa64u, 0x1048aa68u, 0x100ac1a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ac198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ac188u>>(type);
}

void SwarmGullMove::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
    getMapUnitParam(&mSubUnitNum_m, "SubUnitNum");
    getMapUnitParam(&mCreateMaxRadius_m, "CreateMaxRadius");
    getMapUnitParam(&mCreateMinRadius_m, "CreateMinRadius");
    getMapUnitParam(&mCreateHeightRange_m, "CreateHeightRange");
    getMapUnitParam(&mRoundMaxRadius_m, "RoundMaxRadius");
    getMapUnitParam(&mRoundMinRadius_m, "RoundMinRadius");
    getMapUnitParam(&mCrySoundIntervalMin_m, "CrySoundIntervalMin");
    getMapUnitParam(&mCrySoundIntervalMax_m, "CrySoundIntervalMax");
}

void SwarmGullMove::leave_() {
    botw::abi::call<void>(0x0240ab54u, this);
    botw::abi::call<void>(0x0240c03cu, this);
}

BOTW_EXPORT(0x0240a82c, &SwarmGullMove::init_);
BOTW_EXPORT(0x0240c164, &SwarmGullMove::leave_);
BOTW_EXPORT(0x0240c5b4, &SwarmGullMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0240c198, &SwarmGullMove::loadParams_);

} // namespace uking::action
