// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataAddFloat.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

GameDataAddFloat* GameDataAddFloat::construct(GameDataAddFloat* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<GameDataAddFloat*>(detail::allocObject(0x28u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1005d8acu);
    for (s32 off = 0x10; off <= 0x20; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    return self;
}

bool GameDataAddFloat::oneShot_() {
    void* gd_mgr = detail::readGlobalPtr(0x1046d5b0u);
    if (!gd_mgr) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return false;
    }

    const f32 init_val = detail::readGlobal<f32>(0x1005d864u);
    botw::GuestLocal<be<f32>> src_val(init_val);
    botw::GuestLocal<be<f32>> dst_val(init_val);

    void* flag_mgr = detail::readPtr(detail::readPtr(gd_mgr, 0x710), 0x0);
    const u32 flag_byte = static_cast<u32>(detail::readField<u8>(gd_mgr, 0x714));
    if (botw::abi::call<s32>(0x0320fb40u, flag_mgr, src_val.ptr(), &mGameDataFloatSrcName_d,
                             flag_byte, 1u) != 0) {
        void* flag_mgr2 = detail::readPtr(detail::readPtr(gd_mgr, 0x710), 0x0);
        const u32 flag_byte2 = static_cast<u32>(detail::readField<u8>(gd_mgr, 0x714));
        if (botw::abi::call<s32>(0x0320fb40u, flag_mgr2, dst_val.ptr(), &mGameDataFloatDstName_d,
                                 flag_byte2, 1u) != 0) {
            *src_val = static_cast<f32>(*src_val) + static_cast<f32>(*dst_val);
        }
        botw::abi::call<void>(0x032040f0u, gd_mgr, &mGameDataFloatToName_d,
                              static_cast<f32>(*src_val));
    }
    return true;
}

void GameDataAddFloat::loadParams_() {
    getDynamicParam(&mGameDataFloatSrcName_d, "GameDataFloatSrcName");
    getDynamicParam(&mGameDataFloatDstName_d, "GameDataFloatDstName");
    getDynamicParam(&mGameDataFloatToName_d, "GameDataFloatToName");
}

bool GameDataAddFloat::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488eecu, 0x10488ef0u, 0x1005d854u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005d844u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005d834u>>(type);
}

BOTW_EXPORT(0x02233c74, &GameDataAddFloat::construct);
BOTW_EXPORT(0x02233d70, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02233dc4, &GameDataAddFloat::oneShot_);
BOTW_EXPORT(0x02233eb4, &GameDataAddFloat::loadParams_);
BOTW_EXPORT(0x022344e4, &GameDataAddFloat::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
