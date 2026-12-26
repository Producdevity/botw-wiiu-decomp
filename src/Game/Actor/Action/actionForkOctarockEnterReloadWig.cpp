// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkOctarockEnterReloadWig.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkOctarockEnterReloadWig::leave_() {
    if (detail::readField<u8>(this, 0x1c) == 0u && detail::readField<s32>(this, 0x34) == 3) {
        void* target = detail::readPtr(detail::readPtr(this, 0x18), 0);
        if (detail::readGlobal<u32>(0x10488cc8u) == 0u) {
            detail::writeGlobal<u32>(0x10488cc8u, 1u);
            detail::writeGlobal<u32>(0x10488cccu, 0x10057788u);
        }
        if (target != nullptr &&
            detail::vcallAt<u32>(target, 0x00, 0x0c, detail::globalPtr(0x10488cccu)) != 0u) {
            botw::abi::call<void>(0x02b444e4u, target);
        }
        detail::writeField<u8>(this, 0x1c, 1u);
    }
    detail::vcallAt<void>(detail::fieldPtr(this, 0x20), 0x08, 0x54);
    botw::abi::call<void>(0x0221da18u, this);
}

bool ForkOctarockEnterReloadWig::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488cd0u, 0x10488cd4u, 0x10057798u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10057778u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10057768u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10057758u>>(type);
}

void ForkOctarockEnterReloadWig::calc_() {
    enum LoadState : u32 { LoadState_Done = 3, LoadState_Failed = 4 };
    constexpr actor::RuntimeType kWigType{0x10488cc8u, 0x10488cccu, 0x10057788u};
    constexpr s32 kUpdate = 0x4c;
    botw::abi::call<void>(0x0221da14u, this);
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u)
        return;
    auto* loader = detail::fieldPtr(this, 0x20);
    detail::vcallAt<void>(loader, 0x08, kUpdate);
    botw::abi::call<void>(0x02443b38u, loader);
    if (mIsReloaded == 0u && mLoadState == LoadState_Done) {
        if (auto* wig = actor::dynamicCast<void, kWigType, 0x00>(detail::ptrOf(*mWig_a)))
            botw::abi::call<void>(0x02b444e4u, wig);
        mIsReloaded = 1;
        botw::abi::call<void>(0x0221da90u, this);
    } else if (mLoadState == LoadState_Failed) {
        detail::setFailed(this);
    }
}

BOTW_EXPORT(0x02219120, &ForkOctarockEnterReloadWig::leave_);
BOTW_EXPORT(0x02219374, &ForkOctarockEnterReloadWig::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02218fe0, &ForkOctarockEnterReloadWig::calc_);

} // namespace uking::action
