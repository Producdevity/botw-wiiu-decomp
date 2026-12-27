// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossBattle.h"
#include "Game/Actor/AI/aiGuest.h"
#include <cmath>

namespace uking::ai {

namespace {

struct AssassinActorPosView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ{};
};
BOTW_CHECK_OFFSET(AssassinActorPosView, mPosX, 0x204);
BOTW_CHECK_OFFSET(AssassinActorPosView, mPosY, 0x214);
BOTW_CHECK_OFFSET(AssassinActorPosView, mPosZ, 0x224);

struct AssassinVec3 {
    be<f32> x{};
    be<f32> y{};
    be<f32> z{};
};
BOTW_CHECK_SIZE(AssassinVec3, 0x0c);

f32 computeInvSqrt(f32 sq, f32 zero_val, f32 half_val, f32 three_val) {
    if (sq > zero_val) {
        const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(sq)));
        return -std::fmaf(est * est, sq, -three_val) * (est * half_val);
    }
    return zero_val;
}

void setVec3DynamicParam(ksys::act::ai::ActionBase* target_child, void* vec_ptr) {
    botw::GuestLocal<sead::SafeString> var_key(sead::SafeString::fromGuestAddr(0x100cd7a0u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x024eb9d4u;

    while (target_child->mFlags.isOff(ksys::act::ai::ActionBase::Flag_80)) {
        botw::abi::call<bool>(0x024eb9d4u, &target_child->mParams, vec_ptr, var_key.ptr());
        if (target_child->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild)) {
            return;
        }
        target_child = target_child->vcallGetCurrentChild();
        if (target_child == nullptr) {
            return;
        }
    }

    const s32 count = target_child->vcallGetNumChildren();
    for (s32 i = 0; i < count; ++i) {
        auto* sub_child = target_child->vcallGetChild(i);
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter_copy(*setter);
        botw::abi::call<bool>(0x024ebb8cu, sub_child, vec_ptr, var_key.ptr(), setter_copy.ptr());
    }
}

} // namespace

bool AssassinBossBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b40cu, 0x1048b408u, 0x100cd718u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cd708u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cd6f8u>>(type);
}

bool AssassinBossBattle::init_(sead::Heap* heap) { return true; }

void AssassinBossBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<AssassinActorPosView*>(rawPtr(mActor));
    if (botw::abi::call<s32>(0x030e9a80u, this, 0) == 0)
        botw::abi::call<void>(0x024eaa98u, this);

    botw::GuestLocal<AssassinVec3> anchorPos;
    botw::abi::call<void>(0x024eac20u, this, anchorPos.ptr());

    const f32 ax = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosX)));
    const f32 az = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosZ)));
    const f32 dx = static_cast<f32>(anchorPos->x) - ax;
    const f32 dz = static_cast<f32>(anchorPos->z) - az;
    const f32 distSq = std::fma(dx, dx, dz * dz);
    const f32 dist = (distSq > 0.0f) ? distSq * invSqrt(distSq) : 0.0f;

    if (dist > static_cast<f32>(*mHomeDist_s))
        botw::abi::call<void>(0x024eac90u, this, anchorPos.ptr());
    else
        botw::abi::call<void>(0x024ead44u, this);
}

