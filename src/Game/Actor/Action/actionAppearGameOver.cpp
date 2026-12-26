// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppearGameOver.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AppearGameOver::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    const void* mgr = detail::readGlobalPtr(0x1047e650u);
    if (mgr != nullptr) {
        const void* buf = detail::readPtr(mgr, 0x18);
        if (detail::readField<u32>(mgr, 0x14) > 0x30u) {
            buf = detail::fieldPtr(buf, 0xc0);
        }
        if (const void* screen = detail::readPtr(buf, 0x00); screen != nullptr) {
            if (botw::abi::call<u32>(0x03a3e880u, screen) != 0u &&
                botw::abi::call<u32>(0x030740b8u) != 0u) {
                detail::setFinished(this);
                mFlags.set(Flag_Changeable);
            }
            if (detail::readField<u8>(this, 0x18) != 0u)
                return;
            if (botw::abi::call<u32>(0x03073ff0u) == 0u)
                return;
            botw::abi::call<void>(0x02c3e6fcu);
            detail::writeField<u8>(this, 0x18, 1u);
            return;
        }
    }

    if (detail::readField<f32>(this, 0x14) <= detail::readGlobal<f32>(0x1001a758u)) {
        botw::abi::call<void>(0x03073ea0u);
        return;
    }
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x14),
                          detail::readGlobal<f32>(0x1001a768u));
}

void AppearGameOver::loadParams_() { getDynamicParam(&mDelay_d, "Delay"); }

bool AppearGameOver::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875d0u, 0x104875d4u, 0x1001a748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001a738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001a728u>>(type);
}

BOTW_EXPORT(0x020d56a4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020d5744, &AppearGameOver::calc_);
BOTW_EXPORT(0x020d5874, &AppearGameOver::loadParams_);
BOTW_EXPORT(0x020d5e9c, &AppearGameOver::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
