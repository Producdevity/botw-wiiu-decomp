// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWillBallRoot.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiChildHelpers.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/messageHelpers.h"

namespace ksys {

u32 queryActorStatusA_03396390(const u8* handleSpec);

} // namespace ksys

namespace uking::ui {

u8* getActorSubPtrA_030e3a9c(const u8* actorRef);

} // namespace uking::ui

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct WillBallActorRefBuf {
    std::array<u8, 0x0c> bytes{};
};
BOTW_CHECK_SIZE(WillBallActorRefBuf, 0x0c);

inline f32 invSqrtWillBall(f32 x, f32 three, f32 half) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * static_cast<f64>(half));
    return std::fmaf(-sq, x, three) * half_est;
}

inline bool checkWillBallActorType(void* actor) {
    if (detail::readGlobal<u32>(0x104864c8u) == 0u) {
        detail::writeGlobal<u32>(0x104864c8u, 1u);
        detail::writeGlobal<u32>(0x104864ccu, 0x10172b50u);
    }
    return actor != nullptr &&
           detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104864ccu)) != 0u &&
           actor != nullptr;
}

inline void resolveWillBallLinkPos(void* link_slot, botw::GuestLocal<WillBallActorRefBuf>& ref,
                                   sead::Vector3f* out_pos) {
    detail::writeField<u32>(ref.ptr(), 0x04, 0u);
    detail::writeField<u8>(ref.ptr(), 0x08, 0u);
    detail::writeField<u8>(ref.ptr(), 0x00, 0u);
    if (detail::readField<s32>(link_slot, 0x04) == -1) {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    } else {
        void* lock = botw::abi::call<void*>(0x0378d87cu, detail::readPtr(link_slot, 0x00));
        void* resolved = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(link_slot, 0x00),
                                                detail::readField<u32>(link_slot, 0x04),
                                                detail::readField<u8>(link_slot, 0x08));
        if (resolved != nullptr) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x10172b10u);
            }
            if (detail::vcallAt<u32>(resolved, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
                resolved = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), resolved);
        }
        if (lock != nullptr) {
            botw::abi::call<void>(0x030bb69cu, lock);
        }
    }
    const u8* mat = uking::ui::getActorSubPtrA_030e3a9c(reinterpret_cast<const u8*>(ref.ptr()));
    detail::writeField<u32>(out_pos, 0x00, detail::readField<u32>(mat, 0x0c));
    detail::writeField<u32>(out_pos, 0x04, detail::readField<u32>(mat, 0x1c));
    detail::writeField<u32>(out_pos, 0x08, detail::readField<u32>(mat, 0x2c));
}

inline f32 s32ParamToF32(const void* param_ptr) {
    const u32 raw = detail::readField<u32>(param_ptr, 0x00);
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(raw ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - detail::readGlobal<f64>(0x10172ba0u));
}

struct WillBallSub390View {
    BOTW_PAD(0x0, 0xac);
    be<s32> mModeAc;
};
BOTW_CHECK_OFFSET(WillBallSub390View, mModeAc, 0xac);