void AssassinBossBattle::calc_() {
    if (auto* actor = reinterpret_cast<u8*>(rawPtr(mActor)); actor != nullptr) {
        fieldAt<be<u32>>(actor, 0x9fcu) = static_cast<u32>(botw::global_at<be<u32>, 0x100cd730u>());
    }

    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        botw::GuestLocal<sead::SafeString> child_a(sead::SafeString::fromGuestAddr(0x100cd784u));
        const f32 three_val = botw::global_at<be<f32>, 0x100cd768u>();
        const f32 half_val = botw::global_at<be<f32>, 0x100cd764u>();
        const f32 zero_val = botw::global_at<be<f32>, 0x100cd734u>();

        if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_a.ptr()) != 0u) {
            botw::abi::call<void>(0x024eaa98u, this);
            botw::GuestLocal<AssassinVec3> anchor_pos;
            botw::abi::call<void>(0x024eac20u, this, anchor_pos.ptr());

            auto* actor = reinterpret_cast<AssassinActorPosView*>(rawPtr(mActor));
            const f32 cur_y = actor->mPosY;
            const f32 dz = static_cast<f32>(anchor_pos->z) - static_cast<f32>(actor->mPosZ);
            const f32 dx = static_cast<f32>(anchor_pos->x) - static_cast<f32>(actor->mPosX);
            const f32 sq = std::fmaf(dx, dx, dz * dz);
            const f32 dist = computeInvSqrt(sq, zero_val, half_val, three_val) * sq;

            if (dist <= static_cast<f32>(*mHomeDist_s) &&
                std::fabs(static_cast<f32>(anchor_pos->y) - cur_y) <=
                    static_cast<f32>(*mReturnHeight_s)) {
                botw::abi::call<void>(0x024ead44u, this);
                return;
            }
            botw::abi::call<void>(0x024eac90u, this, anchor_pos.ptr());
            return;
        }

        botw::GuestLocal<sead::SafeString> child_b(sead::SafeString::fromGuestAddr(0x100cd794u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_b.ptr()) == 0u) {
            botw::abi::call<void>(0x024ead44u, this);
        } else {
            botw::GuestLocal<AssassinVec3> anchor_pos;
            botw::abi::call<void>(0x024eac20u, this, anchor_pos.ptr());

            auto* actor = reinterpret_cast<AssassinActorPosView*>(rawPtr(mActor));
            const f32 cur_y = actor->mPosY;
            const f32 dz = static_cast<f32>(anchor_pos->z) - static_cast<f32>(actor->mPosZ);
            const f32 dx = static_cast<f32>(anchor_pos->x) - static_cast<f32>(actor->mPosX);
            const f32 sq = std::fmaf(dx, dx, dz * dz);
            const f32 dist = computeInvSqrt(sq, zero_val, half_val, three_val) * sq;

            if (dist > static_cast<f32>(*mHomeDist_s) ||
                std::fabs(static_cast<f32>(anchor_pos->y) - cur_y) >
                    static_cast<f32>(*mReturnHeight_s)) {
                botw::abi::call<void>(0x024eac90u, this, anchor_pos.ptr());
            } else {
                aiSetFailed(this);
            }
        }
    } else if (aiIsChildChangeable(child)) {
        botw::GuestLocal<sead::SafeString> child_a(sead::SafeString::fromGuestAddr(0x100cd784u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_a.ptr()) == 0u) {
            botw::GuestLocal<sead::SafeString> child_b(
                sead::SafeString::fromGuestAddr(0x100cd794u));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_b.ptr()) != 0u &&
                botw::abi::call<u32>(0x024eaf0cu, this) != 0u) {
                botw::abi::call<void>(0x024eaf3cu, this);
                return;
            }
        }
    }

    botw::GuestLocal<sead::SafeString> child_c(sead::SafeString::fromGuestAddr(0x100cd78cu));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_c.ptr()) != 0u) {
        botw::GuestLocal<AssassinVec3> anchor_pos;
        botw::abi::call<void>(0x024eac20u, this, anchor_pos.ptr());
        setVec3DynamicParam(vcallGetCurrentChild(), anchor_pos.ptr());
    } else {
        auto* cur_child = vcallGetCurrentChild();
        void* vec_ptr = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
        setVec3DynamicParam(cur_child, vec_ptr);
    }
}

void AssassinBossBattle::leave_() {}

bool AssassinBossBattle::handleMessage_(const ksys::Message& message) { return false; }

void AssassinBossBattle::loadParams_() {
    getStaticParam(&mRetFrmDmgAtkTimer_s, "RetFrmDmgAtkTimer");
    getStaticParam(&mIntervalIntensity_s, "IntervalIntensity");
    getStaticParam(&mHomeDist_s, "HomeDist");
    getStaticParam(&mBattleDist_s, "BattleDist");
    getStaticParam(&mDyingLifeRatio_s, "DyingLifeRatio");
    getStaticParam(&mBattleDistSecond_s, "BattleDistSecond");
    getStaticParam(&mAnchorName_s, "AnchorName");
    getStaticParam(&mReturnHeight_s, "ReturnHeight");
}

BOTW_EXPORT(0x024ebd20, &AssassinBossBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024eaa3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024eaa90, &AssassinBossBattle::init_);
BOTW_EXPORT(0x024eadf4, &AssassinBossBattle::enter_);
BOTW_EXPORT(0x024eafec, &AssassinBossBattle::calc_);
BOTW_EXPORT(0x024eb64c, &AssassinBossBattle::leave_);
BOTW_EXPORT(0x024eb784, &AssassinBossBattle::handleMessage_);
BOTW_EXPORT(0x024eb650, &AssassinBossBattle::loadParams_);

} // namespace uking::ai
