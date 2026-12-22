// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataSubInt.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

GameDataSubInt* GameDataSubInt::construct(GameDataSubInt* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<GameDataSubInt*>(detail::allocObject(0x28u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1005e300u);
    for (s32 off = 0x10; off < 0x28; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    return self;
}

bool GameDataSubInt::oneShot_() {
    void* game_data_mgr = detail::readGlobalPtr<u8>(0x1046d5b0u);
    if (!game_data_mgr) {
        botw::abi::call<void>(0x030ea2e0u, this);
        mFlags.set(Flag_Changeable);
        return false;
    }

    botw::GuestLocal<be<s32>> src_val(0);
    botw::GuestLocal<be<s32>> dst_val(0);
    void* holder = detail::readPtr<u8>(game_data_mgr, 0x710);
    u8 flag = detail::readField<u8>(game_data_mgr, 0x714);
    void* int_mgr = detail::readPtr<u8>(holder, 0x0);
    if (botw::abi::call<s32>(0x0320fadcu, int_mgr, src_val.ptr(), &mGameDataIntSrcName_d,
                             static_cast<u32>(flag), 1u) != 0) {
        holder = detail::readPtr<u8>(game_data_mgr, 0x710);
        flag = detail::readField<u8>(game_data_mgr, 0x714);
        int_mgr = detail::readPtr<u8>(holder, 0x0);
        s32 out_val = static_cast<s32>(*src_val);
        if (botw::abi::call<s32>(0x0320fadcu, int_mgr, dst_val.ptr(), &mGameDataIntDstName_d,
                                 static_cast<u32>(flag), 1u) != 0) {
            out_val -= static_cast<s32>(*dst_val);
            *src_val = out_val;
        }
        botw::abi::call<void>(0x0320400cu, game_data_mgr, out_val, &mGameDataIntToName_d);
    }
    return true;
}

void GameDataSubInt::loadParams_() {
    getDynamicParam(&mGameDataIntSrcName_d, "GameDataIntSrcName");
    getDynamicParam(&mGameDataIntDstName_d, "GameDataIntDstName");
    getDynamicParam(&mGameDataIntToName_d, "GameDataIntToName");
}

bool GameDataSubInt::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f24u, 0x10488f28u, 0x1005e2b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005e2a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005e294u>>(type);
}

BOTW_EXPORT(0x02237a48, &GameDataSubInt::construct);
BOTW_EXPORT(0x02237b44, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02237b98, &GameDataSubInt::oneShot_);
BOTW_EXPORT(0x02237c84, &GameDataSubInt::loadParams_);
BOTW_EXPORT(0x022382b4, &GameDataSubInt::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
