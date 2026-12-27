// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSeqAnimalAttack.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct AnimalAttackRawVec3 {
    be<u32> x;
    be<u32> y;
    be<u32> z;
};

bool isAnimalAttackChild(const SeqAnimalAttack* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<bool>(kAiIsCurrentChild, self, key.ptr());
}

void copyVec3Words(void* dst, const void* src) {
    detail::writeField<u32>(dst, 0x0, detail::readField<u32>(src, 0x0));
    detail::writeField<u32>(dst, 0x4, detail::readField<u32>(src, 0x4));
    detail::writeField<u32>(dst, 0x8, detail::readField<u32>(src, 0x8));
}

} // namespace

bool SeqAnimalAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d8fcu, 0x1048d8f8u, 0x1014ede4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014edd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014edc4u>>(type);
}

bool SeqAnimalAttack::init_(sead::Heap* heap) { return true; }

void SeqAnimalAttack::calc_() {
    if (botw::abi::call<s32>(0x02c19940u, rawPtr(mActor)) != 0)
        detail::writeField<u8>(this, 0x34, 1u);

    if (isAnimalAttackChild(this, 0x1014eec0u)) {
        void* const actor = rawPtr(mActor);
        const f32 scale = detail::readGlobal<f32>(0x1014eea4u);
        botw::GuestLocal<sead::Vector3f> target;
        target->x =
            detail::readField<f32>(actor, 0x204) + detail::readField<f32>(actor, 0x200) * scale;
        target->y =
            detail::readField<f32>(actor, 0x214) + detail::readField<f32>(actor, 0x210) * scale;
        target->z =
            detail::readField<f32>(actor, 0x224) + detail::readField<f32>(actor, 0x220) * scale;
        botw::abi::call<void>(0x029505e4u, actor, target.ptr());
    } else if (botw::abi::call<s32>(
                   0x037b82e8u, this,
                   botw::GuestLocal<sead::SafeString>(sead::SafeString::fromGuestAddr(0x1014eeb8u))
                       .ptr()) == 1) {
        botw::abi::call<void>(0x02950880u, rawPtr(mActor));
    } else {
        const void* const src_pos = botw::abi::call<const void*>(0x0294ecd8u, rawPtr(mActor));
        botw::GuestLocal<AnimalAttackRawVec3> pos_copy;
        copyVec3Words(pos_copy.ptr(), src_pos);
        botw::abi::call<void>(0x029505e4u, rawPtr(mActor), pos_copy.ptr());
    }

    using EnemyType = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1014ee24u>;
    void* const actor = rawPtr(mActor);
    if (dynamicCast<EnemyType>(actor, 0xe8u) == nullptr || actor == nullptr ||
        botw::abi::call<s32>(0x0378da88u, detail::fieldPtr(actor, 0x844)) == 0) {
        setFailed();
        return;
    }

    botw::GuestLocal<AnimalAttackRawVec3> saved_pos;
    saved_pos->x = detail::readField<u32>(actor, 0x850);
    saved_pos->y = detail::readField<u32>(actor, 0x854);
    saved_pos->z = detail::readField<u32>(actor, 0x858);
    detail::writeField<u32>(this, 0x2c, static_cast<u32>(saved_pos->y));
    detail::writeField<u32>(this, 0x30, static_cast<u32>(saved_pos->z));
    detail::writeField<u32>(this, 0x28, static_cast<u32>(saved_pos->x));

    auto* const child = vcallGetCurrentChild();
    botw::GuestLocal<sead::SafeString> target_key(sead::SafeString::fromGuestAddr(0x1014eeccu));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x0288e668u});
    child->setDynamicParamImpl<0x0288e9a0u>(detail::fieldPtr(this, 0x28), target_key.ptr(),
                                            pmf.ptr());

    auto* const cur_child = vcallGetCurrentChild();
    if (aiIsChildFinished(cur_child)) {
        if (isAnimalAttackChild(this, 0x1014eec0u)) {
            copyVec3Words(detail::fieldPtr(this, 0x28), saved_pos.ptr());
            botw::abi::call<void>(0x0288d84cu, this);
            return;
        }

        if (!(isAnimalAttackChild(this, 0x1014eeb8u) &&
              detail::readField<u8>(detail::ptrOf(mIsUseAfterAttackState_s), 0) != 0u)) {
            setFinished();
            return;
        }

        void* const cur_actor = rawPtr(mActor);
        const f32 ax = detail::readField<f32>(cur_actor, 0x204);
        const f32 ay = detail::readField<f32>(cur_actor, 0x214);
        const f32 az = detail::readField<f32>(cur_actor, 0x224);
        const f32 sx = detail::readField<f32>(saved_pos.ptr(), 0x0);
        const f32 sy = detail::readField<f32>(saved_pos.ptr(), 0x4);
        const f32 sz = detail::readField<f32>(saved_pos.ptr(), 0x8);

        botw::GuestLocal<sead::Vector3f> diff;
        diff->x = sx - ax;
        diff->y = sy - ay;
        diff->z = sz - az;

        const f32 dx = static_cast<f32>(diff->x);
        const f32 dy = static_cast<f32>(diff->y);
        const f32 dz = static_cast<f32>(diff->z);
        const f32 sq_len = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (sq_len > detail::readGlobal<f32>(0x1014eea0u)) {
            const f32 half = detail::readGlobal<f32>(0x1014eeacu);
            const f32 three = detail::readGlobal<f32>(0x1014eeb0u);
            const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(sq_len)));
            const f32 inv = -std::fmaf(est * est, sq_len, -three) * (est * half);
            diff->x = dx * inv;
            diff->y = dy * inv;
            diff->z = dz * inv;
        }

        if (detail::readField<u8>(this, 0x34) == 0u) {
            botw::abi::call<void>(0x0288d8f4u, this);
            return;
        }

        if (botw::abi::call<u32>(0x02b6882cu, rawPtr(mActor), diff.ptr(), 0u, 1u, 0u,
                                 detail::readGlobal<f32>(0x1014eeb4u)) != 0u) {
            setFinished();
            return;
        }
        botw::abi::call<void>(0x0288d99cu, this);
        return;
    }

    if (aiIsChildFailed(vcallGetCurrentChild()))
        setFailed();
}

void SeqAnimalAttack::loadParams_() {
    getStaticParam(&mIsUseAfterAttackState_s, "IsUseAfterAttackState");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0288eb34, &SeqAnimalAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0288d640, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0288d694, &SeqAnimalAttack::init_);
BOTW_EXPORT(0x0288da44, &SeqAnimalAttack::calc_);
BOTW_EXPORT(0x0288e03c, &SeqAnimalAttack::loadParams_);

} // namespace uking::ai
