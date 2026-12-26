// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAwarenessShareOnePartsASPlay.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

AwarenessShareOnePartsASPlay*
AwarenessShareOnePartsASPlay::construct(AwarenessShareOnePartsASPlay* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AwarenessShareOnePartsASPlay*>(detail::allocObject(0x70u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02344874u, self, arg);
    detail::setVtable(self, 0xc, 0x1001f6b4u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);

    const u32 actor_raw = detail::readField<u32>(self, 0x0);
    detail::writeGuestPtr(self, 0x2c, actor_raw + 0x3d4u);
    detail::writeField<u32>(self, 0x30, 0x08000006u);
    detail::writeField<u8>(self, 0x34, 0u);
    detail::setVtable(self, 0x38, 0x1001f624u);
    detail::setVtable(self, 0x38, 0x1001f63cu);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x3c));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x48));
    detail::writeField<u32>(self, 0x54, 0x7fffffffu);
    detail::writeField<u32>(self, 0x58, 0u);
    detail::writeField<u32>(self, 0x5c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x60, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x64, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u8>(self, 0x68, 0u);
    detail::writeField<u32>(self, 0x6c, 0u);
    return self;
}

bool AwarenessShareOnePartsASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104877c4u, 0x104877c8u, 0x1001f654u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x1001f604u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1001f5f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1001f5e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1001f5d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001f5c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001f5b4u>>(type);
}

void AwarenessShareOnePartsASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02344914u, this, params);
}
void AwarenessShareOnePartsASPlay::calc_() { botw::abi::tail_call<void>(0x0234498cu, this); }

void AwarenessShareOnePartsASPlay::loadParams_() {
    botw::abi::call<void>(0x02344994u, this);
    getStaticParam(&mPartsKey_s, "PartsKey");
}

bool AwarenessShareOnePartsASPlay::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x020f6d18, &AwarenessShareOnePartsASPlay::construct);
BOTW_EXPORT(0x020f7428, &AwarenessShareOnePartsASPlay::isFinished);
BOTW_EXPORT(0x020f7110, &AwarenessShareOnePartsASPlay::loadParams_);
BOTW_EXPORT(0x020f6f54, &AwarenessShareOnePartsASPlay::enter_);
BOTW_EXPORT(0x020f6f58, &AwarenessShareOnePartsASPlay::calc_);
BOTW_EXPORT(0x020f7478, &AwarenessShareOnePartsASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
