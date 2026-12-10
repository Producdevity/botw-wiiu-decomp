// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackWalkWithAS.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool BackWalkWithAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487588u, 0x1048758cu, 0x100210ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487580u, 0x10487584u, 0x100210bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487578u, 0x1048757cu, 0x100210acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1002109cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002108cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002107cu>>(type);
}

void BackWalkWithAS::loadParams_() {
    botw::abi::call<void>(0x0230b268u, this);
    getStaticParam(&mASName_s, "ASName");
}

void BackWalkWithAS::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0230b0ccu, this);
    void* ptr_1 = detail::readPtr(this, 0x88);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(this, 0x88);
    botw::abi::call<void>(0x037946f0u, this, val_4, 1u, 0u, 0u, -1.0f);
}

void BackWalkWithAS::calc_() {
    botw::abi::call<void>(0x0230b260u, this);
    botw::abi::call<void>(0x02100ad0u, this);
}

BOTW_EXPORT(0x02100a58, &BackWalkWithAS::enter_);
BOTW_EXPORT(0x02100b2c, &BackWalkWithAS::calc_);
BOTW_EXPORT(0x02100b60, &BackWalkWithAS::loadParams_);
BOTW_EXPORT(0x02100a04, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0230b068u>);
BOTW_EXPORT(0x02100c90, &BackWalkWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
