// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKorokGoalTimerRootAI.h"
#include "Game/Actor/AI/aiGuest.h"

#include <cmath>

namespace uking::ai {

namespace {

struct KorokActorPosView {
    BOTW_PAD(0x0, 0x204);
    be<f32> mPosX;
    BOTW_PAD(0x208, 0xc);
    be<f32> mPosY;
    BOTW_PAD(0x218, 0xc);
    be<f32> mPosZ;
};
BOTW_CHECK_OFFSET(KorokActorPosView, mPosX, 0x204);
BOTW_CHECK_OFFSET(KorokActorPosView, mPosY, 0x214);
BOTW_CHECK_OFFSET(KorokActorPosView, mPosZ, 0x224);

struct KorokMtxView {
    BOTW_PAD(0x0, 0xc);
    be<f32> mPosX;
    BOTW_PAD(0x10, 0xc);
    be<f32> mPosY;
    BOTW_PAD(0x20, 0xc);
    be<f32> mPosZ;
};
BOTW_CHECK_OFFSET(KorokMtxView, mPosX, 0xc);
BOTW_CHECK_OFFSET(KorokMtxView, mPosY, 0x1c);
BOTW_CHECK_OFFSET(KorokMtxView, mPosZ, 0x2c);

struct KorokMapObjView {
    BOTW_PAD(0x0, 0x38);
    sead::Vector3f mPos;
};
BOTW_CHECK_OFFSET(KorokMapObjView, mPos, 0x38);

struct KorokActorLink {
    u8 mFlag0{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(KorokActorLink, 0xc);

} // namespace

void KorokGoalTimerRootAI::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const auto* actor = reinterpret_cast<const KorokActorPosView*>(rawPtr(mActor));
    mActorPos.x = actor->mPosX;
    mActorPos.y = actor->mPosY;
    mActorPos.z = actor->mPosZ;

    botw::GuestLocal<KorokActorLink> link;
    link->mFlag0 = 0u;
    link->mActor = nullptr;
    link->mFlag8 = 0u;

    const char* block_name = rodataStr<0x10118480u>("FldObj_KorokStartingBlock_A_01");
    const char* empty_str = rodataStr<0x10118464u>("");
    {
        botw::GuestLocal<sead::SafeString> key(block_name);
        botw::abi::call<void>(0x0339a314u, link.ptr(), actor, key.ptr());
    }

    const KorokMapObjView* start_obj = nullptr;
    {
        botw::GuestLocal<sead::SafeString> key(block_name);
        botw::GuestLocal<sead::SafeString> sub(empty_str);
        start_obj = botw::abi::call<const KorokMapObjView*>(0x0339a630u, rawPtr(mActor), key.ptr(),
                                                            sub.ptr(), 0u);
    }

    if (rawPtr(link->mActor) != nullptr) {
        const auto* mtx = botw::abi::call<const KorokMtxView*>(0x030e3a9cu, link.ptr());
        mStartPos.x = mtx->mPosX;
        mStartPos.y = mtx->mPosY;
        mStartPos.z = mtx->mPosZ;
    } else if (start_obj != nullptr) {
        mStartPos.x = start_obj->mPos.x;
        mStartPos.y = start_obj->mPos.y;
        mStartPos.z = start_obj->mPos.z;
    }

    const auto* actor2 = reinterpret_cast<const KorokActorPosView*>(rawPtr(mActor));
    const f32 y_off = botw::global_at<be<f32>, 0x104df408u>();
    const f32 gx = actor2->mPosX;
    const f32 gy = static_cast<f32>(actor2->mPosY) + y_off;
    const f32 gz = actor2->mPosZ;

    botw::GuestLocal<sead::Vector3f> diff;
    diff->x = gx - static_cast<f32>(mStartPos.x);
    diff->y = gy - static_cast<f32>(mStartPos.y);
    diff->z = gz - static_cast<f32>(mStartPos.z);

    const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, diff.ptr());
    const f32 t = std::fma(0.11013215780258179f, dist - 16.0f, 10.0f);

    mDist = dist;
    mSpeed = dist / t;
    mGoalTimer = (static_cast<f32>(*rawPtr(mGoalCountLimit_m)) - t) - 15.0f;
    mElapsed = 0.0f;
    mFlag13C = 0u;
    mFlag13D = 0u;
    mFlag13E = 0u;
    mFlag13F = 0u;
    mFlag140 = 0u;
    mFlag141 = 1u;
    mFlag142 = 0u;
    mState158 = 0u;
    mFlag188 = 0u;
    mGoalPos.x = gx;
    mGoalPos.y = gy;
    mGoalPos.z = gz;

    const KorokMapObjView* ground_obj = nullptr;
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10118468u>("Npc_HiddenKorokGround"));
        botw::GuestLocal<sead::SafeString> sub(empty_str);
        ground_obj = botw::abi::call<const KorokMapObjView*>(0x0339a630u, rawPtr(mActor), key.ptr(),
                                                             sub.ptr(), 0u);
    }

    if (ground_obj != nullptr) {
        mKorokPos.x = ground_obj->mPos.x;
        mKorokPos.y = ground_obj->mPos.y;
        mKorokPos.z = ground_obj->mPos.z;
    } else {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x101184a0u>("Npc_HiddenKorokFly"));
        botw::GuestLocal<sead::SafeString> sub(empty_str);
        const auto* fly_obj = botw::abi::call<const KorokMapObjView*>(0x0339a630u, rawPtr(mActor),
                                                                      key.ptr(), sub.ptr(), 0u);
        if (fly_obj != nullptr) {
            mKorokPos.x = fly_obj->mPos.x;
            mKorokPos.y = static_cast<f32>(fly_obj->mPos.y) - 1.5f;
            mKorokPos.z = fly_obj->mPos.z;
        }
    }

    botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
}

bool KorokGoalTimerRootAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c7f8u, 0x1048c7f4u, 0x10118254u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10118244u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10118234u>>(type);
}

bool KorokGoalTimerRootAI::init_(sead::Heap* heap) { return true; }

void KorokGoalTimerRootAI::leave_() {}

void KorokGoalTimerRootAI::loadParams_() { getMapUnitParam(&mGoalCountLimit_m, "GoalCountLimit"); }

BOTW_EXPORT(0x026ed020, &KorokGoalTimerRootAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026eab24, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026eab78, &KorokGoalTimerRootAI::init_);
BOTW_EXPORT(0x026eab80, &KorokGoalTimerRootAI::enter_);
BOTW_EXPORT(0x026ec574, &KorokGoalTimerRootAI::leave_);
BOTW_EXPORT(0x026ec578, &KorokGoalTimerRootAI::loadParams_);

} // namespace uking::ai
