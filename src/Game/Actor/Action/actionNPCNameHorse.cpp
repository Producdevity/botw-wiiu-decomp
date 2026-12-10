// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCNameHorse.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool NPCNameHorse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d80u, 0x10489d84u, 0x100847c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100847b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100847a4u>>(type);
}

void NPCNameHorse::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
    detail::writeField<u32>(this, 0x14, static_cast<u32>(0xffffffffu));
    detail::writeField<u8>(this, 0x11, static_cast<u8>(0u));
}

BOTW_EXPORT(0x0231b01c, &NPCNameHorse::enter_);
BOTW_EXPORT(0x0231afc8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231b814, &NPCNameHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
