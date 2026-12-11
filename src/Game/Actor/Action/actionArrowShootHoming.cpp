// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArrowShootHoming.h"

#include "Game/Actor/Action/actionCommon.h"
#include <cstring>

namespace uking::action {

namespace {

struct HomingMatrix34f {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(HomingMatrix34f, 0x30);

struct HomingActorView {
    BOTW_PAD(0x00, 0x1f8);
    HomingMatrix34f mMtx{};
};
BOTW_CHECK_OFFSET(HomingActorView, mMtx, 0x1f8);

struct HomingLinkView {
    gptr<void> mMgr{};
    be<s32> mId{};
    be<u8> mByte08{};
    u8 pad09[3]{};
};
BOTW_CHECK_OFFSET(HomingLinkView, mId, 0x04);
BOTW_CHECK_OFFSET(HomingLinkView, mByte08, 0x08);

struct HomingProcLock {
    be<u8> flag00{};
    u8 pad01[3]{};
    be<u32> field04{};
    be<u8> flag08{};
    u8 pad09[3]{};
};
BOTW_CHECK_SIZE(HomingProcLock, 0x0c);

} // namespace

void ArrowShootHoming::loadParams_() {
    botw::abi::call<void>(0x020e29acu, this); // uking::action::ArrowShootMove::loadParams_
    getStaticParam(&mSubAngMax_s, "SubAngMax");
    getStaticParam(&mHomingRate_s, "HomingRate");
    getStaticParam(&mNearDist_s, "NearDist");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getDynamicParam(&mHomingTargetPos_d, "HomingTargetPos");
}

bool ArrowShootHoming::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104876acu, 0x104876a8u, 0x1001c924u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876a4u, 0x104876a0u, 0x1001c904u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001c8f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001c8e4u>>(type);
}

void ArrowShootHoming::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x020e3f5cu, this, params);
    mVec108.x = mVec94.x;
    mVec108.y = mVec94.y;
    mVec108.z = mVec94.z;
    mField144 = 0u;

    if (botw::abi::call<u32>(0x0378da88u, detail::ptrOf(mTargetActor_d)) == 0u) {
        return;
    }

    botw::GuestLocal<HomingProcLock> lock;
    lock->flag00 = 0;
    lock->field04 = 0u;
    lock->flag08 = 0;

    auto* link = reinterpret_cast<HomingLinkView*>(detail::ptrOf(mTargetActor_d));
    if (static_cast<s32>(link->mId) != -1) {
        auto* mtx_lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link->mMgr));
        auto* proc = botw::abi::call<void*>(0x0378d8dcu, detail::ptrOf(link->mMgr),
                                            static_cast<s32>(link->mId),
                                            static_cast<u32>(static_cast<u8>(link->mByte08)));
        if (proc != nullptr) {
            auto* rtti_guard = detail::globalPtr<be<u32>>(0x10485cd8u);
            auto* rtti_slot = detail::globalPtr<be<u32>>(0x10485cdcu);
            if (static_cast<u32>(*rtti_guard) == 0u) {
                *rtti_guard = 1u;
                *rtti_slot = 0x1001c914u;
            }
            if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, rtti_slot) == 0u) {
                proc = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, lock.ptr(), proc);
        }
        if (mtx_lock != nullptr) {
            botw::abi::call<void>(0x030bb69cu, mtx_lock);
        }
    } else {
        botw::abi::call<void>(0x031f9dc0u, lock.ptr(), nullptr);
    }

    auto* target_mtx = botw::abi::call<HomingMatrix34f*>(0x030e3a9cu, lock.ptr());
    botw::GuestLocal<HomingMatrix34f> copy_mtx;
    std::memcpy(copy_mtx.ptr(), target_mtx, sizeof(HomingMatrix34f));
    botw::GuestLocal<HomingMatrix34f> inv_mtx;
    botw::abi::call<void>(0x03c6ff74u, copy_mtx.ptr(), inv_mtx.ptr());

    auto* actor = reinterpret_cast<HomingActorView*>(detail::ptrOf(mActor));
    botw::GuestLocal<HomingMatrix34f> self_mtx;
    std::memcpy(self_mtx.ptr(), &actor->mMtx, sizeof(HomingMatrix34f));
    const auto* target_pos = detail::ptrOf(mHomingTargetPos_d);
    self_mtx->m[0][3] = target_pos->x;
    self_mtx->m[1][3] = target_pos->y;
    self_mtx->m[2][3] = target_pos->z;

    botw::abi::call<void>(0x03c6fe90u, inv_mtx.ptr(), self_mtx.ptr(), mMtx114);
    botw::abi::call<void>(0x031f9d70u, lock.ptr(), 2);
}

void ArrowShootHoming::calc_() { botw::abi::tail_call<void>(0x020e45dcu, this); }

BOTW_EXPORT(0x020e1340, &ArrowShootHoming::enter_);
BOTW_EXPORT(0x020e1534, &ArrowShootHoming::calc_);
BOTW_EXPORT(0x020e1538, &ArrowShootHoming::loadParams_);

BOTW_EXPORT(0x020e2600, &ArrowShootHoming::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
