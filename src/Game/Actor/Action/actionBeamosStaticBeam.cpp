// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBeamosStaticBeam.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void BeamosStaticBeam::loadParams_() {
    botw::abi::call<void>(0x023fe630u, this); // base::loadParams_
    getStaticParam(&mBeamRange_s, "BeamRange");
    getStaticParam(&mBeamSpeed_s, "BeamSpeed");
    getStaticParam(&mUseDynamicCutting_s, "UseDynamicCutting");
    getStaticParam(&mBeamBoneName_s, "BeamBoneName");
    getStaticParam(&mBeamActorName_s, "BeamActorName");
    getStaticParam(&mBeamActorKey_s, "BeamActorKey");
    getStaticParam(&mMuzzleOffset_s, "MuzzleOffset");
    getStaticParam(&mBeamDirection_s, "BeamDirection");
    getMapUnitParam(&mBeamRange_m, "BeamRange");
}

bool BeamosStaticBeam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487978u, 0x10487974u, 0x1002477cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048795cu, 0x10487960u, 0x1002476cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1002475cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1002474cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002473cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002472cu>>(type);
}

bool BeamosStaticBeam::init_(sead::Heap* heap) {
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mBeamRange_m), 0x0);
    if (fval_1 > 0.0f) {
        botw::abi::call<void>(0x02b13ac8u, detail::fieldPtr(this, 0x54), heap, &mBeamActorName_s,
                              &mBeamActorKey_s, &mBeamBoneName_s, detail::ptrOf(mMuzzleOffset_s),
                              detail::ptrOf(mBeamDirection_s), 0xffffffffu, fval_1, 1.0f);
        return true;
    }
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mBeamRange_s), 0x0);
    botw::abi::call<void>(0x02b13ac8u, detail::fieldPtr(this, 0x54), heap, &mBeamActorName_s,
                          &mBeamActorKey_s, &mBeamBoneName_s, detail::ptrOf(mMuzzleOffset_s),
                          detail::ptrOf(mBeamDirection_s), 0xffffffffu, fval_2, 1.0f);
    return true;
}

void BeamosStaticBeam::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe5b0u, this);
    mFlags.set(Flag_Changeable);
    botw::abi::call<void>(0x02b143d0u, detail::fieldPtr(this, 0x54));
    botw::abi::call<void>(0x02b140d4u, detail::fieldPtr(this, 0x54), 0u);
}

void BeamosStaticBeam::calc_() {
    botw::abi::call<void>(0x023fe62cu, this);
    botw::abi::call<void>(0x02112d3cu, this);
    botw::abi::call<void>(0x02b14b4cu, detail::fieldPtr(this, 0x54));
}

void BeamosStaticBeam::leave_() {
    botw::abi::call<void>(0x02b14274u, detail::fieldPtr(this, 0x54), 0u);
    botw::abi::call<void>(0x023fe894u, this);
}

BOTW_EXPORT(0x02112c70, &BeamosStaticBeam::init_);
BOTW_EXPORT(0x02112cdc, &BeamosStaticBeam::enter_);
BOTW_EXPORT(0x02112d74, &BeamosStaticBeam::calc_);
BOTW_EXPORT(0x02112db0, &BeamosStaticBeam::leave_);
BOTW_EXPORT(0x02112dec, &BeamosStaticBeam::loadParams_);

BOTW_EXPORT(0x021130c8, &BeamosStaticBeam::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
