// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveWithDynAS.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool MoveWithDynAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b50u, 0x10489b54u, 0x1007e330u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x1007e320u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007e310u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007e300u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007e2f0u>>(type);
}

void MoveWithDynAS::calc_() { botw::abi::tail_call<void>(0x022f90a4u, this); }
void MoveWithDynAS::leave_() { botw::abi::tail_call<void>(0x022fa2f8u, this); }

void MoveWithDynAS::loadParams_() {
    botw::abi::call<void>(0x022f9758u, this);
    getDynamicParam(&mASName_d, "ASName");
}

void MoveWithDynAS::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022f89fcu, this);
    void* ptr_1 = detail::readPtr(this, 0x90);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        return;
    }
    detail::vcallAt<void>(&mASName_d, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(this, 0x90);
    botw::abi::call<void>(0x037946f0u, this, val_4, 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x02300ba0, &MoveWithDynAS::enter_);
BOTW_EXPORT(0x02300c20, &MoveWithDynAS::loadParams_);
BOTW_EXPORT(0x02300c18, &MoveWithDynAS::calc_);
BOTW_EXPORT(0x02300c1c, &MoveWithDynAS::leave_);
BOTW_EXPORT(0x02301030, &MoveWithDynAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
