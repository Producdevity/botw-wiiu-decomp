// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGrabReady.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerGrabReady::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff10u, 0x10490fb0u, 0x101cf260u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cf250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cf240u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cf230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cf220u>>(type);
}

void PlayerGrabReady::calc_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a8);
    if (val_1 == 0) {
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(1u));
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
        u32 res_3 = botw::abi::call<u32>(0x0370e3bcu, val_2);
        if (res_3 == 0) {
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            return;
        }
        detail::setFinished(this);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        return;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
        if (res_4 != 0) {
            u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
            u32 res_6 = botw::abi::call<u32>(0x0370e3bcu, val_5);
            if (res_6 == 0) {
                botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                return;
            }
            detail::setFinished(this);
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            return;
        } else {
            detail::setFailed(this);
            u32 val_7 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
            u32 res_8 = botw::abi::call<u32>(0x0370e3bcu, val_7);
            if (res_8 == 0) {
                botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                return;
            }
            detail::setFinished(this);
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            return;
        }
    }
}

BOTW_EXPORT(0x02c90bcc, &PlayerGrabReady::calc_);
BOTW_EXPORT(0x02c90f34, &PlayerGrabReady::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c91074, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c909ac, &constructActionWithPad<PlayerGrabReady, 0x101cf298u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
