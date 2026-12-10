// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmFlyAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SwarmFlyAttack::loadParams_() {
    botw::abi::call<void>(0x0240a110u, this); // base::loadParams_
    getStaticParam(&mFailTimeInClosePos_s, "FailTimeInClosePos");
    getStaticParam(&mApplyMaterialAnimNumPerFrame_s, "ApplyMaterialAnimNumPerFrame");
    getStaticParam(&mApplyMaterialAnimDist_s, "ApplyMaterialAnimDist");
}

bool SwarmFlyAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa50u, 0x1048aa54u, 0x100abd60u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aa48u, 0x1048aa4cu, 0x100abd50u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879acu, 0x104879a8u, 0x100abd40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100abd30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100abd20u>>(type);
}

bool SwarmFlyAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02409a08u, this, heap);
}

void SwarmFlyAttack::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x104879bcu);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x0240a10cu, this);
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104879c8u));
        if (res_2 == 0) {
            botw::abi::call<void>(0x0240a10cu, this);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x0240a10cu, this);
            return;
        }
        botw::abi::call<void>(0x02b60288u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x0240a10cu, this);
        return;
    } else {
        detail::writeGlobal<u32>(0x104879bcu, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104879c8u, static_cast<u32>(0x100abdb0u));
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x0240a10cu, this);
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104879c8u));
        if (res_3 == 0) {
            botw::abi::call<void>(0x0240a10cu, this);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x0240a10cu, this);
            return;
        }
        botw::abi::call<void>(0x02b60288u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x0240a10cu, this);
        return;
    }
}

BOTW_EXPORT(0x024092d4, &SwarmFlyAttack::leave_);
BOTW_EXPORT(0x02408df8, &SwarmFlyAttack::init_);
BOTW_EXPORT(0x0240936c, &SwarmFlyAttack::loadParams_);

BOTW_EXPORT(0x02408da4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024099a0u>);
BOTW_EXPORT(0x024096d0, &SwarmFlyAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
