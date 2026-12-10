// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSkin.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSkin::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490018u, 0x104910b8u, 0x101d8394u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8384u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8374u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8364u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8354u>>(type);
}

void PlayerSkin::loadParams_() { getStaticParam(&mWaitTime_s, "WaitTime"); }

void PlayerSkin::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 1u)));
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mWaitTime_s), 0x0);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, -1.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, fval_2);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mWaitTime_s), 0x0);
    if (!(fval_3 < 5.0f)) {
        detail::writeField<f32>(detail::ptrOf(mActor), 0x130c, 5.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1308, 5.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1310, -1.0f);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d83b0u),
                              1u, -1.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
        u32 res_4 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
        if (res_4 == 0) {
            return;
        }
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x1704);
        botw::abi::call<void>(0x0344a830u, res_4, val_5);
        return;
    } else {
        detail::writeField<f32>(detail::ptrOf(mActor), 0x130c, fval_3);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1308, fval_3);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1310, -1.0f);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d83b0u),
                              1u, -1.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
        u32 res_6 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
        if (res_6 == 0) {
            return;
        }
        u32 val_7 = detail::readField<u32>(detail::ptrOf(mActor), 0x1704);
        botw::abi::call<void>(0x0344a830u, res_6, val_7);
        return;
    }
}

void PlayerSkin::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x1700);
    botw::abi::call<void>(0x0344a830u, res_1, val_2);
}

bool PlayerSkin::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cd3e6c, &PlayerSkin::enter_);
BOTW_EXPORT(0x02cd4084, &PlayerSkin::leave_);
BOTW_EXPORT(0x02cd4560, &PlayerSkin::isChangeable);
BOTW_EXPORT(0x02cd40c8, &PlayerSkin::loadParams_);
BOTW_EXPORT(0x02cd43cc, &PlayerSkin::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd450c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd3e00, &constructActionWithPad<PlayerSkin, 0x101d83dcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
