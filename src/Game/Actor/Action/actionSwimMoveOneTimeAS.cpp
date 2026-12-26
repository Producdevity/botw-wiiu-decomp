// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimMoveOneTimeAS.h"

#include "Game/Actor/Action/actionCommon.h"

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

void SwimMoveOneTimeAS::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x024104b8u, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0xa0);
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsIgnoreSameKey_s), 0x0);
    botw::abi::call<void>(0x037946f0u, this, val_1, val_2, 0u, 0u, -1.0f);
}

void SwimMoveOneTimeAS::calc_() {
    botw::abi::call<void>(0x024106e4u, this);
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x0241167c, &SwimMoveOneTimeAS::enter_);
BOTW_EXPORT(0x024116e0, &SwimMoveOneTimeAS::calc_);
BOTW_EXPORT(0x02411730, &SwimMoveOneTimeAS::loadParams_);
BOTW_EXPORT(0x02411678, &SwimMoveOneTimeAS::init_);
BOTW_EXPORT(0x0241172c, &SwimMoveOneTimeAS::leave_);
BOTW_EXPORT(0x0241184c, &SwimMoveOneTimeAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
