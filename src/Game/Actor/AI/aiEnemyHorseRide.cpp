#include "Game/Actor/AI/aiEnemyHorseRide.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100ec050u>;
using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x100ec0e8u>;

struct ActorLinkLocal {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0C);

struct Matrix34Raw {
    be<f32> m[12]{};
};
BOTW_CHECK_SIZE(Matrix34Raw, 0x30);

struct HorseRideElemView {
    BOTW_PAD(0x0, 0x40);
    u8 mSub40[0x40];
    be<f32> mDeg80;
};
BOTW_CHECK_OFFSET(HorseRideElemView, mSub40, 0x40);
BOTW_CHECK_OFFSET(HorseRideElemView, mDeg80, 0x80);

struct HorseRideHolderView {
    BOTW_PAD(0x0, 0x240);
    be<u32> mCount;
    gptr<gptr<HorseRideElemView>> mBuf;
};
BOTW_CHECK_OFFSET(HorseRideHolderView, mCount, 0x240);
BOTW_CHECK_OFFSET(HorseRideHolderView, mBuf, 0x244);

struct HorseRideSub39CView {
    BOTW_PAD(0x0, 0x78);
    gptr<HorseRideHolderView> mHolder;
};
BOTW_CHECK_OFFSET(HorseRideSub39CView, mHolder, 0x78);

struct HorseRideActorView {
    BOTW_PAD(0x0, 0x1f8);
    u8 mMtx[0x30];
    BOTW_PAD(0x228, 0x174);
    gptr<HorseRideSub39CView> mSub39C;
};
BOTW_CHECK_OFFSET(HorseRideActorView, mMtx, 0x1f8);
BOTW_CHECK_OFFSET(HorseRideActorView, mSub39C, 0x39c);

struct HorseRidePosView {
    BOTW_PAD(0x0, 0x204);
    be<f32> mPosX;
    BOTW_PAD(0x208, 0xc);
    be<f32> mPosY;
    BOTW_PAD(0x218, 0xc);
    be<f32> mPosZ;
};
BOTW_CHECK_OFFSET(HorseRidePosView, mPosX, 0x204);
BOTW_CHECK_OFFSET(HorseRidePosView, mPosY, 0x214);
BOTW_CHECK_OFFSET(HorseRidePosView, mPosZ, 0x224);

struct HorseRideLinkView {
    be<u32> mVal00;
    BOTW_PAD(0x4, 0x4);
    u8 mSub08[0x4];
};
BOTW_CHECK_OFFSET(HorseRideLinkView, mVal00, 0x0);
BOTW_CHECK_OFFSET(HorseRideLinkView, mSub08, 0x8);

struct HorseRideMoverView {
    BOTW_PAD(0x0, 0x198);
    u8 mLock198[0xa0];
    sead::Vector3f mVec238;
};
BOTW_CHECK_OFFSET(HorseRideMoverView, mLock198, 0x198);
BOTW_CHECK_OFFSET(HorseRideMoverView, mVec238, 0x238);

} // namespace

bool EnemyHorseRide::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x032dd818u, this, heap);
}

