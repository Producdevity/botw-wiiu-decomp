// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataAddInt.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

GameDataAddInt* GameDataAddInt::construct(GameDataAddInt* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<GameDataAddInt*>(detail::allocObject(0x28u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1005da18u);
    for (s32 off = 0x10; off <= 0x20; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    return self;
}

bool GameDataAddInt::oneShot_() {
    void* mgr = detail::readGlobalPtr(0x1046d5b0u);
    if (!mgr) {
        detail::setFailed(this);
        mFlags.set(ksys::act::ai::ActionBase::Flag_Changeable);
        return false;
    }

    botw::GuestLocal<be<s32>> src_val(0);
    botw::GuestLocal<be<s32>> dst_val(0);
    void* flag_mgr = detail::readPtr(detail::readPtr(mgr, 0x710), 0);
    const u8 flag714 = detail::readField<u8>(mgr, 0x714);
    if (botw::abi::call<s32>(0x0320fadcu, flag_mgr, src_val.ptr(), &mGameDataIntSrcName_d,
                             static_cast<u32>(flag714), 1u) != 0) {
        void* dst_flag_mgr = detail::readPtr(detail::readPtr(mgr, 0x710), 0);
        const u8 dst_flag714 = detail::readField<u8>(mgr, 0x714);
        if (botw::abi::call<s32>(0x0320fadcu, dst_flag_mgr, dst_val.ptr(), &mGameDataIntDstName_d,
                                 static_cast<u32>(dst_flag714), 1u) != 0) {
            *src_val = static_cast<s32>(*src_val) + static_cast<s32>(*dst_val);
        }
        botw::abi::call<void>(0x0320400cu, mgr, static_cast<s32>(*src_val), &mGameDataIntToName_d);
    }
    return true;
}

void GameDataAddInt::loadParams_() {
    getDynamicParam(&mGameDataIntSrcName_d, "GameDataIntSrcName");
    getDynamicParam(&mGameDataIntDstName_d, "GameDataIntDstName");
    getDynamicParam(&mGameDataIntToName_d, "GameDataIntToName");
}

bool GameDataAddInt::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ef4u, 0x10488ef8u, 0x1005d9ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005d9bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005d9acu>>(type);
}

BOTW_EXPORT(0x022345a0, &GameDataAddInt::construct);
BOTW_EXPORT(0x0223469c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022346f0, &GameDataAddInt::oneShot_);
BOTW_EXPORT(0x022347dc, &GameDataAddInt::loadParams_);
BOTW_EXPORT(0x02234e0c, &GameDataAddInt::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
