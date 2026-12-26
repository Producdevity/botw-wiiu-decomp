// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonBarrierOn.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void GanonBarrierOn::loadParams_() { getStaticParam(&mASName_s, "ASName"); }

bool GanonBarrierOn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f4cu, 0x10488f50u, 0x1005e9ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005e9dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005e9ccu>>(type);
}

void GanonBarrierOn::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, params);
    u32 val_1 = detail::readField<u32>(this, 0x10);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, 0u, -1.0f);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0xfc);
    if (val_2 != 0) {
        botw::abi::call<void>(0x02950880u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b757f0u, detail::ptrOf(mActor));
        u8 val_3 = detail::readField<u8>(this, 0xb);
        detail::writeField<u8>(this, 0xb, static_cast<u8>((val_3 & 0xfffffffbu)));
        return;
    } else {
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x4fc);
        if (val_4 == 0) {
            u8 val_5 = detail::readField<u8>(this, 0xb);
            detail::writeField<u8>(this, 0xb, static_cast<u8>((val_5 & 0xfffffffbu)));
            return;
        }
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        if ((val_6 & 0x20000u) == 0u) {
            u8 val_7 = detail::readField<u8>(this, 0xb);
            detail::writeField<u8>(this, 0xb, static_cast<u8>((val_7 & 0xfffffffbu)));
            return;
        }
        botw::abi::call<void>(0x02950880u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b757f0u, detail::ptrOf(mActor));
        u8 val_8 = detail::readField<u8>(this, 0xb);
        detail::writeField<u8>(this, 0xb, static_cast<u8>((val_8 & 0xfffffffbu)));
        return;
    }
}

void GanonBarrierOn::leave_() {
    botw::abi::call<void>(0x02b7580cu, detail::ptrOf(mActor));
    auto* gval_1 = detail::readGlobalPtr(0x10488f34u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        botw::abi::call<void>(0x02475c98u, detail::ptrOf(mActor));
        return;
    } else {
        detail::writeGlobal<u32>(0x10488f34u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10488f38u, static_cast<u32>(0x1005ea3cu));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_3 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        botw::abi::call<void>(0x02475c98u, detail::ptrOf(mActor));
        return;
    }
}

bool GanonBarrierOn::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x0223ae44, &GanonBarrierOn::enter_);
BOTW_EXPORT(0x0223b150, &GanonBarrierOn::leave_);
BOTW_EXPORT(0x0223b598, &GanonBarrierOn::isFinished);
BOTW_EXPORT(0x0223ade8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0223b1e0, &GanonBarrierOn::loadParams_);
BOTW_EXPORT(0x0223b4dc, &GanonBarrierOn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