void EnemyHorseRide::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025b6424u, this);
    auto* actor = reinterpret_cast<HorseRideActorView*>(rawPtr(mActor));
    botw::abi::call<void>(0x032dd830u, this, params);

    if (void* obj = virtualCall<void*>(actor, 0xe8u, 126u); obj != nullptr) {
        virtualCall<void>(obj, 0x1cu, 10u, 4u, mSlotA0);
        virtualCall<void>(obj, 0x1cu, 10u, 1u, mSlotB4);
        virtualCall<void>(obj, 0x1cu, 10u, 5u, mSlotC8);
    }

    botw::abi::call<void>(0x029539a8u, actor);

    if (auto* mover = virtualCall<HorseRideMoverView*>(actor, 0xe8u, 44u); mover != nullptr) {
        if (const auto* link = virtualCall<const HorseRideLinkView*>(actor, 0xe8u, 129u);
            link != nullptr) {
            void* proc = botw::abi::call<void*>(0x0378de50u, link->mSub08, 0u,
                                                static_cast<u32>(link->mVal00));
            auto* horse =
                dynamicCast<ActorTypeNode>(reinterpret_cast<HorseRidePosView*>(proc), 0xe8u);
            if (horse != nullptr) {
                if (void* horse_mover = virtualCall<void*>(horse, 0xe8u, 44u);
                    horse_mover != nullptr) {
                    botw::GuestLocal<sead::Vector3f> hpos;
                    hpos->x = horse->mPosX;
                    hpos->y = horse->mPosY;
                    hpos->z = horse->mPosZ;

                    botw::GuestLocal<Matrix34Raw> inv_mtx;
                    botw::abi::call<void>(
                        0x03c6ff74u, reinterpret_cast<HorseRideActorView*>(rawPtr(mActor))->mMtx,
                        inv_mtx.ptr());

                    botw::GuestLocal<sead::Vector3f> local_pos;
                    botw::abi::call<void>(0x03c6fdb4u, inv_mtx.ptr(), hpos.ptr(), local_pos.ptr());

                    const f32 lx = local_pos->x;
                    const f32 ly = local_pos->y;
                    const f32 lz = local_pos->z;
                    if (lx == lx && ly == ly && lz == lz) {
                        botw::abi::call<void>(0x030bb668u, mover->mLock198);
                        mover->mVec238.x = lx;
                        mover->mVec238.y = ly;
                        mover->mVec238.z = lz;
                        botw::abi::call<void>(0x030bb69cu, mover->mLock198);
                    }
                    botw::abi::call<void>(0x0347145cu, mover, horse_mover);
                }
            }
        }
    }

    if (void* look = botw::abi::call<void*>(0x0294c4acu, actor); look != nullptr) {
        auto* holder = rawPtr(rawPtr(actor->mSub39C)->mHolder);
        const auto* elem =
            rawPtr(rawPtr(holder->mBuf)[static_cast<u32>(holder->mCount) > 54u ? 54u : 0u]);
        botw::GuestLocal<be<s32>> idx(botw::abi::call<s32>(0x0318d85cu, look, elem->mSub40));
        if (static_cast<s32>(*idx) >= 0) {
            botw::GuestLocal<be<f32>> rad(static_cast<f32>(elem->mDeg80) * 0.01745329238474369f);
            botw::abi::call<void>(0x0318e4a0u, look, rad.ptr(), idx.ptr());
            *rad = static_cast<f32>(elem->mDeg80) * 0.01745329238474369f;
            botw::abi::call<void>(0x0318e3a8u, look, rad.ptr(), idx.ptr());
        }
    }
}

void EnemyHorseRide::leave_() {
    botw::abi::call<void>(0x032ddb44u, this);
    auto* actor = rawPtr(mActor);

    if (void* obj = virtualCall<void*>(actor, 0xE8u, 126)) {
        virtualCall<void>(obj, 0x1Cu, 11, &fieldAt<u8>(this, 0xA0));
        virtualCall<void>(obj, 0x1Cu, 11, &fieldAt<u8>(this, 0xB4));
        virtualCall<void>(obj, 0x1Cu, 11, &fieldAt<u8>(this, 0xC8));
    }

    botw::abi::call<void>(0x025b6978u, this);
    botw::abi::call<void>(0x02953a00u, actor);

    if (void* mover = virtualCall<void*>(actor, 0xE8u, 44)) {
        const auto& zero_vec = botw::global_at<sead::Vector3f, 0x10549dd0u>();
        const f32 zx = zero_vec.x;
        const f32 zy = zero_vec.y;
        const f32 zz = zero_vec.z;
        if (zx == zx && zy == zy && zz == zz) {
            void* lock = &fieldAt<u8>(mover, 0x198);
            botw::abi::call<void>(0x030bb668u, lock);
            fieldAt<be<f32>>(mover, 0x23C) = zy;
            fieldAt<be<f32>>(mover, 0x240) = zz;
            fieldAt<be<f32>>(mover, 0x238) = zx;
            botw::abi::call<void>(0x030bb69cu, lock);
        }
        botw::abi::call<void>(0x034715b4u, mover);
    }

    if (void* look = botw::abi::call<void*>(0x0294c4acu, actor)) {
        botw::abi::call<void>(0x0318ec58u, look);
        botw::abi::call<void>(0x0318eb90u, look);
    }

    if (void* enemy = dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xE8u)) {
        fieldAt<be<u32>>(enemy, 0xA0C) =
            static_cast<u32>(fieldAt<be<u32>>(enemy, 0xA0C)) & ~0x00002000u;
    }
}

bool EnemyHorseRide::handleMessage_(const ksys::Message* message) {
    if (*virtualCall<const be<u32>*>(message, 0x00u, 3) == 0x03000003u)
        virtualCall<void>(this, 0x0Cu, 33);
    return false;
}

bool EnemyHorseRide::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd20u, 0x1048bd24u, 0x100ec088u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bd18u, 0x1048bd1cu, 0x100ec040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ec030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ec020u>>(type);
}

BOTW_EXPORT(0x025b6420, &EnemyHorseRide::init_);
BOTW_EXPORT(0x025b66cc, &EnemyHorseRide::enter_);
BOTW_EXPORT(0x025b6d08, &EnemyHorseRide::leave_);
BOTW_EXPORT(0x025b6f74, &EnemyHorseRide::handleMessage_);
BOTW_EXPORT(0x025b756c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025b75a8, &aiPostLeave);
BOTW_EXPORT(0x025b75b4, &EnemyHorseRide::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
