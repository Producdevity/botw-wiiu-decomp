// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantArmorAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void GiantArmorAction::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mUseRestart_s, "UseRestart");
    getStaticParam(&mStartAS_s, "StartAS");
    getStaticParam(&mLoopAS_s, "LoopAS");
    getStaticParam(&mEndAS_s, "EndAS");
}

bool GiantArmorAction::init_(sead::Heap* heap) { return true; }

bool GiantArmorAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890b8u, 0x104890bcu, 0x10063428u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10063418u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10063408u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100633f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100633e8u>>(type);
}

void GiantArmorAction::leave_() { botw::abi::tail_call<void>(0x023fec98u, this); }

void GiantArmorAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe95cu, this);
    void* ptr_1 = detail::readPtr(this, 0x1c);
    detail::writeField<u32>(this, 0x34, static_cast<u32>(0u));
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        detail::vcallAt<void>(&mLoopAS_s, 0x4, 0x1c);
        u32 val_4 = detail::readField<u32>(this, 0x24);
        botw::abi::call<void>(0x037946f0u, this, val_4, 0u, 0u, 0u, -1.0f);
        return;
    } else {
        detail::vcallAt<void>(&mStartAS_s, 0x4, 0x1c);
        u32 val_5 = detail::readField<u32>(this, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, val_5, 0u, 0u, 0u, -1.0f);
        return;
    }
}

BOTW_EXPORT(0x02257a2c, &GiantArmorAction::enter_);
BOTW_EXPORT(0x02257db4, &GiantArmorAction::leave_);
BOTW_EXPORT(0x02257db8, &GiantArmorAction::loadParams_);

BOTW_EXPORT(0x022579d0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02257a24, &GiantArmorAction::init_);
BOTW_EXPORT(0x02257f54, &GiantArmorAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
