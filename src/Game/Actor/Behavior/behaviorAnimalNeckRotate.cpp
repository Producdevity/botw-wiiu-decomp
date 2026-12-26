// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAnimalNeckRotate.h"

#include <cmath>
#include <numbers>

#include "Game/Actor/Action/actionMath.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct NeckJoint {
    BOTW_PAD(0x00, 0x74);
    be<s16> mModelUnitIndex;
    be<s16> mBoneIndex;
    BOTW_PAD(0x78, 0xb8);
};
BOTW_CHECK_OFFSET(NeckJoint, mModelUnitIndex, 0x74);
BOTW_CHECK_OFFSET(NeckJoint, mBoneIndex, 0x76);
BOTW_CHECK_SIZE(NeckJoint, 0x130);

struct AnimalNeckCtrlView {
    BOTW_PAD(0x00, 0x10);
    sead::Buffer<NeckJoint> mJoints;
    BOTW_PAD(0x18, 0x4c);
    be<f32> mAngle;
    BOTW_PAD(0x68, 0x04);
    be<f32> mYawMin;
    be<f32> mYawTarget;
    be<f32> mPitchMin;
    be<f32> mPitchTarget;
    BOTW_PAD(0x7c, 0x2c);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(AnimalNeckCtrlView, mAngle, 0x64);
BOTW_CHECK_OFFSET(AnimalNeckCtrlView, mFlags, 0xa8);
BOTW_CHECK_OFFSET(AnimalNeckCtrlView, mYawMin, 0x6c);
BOTW_CHECK_OFFSET(AnimalNeckCtrlView, mYawTarget, 0x70);
BOTW_CHECK_OFFSET(AnimalNeckCtrlView, mPitchMin, 0x74);
BOTW_CHECK_OFFSET(AnimalNeckCtrlView, mPitchTarget, 0x78);
BOTW_CHECK_OFFSET(AnimalNeckCtrlView, mJoints, 0x10);

struct SkeletonResource {
    BOTW_PAD(0x00, 0x14);
    be<u32> mBonesOffset;
};
BOTW_CHECK_OFFSET(SkeletonResource, mBonesOffset, 0x14);

struct SkeletonBone {
    BOTW_PAD(0x00, 0x06);
    be<u16> mIndex;
    BOTW_PAD(0x08, 0x38);
};
BOTW_CHECK_SIZE(SkeletonBone, 0x40);

/// Bone of the skeleton that a joint of the neck moves, or null if the model has none.
const SkeletonBone* findBone(const ModelView* model, const NeckJoint& joint) {
    const auto* unit =
        dynamicCast<ModelUnitView, RuntimeType{0x10486344u, 0x10486b2cu, 0x10178bd8u},
                    ModelUnitView::kVtableOffset>(
            detail::ptrOf(*model->getUnitEntry(joint.mModelUnitIndex)));
    if (unit == nullptr)
        return nullptr;
    const auto* holder = detail::ptrOf(unit->mSkeleton);
    if (holder == nullptr)
        return nullptr;
    const auto* skeleton = static_cast<const SkeletonResource*>(detail::ptrOf(*holder));
    if (skeleton == nullptr)
        return nullptr;

    const s32 bone_index = joint.mBoneIndex;
    const u32 offset = skeleton->mBonesOffset;
    const u32 bones = offset != 0u ? botw::host_to_guest(&skeleton->mBonesOffset) + offset : 0u;
    return botw::guest_to_host<const SkeletonBone>(
        bones + static_cast<u32>(bone_index) * static_cast<u32>(sizeof(SkeletonBone)));
}

/// Direction on the ground.
struct Direction {
    f32 x;
    f32 z;

    f32 dot(const Direction& other) const { return std::fma(z, other.z, x * other.x + 0.0f); }
    f32 cross(const Direction& other) const { return std::fma(x, other.z, -(z * other.x)); }
    void normalize() {
        const f32 squared_length = std::fma(x, x, z * z);
        if (squared_length > 0.0f) {
            const f32 inverse_length = detail::invSqrt(squared_length);
            x *= inverse_length;
            z *= inverse_length;
        }
    }
};

f32 getAngle(const Direction& a, const Direction& b) {
    const f32 cosine = a.dot(b);
    return botw::abi::call<f32>(0x04211114u, cosine < -1.0f  ? -1.0f
                                             : cosine > 1.0f ? 1.0f
                                                             : cosine);
}

/// Moves an angle towards the target: by a part of the difference, but neither too little nor
/// more than half a turn.
f32 chaseAngle(f32 angle, f32 target) {
    static constexpr f32 kRate = 0.7f;
    static constexpr f32 kMinStep = 0.01f;
    static constexpr f32 kMaxStep = std::numbers::pi_v<f32>;

    const f32 difference = target - angle;
    if (!(std::fabs(difference) > kMinStep))
        return target;
    const f32 step = std::fabs(difference) * kRate;
    if (step > kMaxStep)
        return angle + (difference >= 0.0f ? kMaxStep : -kMaxStep);
    if (step < kMinStep)
        return angle + (difference >= 0.0f ? kMinStep : -kMinStep);
    return std::fma(difference, kRate, angle);
}

void setNeckAngle(AnimalNeckCtrlView* ctrl, f32 angle) {
    botw::GuestLocal<be<f32>> angle_arg(angle);
    botw::abi::call<void>(0x0318f2f4u, ctrl, angle_arg.ptr(), 0u);
}

/// Vector that the game marks as not set.
sead::Vector3f getUnsetVector() {
    if (detail::readGlobal<u32>(0x10485d38u) == 0u) {
        detail::writeGlobal<u32>(0x10485d38u, 1u);
        detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
    }
    const f32 value = detail::readGlobal<f32>(0x10486b1cu);
    return {value, value, value};
}

bool isSet(const sead::Vector3f& v) {
    return !std::isnan(static_cast<f32>(v.x)) && !std::isnan(static_cast<f32>(v.y)) &&
           !std::isnan(static_cast<f32>(v.z));
}
#endif
} // namespace

