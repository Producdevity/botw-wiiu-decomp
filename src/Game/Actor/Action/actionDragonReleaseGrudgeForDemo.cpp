// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonReleaseGrudgeForDemo.h"

#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

f32 u32ToFloat(u32 val, f64 bias) {
    const u64 bits = (0x43300000ULL << 32) | static_cast<u64>(val ^ 0x80000000u);
    f64 d{};
    std::memcpy(&d, &bits, sizeof(d));
    return static_cast<f32>(d - bias);
}

} // namespace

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

void DragonReleaseGrudgeForDemo::calc_() {
    botw::abi::call<void>(0x0216eb9cu, this);
    auto* dragon = dynamicCastActor<ksys::act::Actor, 0x104867c4u, 0x104867c0u, 0x10034ac8u>(
        detail::ptrOf(mActor));
    if (!dragon)
        return;

    void* as_list = detail::readPtr(dragon, 0x394);
    const s32 state = botw::abi::call<s32>(0x02013a90u, dragon);
    u32 flags = detail::readField<u32>(dragon, 0x364);
    if (state != 0) {
        flags |= 0x01000000u;
    } else {
        flags &= ~0x01000000u;
    }
    detail::writeField<u32>(dragon, 0x364, flags);
    if (as_list != nullptr) {
        botw::abi::call<void>(0x03713120u, as_list, 0x42, 1, state, 0);
    }

    const f32 prev_time = detail::readField<f32>(this, 0x94);
    const f32 step = detail::readGlobal<f32>(0x10034af4u);
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x94), step);
    const f32 cur_time = detail::readField<f32>(this, 0x94);

    const f64 bias = detail::readGlobal<f64>(0x10034af8u);
    const f32 release_time = u32ToFloat(static_cast<u32>(*detail::ptrOf(mReleaseTime_s)), bias);
    if (prev_time < release_time && !(cur_time < release_time)) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10034b00u));
        botw::abi::call<void>(0x020140f0u, dragon, key.ptr());
        if (void* mgr = botw::abi::call<void*>(0x03519d08u)) {
            botw::abi::call<void>(0x0351db50u, mgr, 0);
        }
    }

    const f32 start_frame =
        u32ToFloat(static_cast<u32>(*detail::ptrOf(mHeadTransSmoothStartFrame_s)), bias);
    if (prev_time < start_frame && !(cur_time < start_frame)) {
        botw::abi::call<void>(0x02b2440cu, detail::fieldPtr(dragon, 0xe8c),
                              static_cast<f32>(*detail::ptrOf(mHeadTransSmoothRate_s)),
                              static_cast<f32>(*detail::ptrOf(mHeadTransSmoothSklRootRate_s)));
    }

    const f32 end_frame =
        u32ToFloat(static_cast<u32>(*detail::ptrOf(mHeadTransSmoothEndFrame_s)), bias);
    if (prev_time < end_frame && !(cur_time < end_frame)) {
        const f32 reset_rate = detail::readGlobal<f32>(0x10034adcu);
        botw::abi::call<void>(0x02b2440cu, detail::fieldPtr(dragon, 0xe8c), reset_rate, reset_rate);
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
        botw::abi::call<void>(0x02b2440cu, detail::fieldPtr(detail::ptrOf(mActor), 0xe8c), -1.0f,
                              -1.0f);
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
        botw::abi::call<void>(0x02b2440cu, detail::fieldPtr(detail::ptrOf(mActor), 0xe8c), -1.0f,
                              -1.0f);
        return;
    }
}

BOTW_EXPORT(0x0216f1a4, &DragonReleaseGrudgeForDemo::enter_);
BOTW_EXPORT(0x0216f270, &DragonReleaseGrudgeForDemo::calc_);
BOTW_EXPORT(0x0216f4a8, &DragonReleaseGrudgeForDemo::leave_);
BOTW_EXPORT(0x0216f1a0, &DragonReleaseGrudgeForDemo::init_);
BOTW_EXPORT(0x0216f550, &DragonReleaseGrudgeForDemo::loadParams_);

BOTW_EXPORT(0x0216f14c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0216e754u>);
BOTW_EXPORT(0x0216f8fc, &DragonReleaseGrudgeForDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
