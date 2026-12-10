// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChemicalward.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void Chemicalward::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mNodeAxisIdx_s, "NodeAxisIdx");
    getStaticParam(&mStableTime_s, "StableTime");
    getStaticParam(&mKeepTime_s, "KeepTime");
    getStaticParam(&mTiredTime_s, "TiredTime");
    getStaticParam(&mTiredRadius_s, "TiredRadius");
    getStaticParam(&mTiredAngle_s, "TiredAngle");
    getStaticParam(&mVoltage_s, "Voltage");
    getStaticParam(&mNodeName_s, "NodeName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool Chemicalward::init_(sead::Heap* heap) { return true; }

bool Chemicalward::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c7cu, 0x10487c78u, 0x1002be60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1002be50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1002be40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002be30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002be20u>>(type);
}

bool Chemicalward::isChangeable() const { return false; }

void Chemicalward::leave_() {
    botw::abi::call<void>(0x023fec98u, this);
    botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                          detail::fieldPtr(this, 0x80));
    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor), detail::fieldPtr(this, 0x48));
}

BOTW_EXPORT(0x0214350c, &Chemicalward::leave_);
BOTW_EXPORT(0x02143554, &Chemicalward::loadParams_);

BOTW_EXPORT(0x02142940, &Chemicalward::init_);
BOTW_EXPORT(0x02143d74, &Chemicalward::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02143eb4, &Chemicalward::isChangeable);

} // namespace uking::action
