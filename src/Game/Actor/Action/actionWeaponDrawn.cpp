// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWeaponDrawn.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WeaponDrawn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048afe0u, 0x1048afe4u, 0x100bc4e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100bc4d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100bc4c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100bc4b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100bc4a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bc490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bc480u>>(type);
}

void WeaponDrawn::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02344914u, this, params);
}
void WeaponDrawn::leave_() { botw::abi::tail_call<void>(0x02344990u, this); }

void WeaponDrawn::loadParams_() {
    botw::abi::call<void>(0x02344994u, this);
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

bool WeaponDrawn::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x02462dc0, &WeaponDrawn::isFinished);
BOTW_EXPORT(0x02462c84, &WeaponDrawn::loadParams_);
BOTW_EXPORT(0x02462c00, &WeaponDrawn::enter_);
BOTW_EXPORT(0x02462c80, &WeaponDrawn::leave_);
BOTW_EXPORT(0x02462e10, &WeaponDrawn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02462b30, &constructActionWithPad<WeaponDrawn, 0x100bc504u, 0x02344874u, 0x14u>);

} // namespace uking::action
