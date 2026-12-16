// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAirOctaState.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

#include <cmath>

namespace uking::ai {

namespace {

struct AirOctaActorLink {
    u8 mFlag0{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(AirOctaActorLink, 0xc);

struct AirOctaDataView {
    BOTW_PAD(0x0, 0x10);
    gptr<void> mProcMgr;
    be<s32> mId;
    u8 mFlag18;
    u8 mPad19[3];
};
BOTW_CHECK_OFFSET(AirOctaDataView, mProcMgr, 0x10);
BOTW_CHECK_OFFSET(AirOctaDataView, mId, 0x14);
BOTW_CHECK_OFFSET(AirOctaDataView, mFlag18, 0x18);

struct AirOctaActorView {
    BOTW_PAD(0x0, 0xf4);
    gptr<void> mBodyF4;
    BOTW_PAD(0xf8, 0x100);
    u8 mMtx[0x30];
    BOTW_PAD(0x228, 0x16c);
    gptr<void> mSub394;
};
BOTW_CHECK_OFFSET(AirOctaActorView, mBodyF4, 0xf4);
BOTW_CHECK_OFFSET(AirOctaActorView, mMtx, 0x1f8);
BOTW_CHECK_OFFSET(AirOctaActorView, mSub394, 0x394);

struct AirOctaWindView {
    BOTW_PAD(0x0, 0x114);
    be<f32> mScale114;
};
BOTW_CHECK_OFFSET(AirOctaWindView, mScale114, 0x114);

struct AirOctaMtx {
    be<u32> mWords[12]{};
};
BOTW_CHECK_SIZE(AirOctaMtx, 0x30);

struct AirOctaParamPackBuf {
    u8 mEntries[32 * 52]{};
    be<u32> mCount{};
};
BOTW_CHECK_SIZE(AirOctaParamPackBuf, 0x684);

bool isChildFinishedOrFailed(AirOctaState* self) {
    void* child = vcallSelf<void*, 0xd4u>(self);
    if (virtualCall<u32>(child, 0x0cu, 4) != 0u)
        return true;
    return virtualCall<u32>(child, 0x0cu, 3) != 0u;
}

} // namespace

void AirOctaState::calc_() {
    if ((static_cast<u32>(mFlags1AC) & 1u) == 0u)
        mFlags1AC = static_cast<u32>(mFlags1AC) | 1u;

    auto finish = [&]() {
        botw::abi::call<void>(0x024c70ccu, this);
        botw::abi::call<void>(0x024c72bcu, this);
        botw::abi::call<void>(0x024c73c8u, this);
        botw::abi::call<void>(0x024c7494u, this);
        botw::abi::call<void>(0x024c77bcu, this);
        botw::abi::call<void>(0x024c78dcu, this);
        botw::GuestLocal<AirOctaParamPackBuf> pack;
        botw::abi::call<void>(0x0420cbd8u, pack->mEntries, 32u, 52u, 0x024c9bacu);
        pack->mCount = 0u;
        botw::abi::call<void>(0x024c6b10u, this, pack.ptr());
        botw::abi::call<void>(0x025e7950u, this);
        botw::abi::call<void>(0x024c8158u, this);
        botw::abi::call<void>(0x024c83b8u, this);
        botw::abi::call<void>(0x0420cd64u, pack->mEntries, 32u, 52u, 0x024c9c48u, 0u, 0u);
    };

    {
        botw::GuestLocal<sead::SafeString> name(
            rawPtr(botw::global_at<gptr<const char>, 0x10463194u>()));
        if (botw::abi::call<u32>(0x037b82e8u, this, name.ptr()) != 0u) {
            if (isChildFinishedOrFailed(this)) {
                botw::abi::call<void>(0x024c7078u, this);
                botw::abi::call<void>(0x024c6b30u, this, 0u);
            }
            finish();
            return;
        }
    }

    {
        botw::GuestLocal<sead::SafeString> name(
            rawPtr(botw::global_at<gptr<const char>, 0x10463198u>()));
        if (botw::abi::call<u32>(0x037b82e8u, this, name.ptr()) != 0u) {
            if (isChildFinishedOrFailed(this))
                botw::abi::call<void>(0x024c6b30u, this, 0u);
            finish();
            return;
        }
    }

    if ((static_cast<u32>(mFlags1AC) & 2u) != 0u && vcallSelf<u32, 0x124u>(this) == 0u) {
        const char* child_name = rawPtr(botw::global_at<gptr<const char>, 0x104631a0u>());
        botw::GuestLocal<sead::SafeString> name(child_name);
        if (botw::abi::call<u32>(0x037b82e8u, this, name.ptr()) == 0u) {
            const char* target = rawPtr(botw::global_at<gptr<const char>, 0x104631a0u>());
            aiChangeChildRaw(this, target, nullptr);
        }
        finish();
        return;
    }

    {
        botw::GuestLocal<sead::SafeString> name(
            rawPtr(botw::global_at<gptr<const char>, 0x10463190u>()));
        if (botw::abi::call<u32>(0x037b82e8u, this, name.ptr()) == 0u) {
            if (isChildFinishedOrFailed(this))
                botw::abi::call<void>(0x024c6b30u, this, 0u);
        }
    }

    finish();
}

void AirOctaState::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025e754cu, this, params);

