// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionElectricParalysis.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ElectricParalysis::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b30u, 0x10487b34u, 0x100382e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100382d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100382c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100382b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100382a8u>>(type);
}

void ElectricParalysis::leave_() { botw::abi::tail_call<void>(0x023fec98u, this); }

void ElectricParalysis::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this);
    getStaticParam(&mASName_s, "ASName");
}

void ElectricParalysis::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe95cu, this);
    void* ptr_1 = detail::readPtr(this, 0x18);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(this, 0x18);
    botw::abi::call<void>(0x037946f0u, this, val_4, 0u, 0u, 0u, -1.0f);
}

void ElectricParalysis::calc_() {
    botw::abi::call<void>(0x023fe96cu, this);
    auto* gval_1 = detail::readGlobalPtr(0x10486330u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486334u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x4bc, 4u);
        if (res_3 != 0) {
            return;
        }
        detail::setFinished(this);
        return;
    } else {
        detail::writeGlobal<u32>(0x10486330u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486334u, static_cast<u32>(0x10038318u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486334u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_5 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x4bc, 4u);
        if (res_5 != 0) {
            return;
        }
        detail::setFinished(this);
        return;
    }
}

BOTW_EXPORT(0x02181408, &ElectricParalysis::enter_);
BOTW_EXPORT(0x02181480, &ElectricParalysis::calc_);
BOTW_EXPORT(0x02181538, &ElectricParalysis::loadParams_);
BOTW_EXPORT(0x02181534, &ElectricParalysis::leave_);
BOTW_EXPORT(0x02181854, &ElectricParalysis::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02181994, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
