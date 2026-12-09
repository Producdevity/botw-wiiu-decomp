// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWakeBoardReady.h"

namespace uking::action {

void PlayerWakeBoardReady::loadParams_() {
    getDynamicParam(&mCreateSelf_d, "CreateSelf");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

bool PlayerWakeBoardReady::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900b4u, 0x10491158u, 0x101dcc90u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dcc80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dcc50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dcc40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dcc30u>>(type);
}

bool PlayerWakeBoardReady::isChangeable() const { return false; }

void PlayerWakeBoardReady::leave_() {}

BOTW_EXPORT(0x02cf57d8, &PlayerWakeBoardReady::loadParams_);

BOTW_EXPORT(0x02cf6100, &PlayerWakeBoardReady::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf629c, &PlayerWakeBoardReady::isChangeable);
BOTW_EXPORT(0x02cf62a4, &PlayerWakeBoardReady::leave_);

} // namespace uking::action
