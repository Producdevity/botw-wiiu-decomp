// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerElectric.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerElectric::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fef0u, 0x10490f94u, 0x101cdf94u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cdf84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cdf44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cdf34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cdf24u>>(type);
}

void PlayerElectric::loadParams_() {
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
}

void PlayerElectric::calc_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a8);
    if (val_1 == 0) {
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        u32 res_2 = botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor));
        if (res_2 == 0) {
            botw::abi::call<void>(0x02ddfcbcu, detail::ptrOf(mActor));
            return;
        }
        u16 val_3 = detail::readField<u16>(detail::ptrOf(mActor), 0x1e7c);
        if ((val_3 & 0x10u) != 0u) {
            return;
        }
        detail::setFinished(this);
        return;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
        if (res_4 == 0) {
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            u32 res_5 = botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor));
            if (res_5 == 0) {
                botw::abi::call<void>(0x02ddfcbcu, detail::ptrOf(mActor));
                return;
            }
            u16 val_6 = detail::readField<u16>(detail::ptrOf(mActor), 0x1e7c);
            if ((val_6 & 0x10u) != 0u) {
                return;
            }
            detail::setFinished(this);
            return;
        } else {
            detail::vcallAt<void>(detail::fieldPtr(detail::ptrOf(mActor), 0x1e7c), 0xc, 0x6c, 4u);
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            u32 res_7 = botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor));
            if (res_7 == 0) {
                botw::abi::call<void>(0x02ddfcbcu, detail::ptrOf(mActor));
                return;
            }
            u16 val_8 = detail::readField<u16>(detail::ptrOf(mActor), 0x1e7c);
            if ((val_8 & 0x10u) != 0u) {
                return;
            }
            detail::setFinished(this);
            return;
        }
    }
}

BOTW_EXPORT(0x02c89b68, &PlayerElectric::calc_);
BOTW_EXPORT(0x02c89e48, &PlayerElectric::loadParams_);
BOTW_EXPORT(0x02c8a914, &PlayerElectric::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c8aa54, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c894e0, &constructActionWithPad<PlayerElectric, 0x101ce214u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
