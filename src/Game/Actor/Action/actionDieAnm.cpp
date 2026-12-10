// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDieAnm.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool DieAnm::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ed0u, 0x10487ed4u, 0x10031b58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10031b48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10031b38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10031b28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10031b18u>>(type);
}

void DieAnm::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this);
    getStaticParam(&mASName_s, "ASName");
}

void DieAnm::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe95cu, this);
    void* ptr_1 = detail::readPtr(this, 0x18);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(this, 0x18);
    botw::abi::call<void>(0x037946f0u, this, val_4, 0u, 0u, 0u, -1.0f);
    botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x0215fda8, &DieAnm::enter_);
BOTW_EXPORT(0x0215fe78, &DieAnm::loadParams_);
BOTW_EXPORT(0x0215ffc0, &DieAnm::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02160100, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
