// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCMakeArtifact.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool NPCMakeArtifact::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d60u, 0x10489d64u, 0x10084380u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10084360u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10084350u>>(type);
}

bool NPCMakeArtifact::init_(sead::Heap* heap) {
    void* ptr_1 = detail::readPtr(detail::ptrOf(mActor), 0x39c);
    u32 val_2 = detail::readField<u32>(ptr_1, 0xb0);
    botw::abi::call<void>(0x02e4ab78u, detail::fieldPtr(this, 0x10), val_2, heap);
    return true;
}

BOTW_EXPORT(0x0231982c, &NPCMakeArtifact::init_);
BOTW_EXPORT(0x02319d9c, &NPCMakeArtifact::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