    const char* empty_str = rodataStr<0x100c870cu>("");
    void* rope_obj = nullptr;
    {
        botw::GuestLocal<sead::SafeString> empty_key(empty_str);
        botw::GuestLocal<sead::SafeString> rope_key(rodataStr<0x100c8710u>("Rope"));
        rope_obj = botw::abi::call<void*>(0x0339a630u, rawPtr(mActor), empty_key.ptr(),
                                          rope_key.ptr(), 0u);
    }

    if (rope_obj != nullptr) {
        botw::GuestLocal<AirOctaActorLink> link;
        link->mActor = nullptr;
        link->mFlag8 = 0u;
        link->mFlag0 = 0u;
        botw::abi::call<void>(0x03138570u, rope_obj, link.ptr());
        botw::abi::call<void>(0x030e5958u, link.ptr(), rawPtr(mActor), 0u);
        botw::abi::call<void>(0x030e005cu, link.ptr(), mLink15C);
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
    } else {
        botw::GuestLocal<sead::SafeString> empty_key(empty_str);
        botw::GuestLocal<sead::SafeString> leg_key(rodataStr<0x100c8704u>("OctaLeg"));
        if (void* leg_obj = botw::abi::call<void*>(0x0339a630u, rawPtr(mActor), empty_key.ptr(),
                                                   leg_key.ptr(), 0u);
            leg_obj != nullptr) {
            botw::GuestLocal<AirOctaActorLink> link;
            link->mActor = nullptr;
            link->mFlag8 = 0u;
            link->mFlag0 = 0u;
            botw::abi::call<void>(0x03138570u, leg_obj, link.ptr());
            botw::abi::call<void>(0x030e5958u, link.ptr(), rawPtr(mActor), 0u);
            botw::abi::call<void>(0x030e005cu, link.ptr(), mLink168);
            botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
        }
    }

    botw::GuestLocal<AirOctaActorLink> data_link;
    data_link->mFlag8 = 0u;
    data_link->mFlag0 = 0u;
    data_link->mActor = nullptr;

    const auto* data = botw::abi::call<const AirOctaDataView*>(0x024c69b8u, this);
    u32 acquired = 0u;
    if (static_cast<s32>(data->mId) != -1) {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(data->mProcMgr));
        void* proc =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(data->mProcMgr), static_cast<s32>(data->mId),
                                   static_cast<u32>(data->mFlag18));
        if (proc != nullptr) {
            const auto* type =
                sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100c85ecu>::get();
            void* casted = (virtualCall<u32>(proc, 0xe8u, 0u, type) != 0u) ? proc : nullptr;
            acquired = botw::abi::call<u32>(0x031f9dc0u, data_link.ptr(), casted);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    } else {
        botw::abi::call<void>(0x031f9dc0u, data_link.ptr(), nullptr);
    }