struct WillBallActorView {
    BOTW_PAD(0x0, 0x204);
    be<f32> x;
    BOTW_PAD(0x208, 0x0c);
    be<f32> y;
    BOTW_PAD(0x218, 0x0c);
    be<f32> z;
    BOTW_PAD(0x228, 0x13c);
    be<u32> mFlags364;
    BOTW_PAD(0x368, 0x28);
    gptr<WillBallSub390View> mSub390;
};
BOTW_CHECK_OFFSET(WillBallActorView, x, 0x204);
BOTW_CHECK_OFFSET(WillBallActorView, y, 0x214);
BOTW_CHECK_OFFSET(WillBallActorView, z, 0x224);
BOTW_CHECK_OFFSET(WillBallActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(WillBallActorView, mSub390, 0x390);

struct WillBallSensorView {
    BOTW_PAD(0x0, 0x114);
    be<f32> mFloat114;
};
BOTW_CHECK_OFFSET(WillBallSensorView, mFloat114, 0x114);

#if BOTW_GUEST_LAYOUT
void initLinkHoldBase(void* obj, u32 vtable) {
    fieldAt<be<u32>>(obj, 0x20u) = vtable;
    botw::abi::call<void>(0x0378dca0u, obj);
    fieldAt<be<u32>>(obj, 0x0cu) = 0xffffffffu;
    fieldAt<be<u32>>(obj, 0x10u) = 0xffffffffu;
    fieldAt<be<u32>>(obj, 0x14u) = 0u;
    fieldAt<be<u32>>(obj, 0x18u) = 0u;
    fieldAt<u8>(obj, 0x1cu) = 0u;
}
#endif

} // namespace

WillBallRoot* WillBallRoot::construct(WillBallRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<WillBallRoot*>(kOperatorNew, 0xfcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10172cacu);

    for (u32 off = 0x20u; off <= 0x40u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x44u);

    auto* link50 = reinterpret_cast<u8*>(self) + 0x50u;
    initLinkHoldBase(link50, 0x10172b20u);
    fieldAt<be<u32>>(link50, 0x20u) = 0x101ad830u;
    auto* sub74 = link50 + 0x24u;
    botw::abi::call<void>(0x0378dca0u, sub74);
    botw::abi::call<void>(0x0378dca0u, sub74 + 0x0cu);
    fieldAt<sead::Vector3f>(sub74, 0x18u) = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<be<u32>>(sub74, 0x3cu) = 0u;
    fieldAt<be<u32>>(sub74, 0x40u) = 0u;
    fieldAt<be<u32>>(sub74, 0x44u) = 0u;
    fieldAt<be<u32>>(sub74, 0x48u) = 0u;

    auto* linkc0 = reinterpret_cast<u8*>(self) + 0xc0u;
    initLinkHoldBase(linkc0, 0x10172b20u);
    fieldAt<be<u32>>(linkc0, 0x20u) = 0x101acf60u;
    botw::abi::call<void>(0x0378dca0u, linkc0 + 0x24u);
    fieldAt<be<u32>>(linkc0, 0x30u) = 0u;

    fieldAt<be<u32>>(self, 0xf4u) = static_cast<u32>(botw::global_at<be<u32>, 0x10172b60u>());
    fieldAt<u8>(self, 0xf8u) = 0u;
    fieldAt<u8>(self, 0xf9u) = 0u;
    fieldAt<u8>(self, 0xfau) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool WillBallRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d40cu, 0x1048e2bcu, 0x10172b00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10172af0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10172ae0u>>(type);
}

bool WillBallRoot::init_(sead::Heap* heap) { return true; }

void WillBallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlagF8 = 0u;
    mFlagFa = 0u;

    mLinkC0.mFlag = 0u;
    botw::abi::call<void>(0x0378da14u, &mLinkC0);
    virtualCall<void>(&mLinkC0, 0x20u, 2u);

    mLink50.mFlag = 0u;
    botw::abi::call<void>(0x0378da14u, &mLink50);
    virtualCall<void>(&mLink50, 0x20u, 2u);

    auto* actor = reinterpret_cast<WillBallActorView*>(rawPtr(mActor));
    bool launched = false;
    if (static_cast<s32>(rawPtr(actor->mSub390)->mModeAc) == 6) {
        actor->mFlags364 = static_cast<u32>(actor->mFlags364) & ~0x02000000u;
        actor = reinterpret_cast<WillBallActorView*>(rawPtr(mActor));
        actor->mFlags364 = static_cast<u32>(actor->mFlags364) & ~0x01000000u;
        void* player = botw::abi::call<void*>(0x02b62ba8u);
        botw::abi::call<void>(0x0378dc60u, mLink44, player);
        if (botw::abi::call<u32>(0x0378da88u, mLink44) != 0u) {
            actor = reinterpret_cast<WillBallActorView*>(rawPtr(mActor));
            botw::GuestLocal<sead::Vector3f> pos;
            pos->x = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->x)));
            pos->y = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->y)));
            pos->z = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->z)));
            botw::abi::call<void>(0x02979ea8u, this, 0u, pos.ptr(),
                                  static_cast<s32>(*rawPtr(mCount_m)));
            launched = true;
        }
    }

    if (!launched)
        botw::abi::call<void>(0x0297a0d4u, this);

    if (auto* sensor = virtualCall<WillBallSensorView*>(rawPtr(mActor), 0xe8u, 96u))
        sensor->mFloat114 = 0.0f;

    mTimerF4 = static_cast<f32>(static_cast<s32>(*rawPtr(mMagneLightningTime_s)));
}

