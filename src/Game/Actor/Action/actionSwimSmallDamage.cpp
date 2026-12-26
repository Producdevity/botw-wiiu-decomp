// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimSmallDamage.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SwimSmallDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aae0u, 0x1048aadcu, 0x100adb04u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a868u, 0x1048a86cu, 0x100adaf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487528u, 0x1048752cu, 0x100adae4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x100adad4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100adac4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100adab4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100adaa4u>>(type);
}

void SwimSmallDamage::loadParams_() {
    botw::abi::call<void>(0x022c4d7cu, this);
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatRadius_s, "FloatRadius");
    getStaticParam(&mASName_s, "ASName");
}

void SwimSmallDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x023ebce8u, this, params);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b6157cu, detail::fieldPtr(this, 0x70), res_1);
}

void SwimSmallDamage::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x70), res_1);
    botw::abi::call<void>(0x0241304cu, this, 0u);
}

bool SwimSmallDamage::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x0241300c, &SwimSmallDamage::enter_);
BOTW_EXPORT(0x02413178, &SwimSmallDamage::leave_);
BOTW_EXPORT(0x024136c4, &SwimSmallDamage::isFinished);
BOTW_EXPORT(0x024131c0, &SwimSmallDamage::loadParams_);
BOTW_EXPORT(0x024136d0, &SwimSmallDamage::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
