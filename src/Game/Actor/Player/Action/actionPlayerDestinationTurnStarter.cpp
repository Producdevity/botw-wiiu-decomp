// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDestinationTurnStarter.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PlayerDestinationTurnStarter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fed4u, 0x10490f78u, 0x101cd34cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cd33cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cd31cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cd30cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cd2fcu>>(type);
}

void PlayerDestinationTurnStarter::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x02d4db2cu, detail::ptrOf(mActor),
                                     detail::fieldPtr(this, 0x14), 0xffffffffu, 0xffffffffu, -1.0f);
    if (res_1 == 0) {
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x114);
    if (res_2 == 0) {
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        return;
    }
    detail::setFinished(this);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02c83e2c, &PlayerDestinationTurnStarter::calc_);
BOTW_EXPORT(0x02c84298, &PlayerDestinationTurnStarter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