void AnimalNeckRotate::destroy(AnimalNeckRotate* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, &self->mBoneAccess[0], 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void AnimalNeckRotate::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = actorView(mActor);
    botw::abi::call<void>(0x029505e4u, actor, botw::abi::call<void*>(0x0294ecd8u, actor));

    const auto* model = detail::ptrOf(actorView(mActor)->mModel);
    auto* ctrl = botw::abi::call<AnimalNeckCtrlView*>(0x02b757a8u, actorView(mActor));
    if (model == nullptr || ctrl == nullptr)
        return;

    if (ctrl->mJoints.size() > 0) {
        const auto& joint = ctrl->mJoints[static_cast<u32>(ctrl->mJoints.size() - 1)];
        if (const auto* bone = findBone(model, joint)) {
            botw::GuestLocal<BoneKey> key;
            key->mModelUnitIndex = static_cast<s16>(joint.mModelUnitIndex);
            key->mBoneIndex = static_cast<s16>(bone->mIndex);
            botw::abi::call<void>(0x03988720u, &mBoneAccess[0], model, key.ptr());
        }
    }

    if (static_cast<f32>(*mRotRate_s) < 0.0f)
        ctrl->mYawTarget = static_cast<f32>(ctrl->mYawMin);
    else
        botw::abi::call<void>(0x0318f55cu, ctrl, detail::ptrOf(mRotRate_s));
    if (static_cast<f32>(*mResetRotRate_s) < 0.0f)
        ctrl->mPitchTarget = static_cast<f32>(ctrl->mPitchMin);
    else
        botw::abi::call<void>(0x0318f588u, ctrl, detail::ptrOf(mResetRotRate_s));
#endif
}

void AnimalNeckRotate::calc() {
#if BOTW_GUEST_LAYOUT
    static constexpr u32 kLimitReached = 1u << 1;
    static constexpr u32 kClearedAtLimit = 0xc02u;

    auto* actor = actorView(mActor);
    botw::abi::call<void>(0x029508acu, actor, botw::abi::call<void*>(0x0294ecd8u, actor));
    auto* ctrl = botw::abi::call<AnimalNeckCtrlView*>(0x02b757a8u, actorView(mActor));
    if (ctrl == nullptr)
        return;

    actor = actorView(mActor);
    Direction front{actor->mMtx[0][2], actor->mMtx[2][2]};
    front.normalize();

    Direction neck = front;
    const auto* bone = detail::fieldPtr<const BoneKey>(&mBoneAccess[0], 0);
    if (bone->isValid()) {
        const Mtx34 bone_mtx = getBoneWorldMtx(detail::ptrOf(actor->mModel), *bone);
        neck = {bone_mtx[0][0], bone_mtx[2][0]};
        neck.normalize();
        const f32 angle = getAngle(front, neck);
        setNeckAngle(ctrl,
                     chaseAngle(ctrl->mAngle, angle * (front.cross(neck) >= 0.0f ? 1.0f : -1.0f)));
    } else {
        setNeckAngle(ctrl, 0.0f);
    }

    if (*mLimitAngleLR_s < 0.0f)
        return;

    const sead::Vector3f unset = getUnsetVector();
    botw::GuestLocal<sead::Vector3f> head(unset);
    botw::GuestLocal<sead::Vector3f> target(unset);
    botw::abi::call<void>(0x0318b0b4u, ctrl, head.ptr());
    botw::abi::call<void>(0x0318da8cu, ctrl, target.ptr());

    Direction to_target{-neck.x, -neck.z};
    if (isSet(*head) && isSet(*target))
        to_target = {target->x - head->x, target->z - head->z};
    to_target.normalize();

    if (getAngle(neck, to_target) > *mLimitAngleLR_s)
        ctrl->mFlags = ctrl->mFlags & ~kClearedAtLimit;
    else
        ctrl->mFlags = ctrl->mFlags | kLimitReached;
#endif
}

void AnimalNeckRotate::leave() {
#if BOTW_GUEST_LAYOUT
    auto* ctrl = botw::abi::call<AnimalNeckCtrlView*>(0x02b757a8u, mActor.raw());
    if (!ctrl)
        return;
    botw::abi::call<void>(0x02950880u, mActor.raw());
    botw::GuestLocal<be<f32>> zero(0.0f);
    botw::abi::call<void>(0x0318f2f4u, ctrl, zero.ptr(), 0u);
    ctrl->mYawTarget = static_cast<f32>(ctrl->mYawMin);
    ctrl->mPitchTarget = static_cast<f32>(ctrl->mPitchMin);
#endif
}

BOTW_EXPORT(0x029ae7b4, &AnimalNeckRotate::destroy);
BOTW_EXPORT(0x029ae810, &AnimalNeckRotate::enter);
BOTW_EXPORT(0x029aea10, &AnimalNeckRotate::calc);
BOTW_EXPORT(0x029af048, &AnimalNeckRotate::leave);

} // namespace uking::behavior
