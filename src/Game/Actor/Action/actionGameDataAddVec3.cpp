// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataAddVec3.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct GameDataMgrView {
    BOTW_PAD(0x00, 0x710);
    gptr<gptr<void>> mFlagMgr;
    u8 mFlag714;
};
BOTW_CHECK_OFFSET(GameDataMgrView, mFlagMgr, 0x710);
BOTW_CHECK_OFFSET(GameDataMgrView, mFlag714, 0x714);

struct Vec3Pair {
    sead::Vector3f mSrc{};
    sead::Vector3f mDst{};
};
BOTW_CHECK_OFFSET(Vec3Pair, mSrc, 0x00);
BOTW_CHECK_OFFSET(Vec3Pair, mDst, 0x0c);

} // namespace

bool GameDataAddVec3::oneShot_() {
    auto* gdMgr = detail::readGlobalPtr<GameDataMgrView>(0x1046d5b0u);
    if (!gdMgr) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return false;
    }

    const auto* zero = detail::globalPtr<sead::Vector3f>(0x10549dd0u);
    botw::GuestLocal<Vec3Pair> vecs;
    vecs->mSrc = *zero;
    vecs->mDst = *zero;

    if (botw::abi::call<u32>(0x0320fcd0u, detail::ptrOf(*detail::ptrOf(gdMgr->mFlagMgr)),
                             &vecs->mSrc, &mGameDataVec3fSrcName_d,
                             static_cast<u32>(gdMgr->mFlag714), 1u) != 0u) {
        if (botw::abi::call<u32>(0x0320fcd0u, detail::ptrOf(*detail::ptrOf(gdMgr->mFlagMgr)),
                                 &vecs->mDst, &mGameDataVec3fDstName_d,
                                 static_cast<u32>(gdMgr->mFlag714), 1u) != 0u) {
            vecs->mSrc.x = static_cast<f32>(vecs->mSrc.x) + static_cast<f32>(vecs->mDst.x);
            vecs->mSrc.y = static_cast<f32>(vecs->mSrc.y) + static_cast<f32>(vecs->mDst.y);
            vecs->mSrc.z = static_cast<f32>(vecs->mSrc.z) + static_cast<f32>(vecs->mDst.z);
        }
        botw::abi::call<void>(0x032043b4u, gdMgr, &vecs->mSrc, &mGameDataVec3fToName_d);
    }
    return true;
}

void GameDataAddVec3::loadParams_() {
    getDynamicParam(&mGameDataVec3fSrcName_d, "GameDataVec3fSrcName");
    getDynamicParam(&mGameDataVec3fDstName_d, "GameDataVec3fDstName");
    getDynamicParam(&mGameDataVec3fToName_d, "GameDataVec3fToName");
}

bool GameDataAddVec3::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488efcu, 0x10488f00u, 0x1005db38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005db28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005db18u>>(type);
}

BOTW_EXPORT(0x02234fc4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02235018, &GameDataAddVec3::oneShot_);
BOTW_EXPORT(0x02235138, &GameDataAddVec3::loadParams_);
BOTW_EXPORT(0x02235768, &GameDataAddVec3::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
