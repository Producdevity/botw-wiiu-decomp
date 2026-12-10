// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonPlayASForDemo.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DragonPlayASForDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487fd4u, 0x10487fd8u, 0x10034880u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fccu, 0x10487fd0u, 0x10034870u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10034860u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10034850u>>(type);
}

bool DragonPlayASForDemo::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02357a88u, this, heap);
}

void DragonPlayASForDemo::loadParams_() {
    botw::abi::call<void>(0x02358bdcu, this);
    getStaticParam(&mPosition_s, "Position");
    getStaticParam(&mRotate_s, "Rotate");
}

void DragonPlayASForDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02357db4u, this);
    auto* gval_1 = detail::readGlobalPtr(0x104867c4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867c0u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1654, 0.0f);
        botw::abi::call<void>(0x0216e7acu, this);
        return;
    } else {
        detail::writeGlobal<u32>(0x104867c4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104867c0u, static_cast<u32>(0x100348d0u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867c0u));
        if (res_3 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1654, 0.0f);
        botw::abi::call<void>(0x0216e7acu, this);
        return;
    }
}

void DragonPlayASForDemo::calc_() {
    botw::abi::call<void>(0x023587f4u, this);
    botw::abi::call<void>(0x0216e7acu, this);
}

void DragonPlayASForDemo::leave_() {
    botw::abi::call<void>(0x02358b30u, this);
    auto* gval_1 = detail::readGlobalPtr(0x104867c4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867c0u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1654, 1.0f);
        return;
    } else {
        detail::writeGlobal<u32>(0x104867c4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104867c0u, static_cast<u32>(0x100348d0u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867c0u));
        if (res_3 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1654, 1.0f);
        return;
    }
}

BOTW_EXPORT(0x0216eaf8, &DragonPlayASForDemo::enter_);
BOTW_EXPORT(0x0216eb9c, &DragonPlayASForDemo::calc_);
BOTW_EXPORT(0x0216ebd0, &DragonPlayASForDemo::leave_);
BOTW_EXPORT(0x0216ec64, &DragonPlayASForDemo::loadParams_);
BOTW_EXPORT(0x0216e7a8, &DragonPlayASForDemo::init_);
BOTW_EXPORT(0x0216e754, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357a28u>);
BOTW_EXPORT(0x0216efb0, &DragonPlayASForDemo::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0216e6e4,
            &constructActionWithPad<DragonPlayASForDemo, 0x1003490cu, 0x02357934u, 0x68u>);

} // namespace uking::action
