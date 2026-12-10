// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerTalk.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PlayerTalk::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490084u, 0x10491128u, 0x101db0f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101db0e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101db0d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101db0c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101db0b0u>>(type);
}

void PlayerTalk::loadParams_() { getDynamicParam(&mGreetingType_d, "GreetingType"); }

void PlayerTalk::leave_() {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
    if (res_1 != 0) {
        u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
        if (res_2 == 0) {
            return;
        }
        botw::abi::call<void>(0x02d7a66cu, detail::ptrOf(mActor));
        return;
    } else {
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
        u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
        if (res_3 == 0) {
            return;
        }
        botw::abi::call<void>(0x02d7a66cu, detail::ptrOf(mActor));
        return;
    }
}

bool PlayerTalk::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ce924c, &PlayerTalk::leave_);
BOTW_EXPORT(0x02ce99dc, &PlayerTalk::isChangeable);
BOTW_EXPORT(0x02ce92c0, &PlayerTalk::loadParams_);
BOTW_EXPORT(0x02ce989c, &PlayerTalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
