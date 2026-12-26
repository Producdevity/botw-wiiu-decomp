// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSubAnmSmallDamage.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SubAnmSmallDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa00u, 0x1048aa04u, 0x100ab22cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a868u, 0x1048a86cu, 0x100ab21cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487528u, 0x1048752cu, 0x100ab20cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x100ab1fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100ab1ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ab1dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ab1ccu>>(type);
}

void SubAnmSmallDamage::calc_() { botw::abi::tail_call<void>(0x022c53a0u, this); }

void SubAnmSmallDamage::loadParams_() {
    botw::abi::call<void>(0x022c4d7cu, this);
    getStaticParam(&mSubASSlot_s, "SubASSlot");
    getStaticParam(&mSubAS_s, "SubAS");
    getStaticParam(&mLeaveSubAS_s, "LeaveSubAS");
}

void SubAnmSmallDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x023ebce8u, this, params);
    detail::vcallAt<void>(&mSubAS_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x60);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, val_2, -1.0f);
}

void SubAnmSmallDamage::leave_() {
    void* ptr_1 = detail::readPtr(this, 0x68);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        return;
    }
    detail::vcallAt<void>(&mLeaveSubAS_s, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(this, 0x68);
    u32 val_5 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
    botw::abi::call<void>(0x037946f0u, this, val_4, 0u, 0u, val_5, -1.0f);
}

bool SubAnmSmallDamage::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x024048d0, &SubAnmSmallDamage::enter_);
BOTW_EXPORT(0x02404938, &SubAnmSmallDamage::leave_);
BOTW_EXPORT(0x02404b50, &SubAnmSmallDamage::isFinished);
BOTW_EXPORT(0x024049b0, &SubAnmSmallDamage::loadParams_);
BOTW_EXPORT(0x02404934, &SubAnmSmallDamage::calc_);
BOTW_EXPORT(0x02404b5c, &SubAnmSmallDamage::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
