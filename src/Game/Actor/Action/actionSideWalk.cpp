// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSideWalk.h"

namespace uking::action {

bool SideWalk::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a66cu, 0x1048a670u, 0x1009f148u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a650u, 0x1048a64cu, 0x1009f138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x1009f128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1009f118u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009f108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009f0f8u>>(type);
}

BOTW_EXPORT(0x023b8944, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023b64ecu>);
BOTW_EXPORT(0x023b8b48, &SideWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