void WillBallRoot::calc_() {
    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> self_pos{};
    detail::writeField<u32>(self_pos.ptr(), 0x00, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(self_pos.ptr(), 0x04, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(self_pos.ptr(), 0x08, detail::readField<u32>(actor, 0x224));

    const auto* chemical = detail::vcallAt<const void*>(actor, 0xe8, 0x404);
    const bool is_burning = chemical != nullptr && detail::vcallAt<u32>(chemical, 0x00, 0x1c) != 0u;

    if (detail::readField<u8>(detail::ptrOf(mIsExplode_s), 0x00) != 0u &&
        isOtherChild(*this, 0x10172bbcu)) {
        const f32 zero_f = detail::readGlobal<f32>(0x10172b60u);
        bool timer_active = mFlagFa != 0u;
        if (timer_active) {
            void* cur_actor = detail::ptrOf(mActor);
            if (checkWillBallActorType(cur_actor)) {
                botw::GuestLocal<WillBallActorRefBuf> actor_ref{};
                botw::GuestLocal<sead::Vector3f> target_pos{};
                resolveWillBallLinkPos(detail::fieldPtr(cur_actor, 0x7d8), actor_ref,
                                       target_pos.ptr());
                const f32 dist =
                    botw::abi::call<f32>(0x03c6fd44u, target_pos.ptr(), self_pos.ptr());
                if (dist < detail::readField<f32>(detail::ptrOf(mLightningTimeMinimizeDist_s), 0)) {
                    mFlagFa = 0u;
                    const f32 min_time = s32ParamToF32(detail::ptrOf(mMinimizedTime_s));
                    if (static_cast<f32>(mTimerF4) < min_time) {
                        mTimerF4 = min_time;
                    }
                }
                botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
            }
            timer_active = mFlagFa != 0u;
        }

        if (timer_active || !is_burning) {
            if (detail::readField<s32>(detail::ptrOf(mMagneLightningTime_s), 0) > 0) {
                botw::abi::call<void>(0x0379241cu, &mTimerF4, detail::readGlobal<f32>(0x10172bb0u));
                if (static_cast<f32>(mTimerF4) < zero_f) {
                    botw::abi::call<void>(0x0297a27cu, this);
                    return;
                }
            }
        }

        if (botw::abi::call<u32>(0x02c1b38cu, detail::ptrOf(mActor), 0u) != 0u) {
            void* held = botw::abi::call<void*>(0x02c1b350u, detail::ptrOf(mActor), 0u);
            if (held != nullptr) {
                const u8* held_handle = detail::fieldPtr<u8>(held, 0x34);
                if (ksys::queryActorStatusA_03396390(held_handle) != 0u) {
                    if (!is_burning) {
                        botw::abi::call<void>(0x0297a27cu, this);
                        return;
                    }
                } else {
                    void* cur_actor = detail::ptrOf(mActor);
                    if (checkWillBallActorType(cur_actor) &&
                        botw::abi::call<u32>(0x0378daccu, detail::fieldPtr(cur_actor, 0x7d8),
                                             held_handle) != 0u) {
                        botw::abi::call<void>(0x0297a27cu, this);
                        return;
                    }
                }
            }
        }

        if (isCurrentChild(*this, 0x10172bc4u)) {
            void* cur_actor = detail::ptrOf(mActor);
            if (checkWillBallActorType(cur_actor)) {
                botw::GuestLocal<WillBallActorRefBuf> actor_ref{};
                botw::GuestLocal<sead::Vector3f> target_pos{};
                resolveWillBallLinkPos(detail::fieldPtr(cur_actor, 0x7d8), actor_ref,
                                       target_pos.ptr());
                const f32 dz = static_cast<f32>(target_pos->z) - static_cast<f32>(self_pos->z);
                const f32 dx = static_cast<f32>(target_pos->x) - static_cast<f32>(self_pos->x);
                const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
                f32 inv_dist = zero_f;
                if (dist_sq > zero_f) {
                    inv_dist = invSqrtWillBall(dist_sq, detail::readGlobal<f32>(0x10172bb8u),
                                               detail::readGlobal<f32>(0x10172bb4u));
                }
                const f32 horiz_dist = inv_dist * dist_sq;
                if (horiz_dist <
                        detail::readField<f32>(detail::ptrOf(mImmidiateLightningXZ_s), 0) &&
                    std::fabs(static_cast<f32>(self_pos->y) - static_cast<f32>(target_pos->y)) <
                        detail::readField<f32>(detail::ptrOf(mImmidiateLightningY_s), 0)) {
                    botw::abi::call<void>(0x0297a27cu, this);
                    botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
                    return;
                }
                if (mFlagFa == 0u) {
                    const f32 dist =
                        botw::abi::call<f32>(0x03c6fd44u, target_pos.ptr(), self_pos.ptr());
                    if (dist <
                        detail::readField<f32>(detail::ptrOf(mLightningTimeMinimizeDist_s), 0)) {
                        mFlagFa = 1u;
                        const f32 min_time = s32ParamToF32(detail::ptrOf(mMinimizedTime_s));
                        if (static_cast<f32>(mTimerF4) > min_time) {
                            mTimerF4 = min_time;
                        }
                    }
                }
                botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
            }
        }
    }

    if (is_burning) {
        botw::GuestLocal<sead::SafeString> child_name(sead::SafeString::fromGuestAddr(0x10172bc4u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_name.ptr()) == 0u) {
            mLink50.mFlag = 0u;
            botw::abi::call<void>(0x0378da14u, &mLink50);
            virtualCall<void>(&mLink50, 0x20u, 2u);
            botw::abi::call<void>(0x0297a0d4u, this);
            return;
        }
    }

    ActionBase* child = vcallGetCurrentChild();
    if (detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u) {
        botw::abi::call<void>(0x0297a0d4u, this);
    } else if (detail::vcallAt<u32>(child, 0x0c, 0x34) != 0u) {
        if (isCurrentChild(*this, 0x10172bc4u)) {
            if (mLink50.mFlag != 0u) {
                botw::abi::call<void>(0x0378dc60u, mLink44, detail::fieldPtr(this, 0x80));
                botw::abi::call<void>(0x02979ea8u, this, detail::readField<u32>(this, 0xb4),
                                      detail::fieldPtr(this, 0x8c),
                                      detail::readField<u32>(this, 0xb0));
                mLink50.mFlag = 0u;
                botw::abi::call<void>(0x0378da14u, &mLink50);
                virtualCall<void>(&mLink50, 0x20u, 2u);
            }
        } else if (detail::readField<u8>(this, 0xdc) != 0u ||
                   botw::abi::call<u32>(0x0378da88u, mLink44) == 0u) {
            botw::abi::call<void>(0x0297a0d4u, this);
        }
    }

    if (!isCurrentChild(*this, 0x10172bccu)) {
        return;
    }

    botw::GuestLocal<WillBallActorRefBuf> actor_ref{};
    botw::GuestLocal<sead::Vector3f> target_pos{};
    resolveWillBallLinkPos(mLink44, actor_ref, target_pos.ptr());
    botw::GuestLocal<sead::SafeString> param_key(sead::SafeString::fromGuestAddr(0x10172bd8u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter_pmf(ksys::act::ai::GhsPmf{0, -1, 0x0297b018u});
    child->setDynamicParamImpl<0x0297b1d0u>(target_pos.ptr(), param_key.ptr(), setter_pmf.ptr());
    botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
}

void WillBallRoot::leave_() {}

void WillBallRoot::loadParams_() {
    getStaticParam(&mMagneLightningTime_s, "MagneLightningTime");
    getStaticParam(&mMinimizedTime_s, "MinimizedTime");
    getStaticParam(&mImmidiateLightningXZ_s, "ImmidiateLightningXZ");
    getStaticParam(&mImmidiateLightningY_s, "ImmidiateLightningY");
    getStaticParam(&mImmidiateLightningXZTarget_s, "ImmidiateLightningXZTarget");
    getStaticParam(&mImmidiateLightningYTarget_s, "ImmidiateLightningYTarget");
    getStaticParam(&mLightningTimeMinimizeDist_s, "LightningTimeMinimizeDist");
    getStaticParam(&mIsExplode_s, "IsExplode");
    getMapUnitParam(&mCount_m, "Count");
}

bool WillBallRoot::handleMessage_(const ksys::Message* message) {
    constexpr u32 kVanishMessage = 0x03000007u;
    constexpr u32 kDeleteActor = 0x0378a24cu;
    constexpr u32 kMagnecatch = 0x10172c9cu;
    constexpr u32 kReceiveMagnecatch = 0x02b38338u;
    constexpr u32 kReceiveAttack = 0x02b33e4cu;
    constexpr s32 kGetChemical = 0x404;
    constexpr s32 kIsBurning = 0x1c;
    constexpr u32 kEvent_Catch = 2;
    constexpr u32 kEvent_Release = 3;
    if (uking::actor::getMessageType(message) == kVanishMessage) {
        botw::abi::call<void>(kDeleteActor, detail::ptrOf(mActor), 0);
        return true;
    }
    if (isOtherChild(*this, kMagnecatch))
        return botw::abi::call<u32>(kReceiveAttack, &mLinkC0, message) != 0u;
    if (mLink50.mFlag != 0u)
        return false;
    const auto* chemical = detail::vcallAt<const void*>(
        detail::ptrOf(mActor), uking::actor::ActorView::kVtableOffset, kGetChemical);
    if (chemical != nullptr && detail::vcallAt<u32>(chemical, 0x00, kIsBurning) != 0u)
        return false;
    if (botw::abi::call<u32>(kReceiveMagnecatch, &mLink50, message) == 0u)
        return false;
    if (mLinkEvent != kEvent_Release && mLinkEvent != kEvent_Catch)
        return true;
    mLink50.mFlag = 0u;
    botw::abi::call<void>(0x0378da14u, &mLink50);
    virtualCall<void>(&mLink50, 0x20u, 2u);
    return false;
}

BOTW_EXPORT(0x02979ac4, &WillBallRoot::construct);
BOTW_EXPORT(0x0297b368, &WillBallRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02979ea0, &WillBallRoot::init_);
BOTW_EXPORT(0x0297a0e4, &WillBallRoot::enter_);
BOTW_EXPORT(0x0297a28c, &WillBallRoot::calc_);
BOTW_EXPORT(0x0297acd0, &WillBallRoot::leave_);
BOTW_EXPORT(0x0297acd4, &WillBallRoot::loadParams_);
BOTW_EXPORT(0x0297ae28, &WillBallRoot::handleMessage_);

} // namespace uking::ai
