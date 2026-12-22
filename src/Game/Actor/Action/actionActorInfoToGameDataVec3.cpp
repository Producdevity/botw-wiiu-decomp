// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionActorInfoToGameDataVec3.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

ActorInfoToGameDataVec3* ActorInfoToGameDataVec3::construct(ActorInfoToGameDataVec3* self,
                                                            const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<ActorInfoToGameDataVec3*>(
            0x0308e578u, static_cast<u32>(sizeof(ActorInfoToGameDataVec3)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x10014d60u);
    for (s32 off = 0x10; off <= 0x28; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
#if !BOTW_GUEST_LAYOUT
    self->mActorName_d.mStringTop = "";
    self->mUniqueName_d.mStringTop = "";
    self->mGameDataVec3fToName_d.mStringTop = "";
    self->mParameterName_d.mStringTop = "";
#endif
    return self;
}

void ActorInfoToGameDataVec3::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mGameDataVec3fToName_d, "GameDataVec3fToName");
    getDynamicParam(&mParameterName_d, "ParameterName");
}

bool ActorInfoToGameDataVec3::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487274u, 0x10487278u, 0x10014ce4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10014cd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10014cc4u>>(type);
}

BOTW_EXPORT(0x020b2640, &ActorInfoToGameDataVec3::construct);
BOTW_EXPORT(0x020b275c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b3658, &ActorInfoToGameDataVec3::loadParams_);
BOTW_EXPORT(0x020b3e10, &ActorInfoToGameDataVec3::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
