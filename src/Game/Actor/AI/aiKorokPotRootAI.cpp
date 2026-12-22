// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKorokPotRootAI.h"

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

KorokPotRootAI* KorokPotRootAI::construct(KorokPotRootAI* self, const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<KorokPotRootAI*>(kOperatorNew, 0x68u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x101188b4u);
    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u32>(self, 0x28, 0u);
    detail::writeField<u32>(self, 0x2c, 0u);
    for (u32 i = 0; i < 12u; ++i) {
        detail::writeField<u32>(self, static_cast<s32>(0x30u + i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }
    detail::writeField<u8>(self, 0x61, 0u);
    detail::writeField<f32>(self, 0x64, detail::readGlobal<f32>(0x1011884cu));
    detail::writeField<u8>(self, 0x60, 1u);
    return self;
}

bool KorokPotRootAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c804u, 0x1048c808u, 0x1011883cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011882cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011881cu>>(type);
}

bool KorokPotRootAI::init_(sead::Heap* heap) { return true; }

void KorokPotRootAI::leave_() {}

void KorokPotRootAI::loadParams_() {
    getStaticParam(&mCrayLaunchSpeedRate_s, "CrayLaunchSpeedRate");
    getStaticParam(&mCrayLaunchAngularSpeed_s, "CrayLaunchAngularSpeed");
    getMapUnitParam(&mCrayLaunchSpeed_m, "CrayLaunchSpeed");
    getMapUnitParam(&mIsCrayShot_m, "IsCrayShot");
}

BOTW_EXPORT(0x026ed69c, &KorokPotRootAI::construct);
BOTW_EXPORT(0x026ee1c8, &KorokPotRootAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026ed768, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026ed7bc, &KorokPotRootAI::init_);
BOTW_EXPORT(0x026ede44, &KorokPotRootAI::leave_);
BOTW_EXPORT(0x026ede48, &KorokPotRootAI::loadParams_);

} // namespace uking::ai
