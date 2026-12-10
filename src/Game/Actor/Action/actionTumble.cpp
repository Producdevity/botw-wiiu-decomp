// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTumble.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool Tumble::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad34u, 0x1048ad38u, 0x100b3be0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3b98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b3b88u>>(type);
}

void Tumble::leave_() {
    botw::abi::tail_call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x58));
}

BOTW_EXPORT(0x02430664, &Tumble::leave_);
BOTW_EXPORT(0x0243085c, &Tumble::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
