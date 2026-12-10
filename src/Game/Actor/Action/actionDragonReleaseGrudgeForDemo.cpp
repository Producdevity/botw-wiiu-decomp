// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonReleaseGrudgeForDemo.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void DragonReleaseGrudgeForDemo::loadParams_() {
    botw::abi::call<void>(0x0216ec64u, this); // base::loadParams_
    getStaticParam(&mReleaseTime_s, "ReleaseTime");
    getStaticParam(&mHeadTransSmoothStartFrame_s, "HeadTransSmoothStartFrame");
    getStaticParam(&mHeadTransSmoothEndFrame_s, "HeadTransSmoothEndFrame");
    getStaticParam(&mHeadTransSmoothRate_s, "HeadTransSmoothRate");
    getStaticParam(&mHeadTransSmoothSklRootRate_s, "HeadTransSmoothSklRootRate");
}

bool DragonReleaseGrudgeForDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487fdcu, 0x10487fe0u, 0x10034a78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fd4u, 0x10487fd8u, 0x10034a68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fccu, 0x10487fd0u, 0x10034a58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10034a48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10034a38u>>(type);
}

bool DragonReleaseGrudgeForDemo::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0216e7a8u, this, heap);
}

void DragonReleaseGrudgeForDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0216eaf8u, this);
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
        u16 val_3 = detail::readField<u16>(detail::ptrOf(mActor), 0x16cc);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x16cc, static_cast<u16>((val_3 | 0x40u)));
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10034ae0u), 0u, 5u, 1u, -1.0f);
        detail::writeField<f32>(this, 0x94, 0.0f);
        return;
    } else {
        detail::writeGlobal<u32>(0x104867c4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104867c0u, static_cast<u32>(0x10034ac8u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867c0u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u16 val_5 = detail::readField<u16>(detail::ptrOf(mActor), 0x16cc);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x16cc, static_cast<u16>((val_5 | 0x40u)));
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10034ae0u), 0u, 5u, 1u, -1.0f);
        detail::writeField<f32>(this, 0x94, 0.0f);
        return;
    }
}

void DragonReleaseGrudgeForDemo::leave_() {
    botw::abi::call<void>(0x0216ebd0u, this);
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
        u16 val_3 = detail::readField<u16>(detail::ptrOf(mActor), 0x16cc);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x16cc,
                                static_cast<u16>((val_3 & 0xffffffbfu)));
        botw::abi::call<void>(0x02b2440cu, detail::fieldPtr(detail::ptrOf(mActor), 0xe8c), -1.0f);
        return;
    } else {
        detail::writeGlobal<u32>(0x104867c4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104867c0u, static_cast<u32>(0x10034ac8u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867c0u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u16 val_5 = detail::readField<u16>(detail::ptrOf(mActor), 0x16cc);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x16cc,
                                static_cast<u16>((val_5 & 0xffffffbfu)));
        botw::abi::call<void>(0x02b2440cu, detail::fieldPtr(detail::ptrOf(mActor), 0xe8c), -1.0f);
        return;
    }
}

BOTW_EXPORT(0x0216f1a4, &DragonReleaseGrudgeForDemo::enter_);
BOTW_EXPORT(0x0216f4a8, &DragonReleaseGrudgeForDemo::leave_);
BOTW_EXPORT(0x0216f1a0, &DragonReleaseGrudgeForDemo::init_);
BOTW_EXPORT(0x0216f550, &DragonReleaseGrudgeForDemo::loadParams_);

BOTW_EXPORT(0x0216f14c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0216e754u>);
BOTW_EXPORT(0x0216f8fc, &DragonReleaseGrudgeForDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
