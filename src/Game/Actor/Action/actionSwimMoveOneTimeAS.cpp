// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimMoveOneTimeAS.h"

namespace uking::action {

bool SwimMoveOneTimeAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aabcu, 0x1048aac0u, 0x100ad5e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489f20u, 0x10489f1cu, 0x100ad5d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100ad5c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ad5b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ad5a4u>>(type);
}

bool SwimMoveOneTimeAS::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x024104b4u, this, heap);
}
void SwimMoveOneTimeAS::leave_() { botw::abi::tail_call<void>(0x02410decu, this); }

void SwimMoveOneTimeAS::loadParams_() {
    botw::abi::call<void>(0x02410df0u, this);
    getStaticParam(&mIsIgnoreSameKey_s, "IsIgnoreSameKey");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02411730, &SwimMoveOneTimeAS::loadParams_);
BOTW_EXPORT(0x02411678, &SwimMoveOneTimeAS::init_);
BOTW_EXPORT(0x0241172c, &SwimMoveOneTimeAS::leave_);
BOTW_EXPORT(0x0241184c, &SwimMoveOneTimeAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
