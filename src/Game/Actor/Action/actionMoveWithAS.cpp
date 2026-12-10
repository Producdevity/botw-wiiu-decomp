// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveWithAS.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool MoveWithAS::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b48u, 0x10489b4cu, 0x1007e1b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x1007e1a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007e190u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007e180u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007e170u>>(type);
}

void MoveWithAS::loadParams_() {
    botw::abi::call<void>(0x022f9758u, this);
    getStaticParam(&mASName_s, "ASName");
}

void MoveWithAS::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022f89fcu, this);
    void* ptr_1 = detail::readPtr(this, 0x90);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(this, 0x90);
    botw::abi::call<void>(0x037946f0u, this, val_4, 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x023007f0, &MoveWithAS::enter_);
BOTW_EXPORT(0x02300868, &MoveWithAS::loadParams_);
BOTW_EXPORT(0x02300968, &MoveWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
