// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGrabThrow.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerGrabThrow::loadParams_() {
    getStaticParam(&mOverThrowSpeedYB_s, "OverThrowSpeedYB");
    getStaticParam(&mOverThrowSpeedFB_s, "OverThrowSpeedFB");
    getStaticParam(&mOverThrowSpeedYL_s, "OverThrowSpeedYL");
    getStaticParam(&mOverThrowSpeedFL_s, "OverThrowSpeedFL");
    getStaticParam(&mOverThrowInertiaRate_s, "OverThrowInertiaRate");
}

bool PlayerGrabThrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff18u, 0x10490fb8u, 0x101cf574u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cf564u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cf544u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cf534u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cf524u>>(type);
}

void PlayerGrabThrow::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 1u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_2 | 0x20u)));
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_3 | 0x40000000u)));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101cf598u), 1u,
                          -1.0f);
    f32 fval_4 = detail::readField<f32>(detail::ptrOf(mActor), 0x1ae4);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12b8, (fval_4 * 30.0f));
    u32 res_5 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
    auto* gval_6 = detail::readGlobalPtr(0x10485cd8u);
    if (gval_6 != nullptr) {
        if (res_5 == 0) {
            return;
        }
        u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(res_5), 0xe8, 0xc,
                                         detail::globalPtr(0x10485cdcu));
        if (res_7 == 0) {
            return;
        }
        if (res_5 == 0) {
            return;
        }
        botw::abi::call<void>(0x02951a50u, res_5);
        return;
    } else {
        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x101cf554u));
        if (res_5 == 0) {
            return;
        }
        u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(res_5), 0xe8, 0xc,
                                         detail::globalPtr(0x10485cdcu));
        if (res_8 == 0) {
            return;
        }
        if (res_5 == 0) {
            return;
        }
        botw::abi::call<void>(0x02951a50u, res_5);
        return;
    }
}

void PlayerGrabThrow::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x02d940fcu, detail::ptrOf(mActor));
    if (res_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x840);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x840,
                                static_cast<u32>((val_2 & 0xfffffeffu)));
        return;
    }
    botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x840);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x840, static_cast<u32>((val_3 & 0xfffffeffu)));
}

bool PlayerGrabThrow::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c919b8, &PlayerGrabThrow::enter_);
BOTW_EXPORT(0x02c91b74, &PlayerGrabThrow::leave_);
BOTW_EXPORT(0x02c920f4, &PlayerGrabThrow::isChangeable);
BOTW_EXPORT(0x02c91bc8, &PlayerGrabThrow::loadParams_);

BOTW_EXPORT(0x02c91f60, &PlayerGrabThrow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c920a0, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
