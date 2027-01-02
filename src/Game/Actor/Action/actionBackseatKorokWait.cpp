// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackseatKorokWait.h"

#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

namespace {

constexpr f32 kDefaultBlend = -1.0f;

void playAS(BackseatKorokWait* action, const sead::SafeString& name) {
    constexpr u32 kPlayAS = 0x037946f0u;
    name.callAssureTermination();
    botw::abi::call<void>(kPlayAS, action, name.cstr(), 0, 0, 0, kDefaultBlend);
}

const sead::SafeString& getCurrentASName(const actor::ActorView* owner) {
    constexpr u32 kGetASName = 0x0370e458u;
    return *botw::abi::call<const sead::SafeString*>(kGetASName, detail::ptrOf(owner->mASList), 0,
                                                     0);
}

bool isASFinished(const actor::ActorView* owner) {
    constexpr u32 kIsASFinished = 0x0370e3bcu;
    return botw::abi::call<u32>(kIsASFinished, detail::ptrOf(owner->mASList), 0, 0) != 0;
}

f32 getKorokDeltaTime() {
    constexpr u32 kGetCoreId = 0x020077c4u;
    return actor::getDeltaTime(botw::abi::call<u32>(kGetCoreId));
}

sead::Vector3f getHorizontalDifference(const sead::Vector3f& a, const sead::Vector3f& b) {
    return {a.x - b.x, 0.0f, a.z - b.z};
}

} // namespace

BackseatKorokWait* BackseatKorokWait::construct(BackseatKorokWait* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<BackseatKorokWait*>(detail::allocObject(0x3cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1001fdacu);
    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeField<u32>(self, 0x14, 0u);
    for (s32 off = 0x18; off < 0x38; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    self->mIsDisappeared = 0;
    return self;
}

bool BackseatKorokWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487804u, 0x10487808u, 0x1001fd00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001fcf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001fce0u>>(type);
}

void BackseatKorokWait::leave_() {}

void BackseatKorokWait::calc_() {
    constexpr u32 kGetPlayerPos = 0x02b62a40u;
    constexpr u32 kGetDistance = 0x03c6fd44u;
    constexpr u32 kGetRotation = 0x037cd9b8u;
    constexpr u32 kPow = 0x0202356cu;
    constexpr u32 kMakeRotationMtx = 0x020225b4u;
    constexpr u32 kMultiplyMtx = 0x03c6fe90u;
    constexpr s32 kSetMtx = 0x2ac;
    constexpr u32 kUp = 0x10549de8u;
    constexpr f32 kTurnReduceRatio = 0.9f;

    botw::GuestLocal<sead::Vector3f> pos(actor::actorView(mActor)->getPosition());
    botw::GuestLocal<sead::Vector3f> player_pos(
        *botw::abi::call<const sead::Vector3f*>(kGetPlayerPos));

    const f32 distance = botw::abi::call<f32>(kGetDistance, pos.ptr(), player_pos.ptr());
    if (mIsDisappeared != 0) {
        if (distance > *detail::ptrOf(mAppearDist_s)) {
            mIsDisappeared = 0;
            if (getCurrentASName(actor::actorView(mActor)).isEqual(mWaitASName_s))
                playAS(this, mAppearASName_s);
        }
    } else if (distance < *detail::ptrOf(mDisappearDist_s)) {
        mIsDisappeared = 1;
        playAS(this, mDisappearASName_s);
    }

    const bool is_disappeared = mIsDisappeared != 0;
    const bool is_disappearing =
        getCurrentASName(actor::actorView(mActor)).isEqual(mDisappearASName_s);
    if (is_disappeared) {
        // The game ignores the result.
        if (is_disappearing)
            isASFinished(actor::actorView(mActor));
    } else if (is_disappearing && isASFinished(actor::actorView(mActor))) {
        playAS(this, mAppearASName_s);
    } else if (getCurrentASName(actor::actorView(mActor)).isEqual(mAppearASName_s) &&
               isASFinished(actor::actorView(mActor))) {
        playAS(this, mWaitASName_s);
    }

    const auto* owner = actor::actorView(mActor);
    botw::GuestLocal<sead::Vector3f> to_player(getHorizontalDifference(*player_pos, *pos));
    botw::GuestLocal<sead::Vector3f> front(
        sead::Vector3f{owner->mMtx[0][2], 0.0f, owner->mMtx[2][2]});
    botw::GuestLocal<sead::Vector3f> axis{};
    botw::GuestLocal<be<f32>> angle{};
    botw::abi::call<void>(kGetRotation, axis.ptr(), angle.ptr(), front.ptr(), to_player.ptr(),
                          &botw::global_at<sead::Vector3f, kUp>());

    const f32 turn_rate = 1.0f - botw::abi::call<f32>(kPow, kTurnReduceRatio, getKorokDeltaTime());
    const f32 turn = *angle * turn_rate * axis->y;
    const f32 delta_time = getKorokDeltaTime();
    botw::GuestLocal<sead::Vector3f> rotation(
        sead::Vector3f{0.0f * delta_time, turn * delta_time, 0.0f * delta_time});
    botw::GuestLocal<actor::Mtx34> rotation_mtx{};
    botw::abi::call<void>(kMakeRotationMtx, rotation_mtx.ptr(), rotation.ptr());

    botw::GuestLocal<actor::Mtx34> mtx{};
    std::memcpy(mtx.ptr(), actor::actorView(mActor)->mMtx, sizeof(actor::Mtx34));
    botw::abi::call<void>(kMultiplyMtx, mtx.ptr(), rotation_mtx.ptr(), mtx.ptr());
    detail::vcallAt<void>(detail::ptrOf(mActor), actor::ActorView::kVtableOffset, kSetMtx,
                          mtx.ptr(), 0, 1);
}

void BackseatKorokWait::loadParams_() {
    getStaticParam(&mAppearDist_s, "AppearDist");
    getStaticParam(&mDisappearDist_s, "DisappearDist");
    getStaticParam(&mWaitASName_s, "WaitASName");
    getStaticParam(&mAppearASName_s, "AppearASName");
    getStaticParam(&mDisappearASName_s, "DisappearASName");
    getMapUnitParam(&mPlacementType_m, "PlacementType");
}

bool BackseatKorokWait::init_(sead::Heap* heap) {
    (void)heap;
    auto* gval_1 = detail::readGlobalPtr(0x104868f4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        if (res_2 == 0) {
            return true;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        detail::writeField<u32>(detail::ptrOf(mActor), 0xb94, static_cast<u32>(0u));
        return true;
    } else {
        detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x1001fd30u));
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        if (res_3 == 0) {
            return true;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        detail::writeField<u32>(detail::ptrOf(mActor), 0xb94, static_cast<u32>(0u));
        return true;
    }
}

BOTW_EXPORT(0x020f9ac0, &BackseatKorokWait::construct);
BOTW_EXPORT(0x020f9c28, &BackseatKorokWait::init_);
BOTW_EXPORT(0x020f9e38, &BackseatKorokWait::calc_);
BOTW_EXPORT(0x020fa800, &BackseatKorokWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020f9bd4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020fa614, &BackseatKorokWait::leave_);
BOTW_EXPORT(0x020fa618, &BackseatKorokWait::loadParams_);

} // namespace uking::action
