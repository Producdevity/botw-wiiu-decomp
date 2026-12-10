// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDrown.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerDrown::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048feecu, 0x10490f90u, 0x101cddc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cddb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cdd78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cdd68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cdd58u>>(type);
}

void PlayerDrown::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 0x400u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_2 | 0x80000000u)));
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_3 | 0x80u)));
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_4 | 0x100u)));
    botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor));
    u32 res_5 = botw::abi::call<u32>(0x02d32f64u, detail::ptrOf(mActor));
    if (res_5 != 0) {
        botw::abi::call<void>(0x0359baa8u, detail::ptrOf(mActor), detail::globalPtr(0x101cdde0u),
                              0u);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
        u32 res_6 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
        if (res_6 == 0) {
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
            return;
        }
        botw::abi::call<void>(0x0344ae90u, res_6, detail::globalPtr(0x10549dd0u));
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
        return;
    } else {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101cdde8u),
                              1u, -1.0f);
        botw::abi::call<void>(0x0359baa8u, detail::ptrOf(mActor), detail::globalPtr(0x101cdde0u),
                              0u);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
        u32 res_7 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
        if (res_7 == 0) {
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
            return;
        }
        botw::abi::call<void>(0x0344ae90u, res_7, detail::globalPtr(0x10549dd0u));
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
        return;
    }
}

void PlayerDrown::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x844);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x844,
                                static_cast<u32>((val_2 & 0xffbfffffu)));
        detail::writeField<u32>(detail::ptrOf(mActor), 0x908, static_cast<u32>(0xffffffffu));
        return;
    }
    botw::abi::call<void>(0x0344ba50u, res_1);
    botw::abi::call<void>(0x0344a37cu, res_1, 1.0f);
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x844);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x844, static_cast<u32>((val_3 & 0xffbfffffu)));
    detail::writeField<u32>(detail::ptrOf(mActor), 0x908, static_cast<u32>(0xffffffffu));
}

BOTW_EXPORT(0x02c88c70, &PlayerDrown::enter_);
BOTW_EXPORT(0x02c89004, &PlayerDrown::leave_);
BOTW_EXPORT(0x02c89340, &PlayerDrown::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c89480, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c88c0c, &constructActionWithPad<PlayerDrown, 0x101cde14u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
