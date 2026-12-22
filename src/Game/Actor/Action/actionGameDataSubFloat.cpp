// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataSubFloat.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct GameDataMgrView {
    BOTW_PAD(0x00, 0x710);
    gptr<gptr<void>> mFlagMgr;
    u8 mFlag714;
};
BOTW_CHECK_OFFSET(GameDataMgrView, mFlagMgr, 0x710);
BOTW_CHECK_OFFSET(GameDataMgrView, mFlag714, 0x714);

struct FloatPair {
    be<f32> mSrc{};
    be<f32> mDst{};
};
BOTW_CHECK_OFFSET(FloatPair, mSrc, 0x00);
BOTW_CHECK_OFFSET(FloatPair, mDst, 0x04);

} // namespace

GameDataSubFloat* GameDataSubFloat::construct(GameDataSubFloat* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<GameDataSubFloat*>(detail::allocObject(0x28u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1005e194u);
    for (s32 off = 0x10; off <= 0x20; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    return self;
}

bool GameDataSubFloat::oneShot_() {
    auto* gdMgr = detail::readGlobalPtr<GameDataMgrView>(0x1046d5b0u);
    if (!gdMgr) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return false;
    }

    const f32 init_val = detail::readGlobal<f32>(0x1005e14cu);
    botw::GuestLocal<FloatPair> vals;
    vals->mSrc = init_val;
    vals->mDst = init_val;

    if (botw::abi::call<u32>(0x0320fb40u, detail::ptrOf(*detail::ptrOf(gdMgr->mFlagMgr)),
                             &vals->mSrc, &mGameDataFloatSrcName_d,
                             static_cast<u32>(gdMgr->mFlag714), 1u) != 0u) {
        f32 result = static_cast<f32>(vals->mSrc);
        if (botw::abi::call<u32>(0x0320fb40u, detail::ptrOf(*detail::ptrOf(gdMgr->mFlagMgr)),
                                 &vals->mDst, &mGameDataFloatDstName_d,
                                 static_cast<u32>(gdMgr->mFlag714), 1u) != 0u) {
            result = result - static_cast<f32>(vals->mDst);
            vals->mSrc = result;
        }
        botw::abi::call<void>(0x032040f0u, gdMgr, &mGameDataFloatToName_d, result);
    }
    return true;
}

void GameDataSubFloat::loadParams_() {
    getDynamicParam(&mGameDataFloatSrcName_d, "GameDataFloatSrcName");
    getDynamicParam(&mGameDataFloatDstName_d, "GameDataFloatDstName");
    getDynamicParam(&mGameDataFloatToName_d, "GameDataFloatToName");
}

bool GameDataSubFloat::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f1cu, 0x10488f20u, 0x1005e13cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005e12cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005e11cu>>(type);
}

BOTW_EXPORT(0x0223711c, &GameDataSubFloat::construct);
BOTW_EXPORT(0x02237218, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0223726c, &GameDataSubFloat::oneShot_);
BOTW_EXPORT(0x0223735c, &GameDataSubFloat::loadParams_);
BOTW_EXPORT(0x0223798c, &GameDataSubFloat::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