    if (acquired != 0u) {
        if (static_cast<f32>(*rawPtr(mBalloonMassRatio_s)) > 0.0f) {
            void* body = rawPtr(reinterpret_cast<AirOctaActorView*>(rawPtr(mActor))->mBodyF4);
            if (body != nullptr) {
                const f32 mass = botw::abi::call<f32>(0x030e79c0u, data_link.ptr());
                const f32 ratio = *rawPtr(mBalloonMassRatio_s);
                botw::abi::call<void>(0x0348ccc8u, body, mass * ratio);
                virtualCall<void>(body, 0x0Cu, 5u);
            }
        }
    }

    if (auto* wind = botw::abi::call<AirOctaWindView*>(0x03799d7cu, rawPtr(mActor), 0u);
        wind != nullptr) {
        wind->mScale114 = *rawPtr(mWindForceScale_s);
    }

    botw::abi::call<void>(0x024c6a3cu, this, 0u);

    {
        botw::GuestLocal<sead::SafeString> root_key(rodataStr<0x100c8718u>("Root"));
        botw::abi::call<void>(0x0370e85cu,
                              rawPtr(reinterpret_cast<AirOctaActorView*>(rawPtr(mActor))->mSub394),
                              root_key.ptr());
    }

    botw::GuestLocal<AirOctaMtx> mtx0;
    botw::abi::call<void>(0x03c6fe5cu, reinterpret_cast<AirOctaActorView*>(rawPtr(mActor))->mMtx,
                          mtx0.ptr());

    const f32 pi = botw::global_at<be<f32>, 0x104cb894u>();
    const f32 neg_pi = -pi;
    const f32 angle = std::fma(randomF32(globalRandom()), pi - neg_pi, neg_pi);

    botw::GuestLocal<sead::Vector3f> euler;
    euler->x = 0.0f;
    euler->y = angle;
    euler->z = 0.0f;

    botw::GuestLocal<AirOctaMtx> rot_mtx;
    botw::abi::call<void>(0x020225b4u, rot_mtx.ptr(), euler.ptr());

    botw::GuestLocal<AirOctaMtx> mul_mtx;
    botw::abi::call<void>(0x03c6fe90u, mtx0.ptr(), rot_mtx.ptr(), mul_mtx.ptr());

    botw::GuestLocal<AirOctaMtx> tmp_mtx;
    *tmp_mtx = *mul_mtx;
    botw::abi::call<void>(0x03c6fe5cu, tmp_mtx.ptr(), mtx0.ptr());

    auto* a2 = reinterpret_cast<AirOctaActorView*>(rawPtr(mActor));
    botw::abi::call<void>(0x03c6fe5cu, mtx0.ptr(), a2->mMtx);
    botw::abi::call<void>(0x037b4ddcu, a2);

    mVal158 = static_cast<s32>(randomF32(globalRandom()) * 10.0f);
    botw::abi::call<void>(0x024c6b30u, this, 0u);
    botw::abi::call<void>(0x031f9d70u, data_link.ptr(), 2u);
}

void AirOctaState::leave_() {
    botw::abi::call<void>(0x024c7c68u, this);
    botw::abi::call<void>(0x025e83d8u, this); // uking::ai::EnemyRoot::leave_
}

void AirOctaState::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mRopeGravityFactor_s, "RopeGravityFactor");
    getStaticParam(&mBalloonMassRatio_s, "BalloonMassRatio");
    getStaticParam(&mWindForceScale_s, "WindForceScale");
    getAITreeVariable(&mAirOctaDataMgr_a, "AirOctaDataMgr");
}

bool AirOctaState::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b208u, 0x1048b204u, 0x100c85fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100c85dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c85ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c85bcu>>(type);
}

BOTW_EXPORT(0x024c6c5c, &AirOctaState::enter_);
BOTW_EXPORT(0x024c8480, &AirOctaState::calc_);
BOTW_EXPORT(0x024c8880, &AirOctaState::leave_);
BOTW_EXPORT(0x024c88b4, &AirOctaState::loadParams_);

BOTW_EXPORT(0x024c9cfc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024c9e78, &AirOctaState::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
