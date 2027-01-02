// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormBlownOff.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

/// Actor of the sandworm, as far as it is used here.
struct SandwormActor {
    BOTW_PAD(0x00, 0xf34);
    be<f32> mBodyAngle;
};
BOTW_CHECK_OFFSET(SandwormActor, mBodyAngle, 0xf34);

constexpr actor::RuntimeType kSandwormType{0x10488d50u, 0x1048a3b0u, 0x100976a4u};

struct SandwormDamageMgr {
    static constexpr u16 kFlag_Damaged = 2;

    BOTW_PAD(0x00, 0x18e);
    be<u16> mFlags;
};
BOTW_CHECK_OFFSET(SandwormDamageMgr, mFlags, 0x18e);

/// Moves the speed towards the target speed by a part of the difference, within limits.
f32 approachTargetSpeed(f32 speed, f32 rate, f32 max_step, f32 min_step) {
    constexpr f32 kTargetSpeed = 12.0f;
    const f32 difference = kTargetSpeed - speed;
    const f32 distance = std::fabs(difference);
    if (!(distance > min_step))
        return kTargetSpeed;

    const bool is_too_fast = difference < 0.0f;
    const f32 step = distance * rate;
    if (step > max_step)
        return is_too_fast ? speed - max_step : speed + max_step;
    if (step < min_step)
        return is_too_fast ? speed - min_step : speed + min_step;
    return std::fmaf(difference, rate, speed);
}

} // namespace

SandwormBlownOff* SandwormBlownOff::construct(SandwormBlownOff* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<SandwormBlownOff*>(detail::allocObject(0x98u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10097774u);

    self->mLimitDamage_s = nullptr;
    self->mSandOffsetSpeed_s = nullptr;
    self->mTargetSandOffset_s = nullptr;
    self->mTimer_s = nullptr;
    for (s32 off = 0x20; off <= 0x38; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }

    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x40));
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x60));

    self->mMoveTime = 0.0f;
    self->mTimer = {0.0f, 0.0f, 0.0f};
    self->mInitialLife = 0;
    self->mIsJustEntered = 1;
    return self;
}

bool SandwormBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a3bcu, 0x1048a3c0u, 0x10097654u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10097644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10097634u>>(type);
}

bool SandwormBlownOff::init_(sead::Heap* heap) { return true; }

void SandwormBlownOff::loadParams_() {
    getStaticParam(&mLimitDamage_s, "LimitDamage");
    getStaticParam(&mSandOffsetSpeed_s, "SandOffsetSpeed");
    getStaticParam(&mTargetSandOffset_s, "TargetSandOffset");
    getStaticParam(&mTimer_s, "Timer");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mDamageASName_s, "DamageASName");
    getStaticParam(&mSmallDamageASName_s, "SmallDamageASName");
    getStaticParam(&mDamageRigidName_s, "DamageRigidName");
}

void SandwormBlownOff::calc_() {
    constexpr u32 kGetCharacterController = 0x037966a8u;
    constexpr u32 kGetDamageMgr = 0x02b62bc8u;
    constexpr u32 kIsASFinished = 0x03794838u;
    constexpr u32 kReduceVelocity = 0x02b73a54u;
    constexpr u32 kReduceAngularVelocity = 0x02b744a0u;

    auto* owner = detail::ptrOf(mActor);
    if (auto* controller = botw::abi::call<void*>(kGetCharacterController, owner)) {
        if (!updateIsMoving(controller) || !blowOff(controller))
            botw::abi::call<void>(kReduceVelocity, controller, 0.85f);
        botw::abi::call<void>(kReduceAngularVelocity, controller, 0.5f);
    }

    mTimer.update();
    if (!mTimer.isRunning() || getDamage() >= *detail::ptrOf(mLimitDamage_s))
        setFinished();

    auto* damage_mgr = botw::abi::call<SandwormDamageMgr*>(kGetDamageMgr, owner);
    if (mIsJustEntered == 0 && damage_mgr != nullptr &&
        (damage_mgr->mFlags & SandwormDamageMgr::kFlag_Damaged) != 0) {
        if (isDamageRigidHit(damage_mgr) && *mDamageASName_s.cstr() != '\0')
            playAS(mDamageASName_s);
        else if (*mSmallDamageASName_s.cstr() != '\0')
            playAS(mSmallDamageASName_s);
    } else {
        mIsJustEntered = 0;
    }

    if (botw::abi::call<u32>(kIsASFinished, this, 0, 0) != 0)
        playAS(mASName_s);
}

/// Whether the actor is on the ground with nothing in its way, or was so a moment ago.
bool SandwormBlownOff::updateIsMoving(void* controller) {
    constexpr u32 kIsOnGround = 0x02b16fe8u;
    constexpr f32 kMoveTime = 10.0f;
    if (botw::abi::call<s32>(kIsOnGround, controller) != 0 && isPathClear(controller)) {
        mMoveTime = kMoveTime;
        return true;
    }
    if (!(mMoveTime > 0.0f))
        return false;
    mMoveTime = mMoveTime - actor::getDeltaTime();
    return mMoveTime > 0.0f;
}

/// Whether nothing is between the actor and its bones, or right below them.
bool SandwormBlownOff::isPathClear(void* controller) {
    constexpr u32 kGetPosition = 0x0344c0b8u;
    constexpr u32 kCheckPath = 0x02393060u;
    if (!mFirstBone.mKey.isValid() || !mSecondBone.mKey.isValid())
        return false;
    const auto* model = detail::ptrOf(actor::actorView(mActor)->mModel);
    if (model == nullptr)
        return false;

    botw::GuestLocal<sead::Vector3f> first_pos(
        actor::getTranslation(actor::getBoneWorldMtx(model, mFirstBone.mKey)));
    botw::GuestLocal<sead::Vector3f> second_pos(
        actor::getTranslation(actor::getBoneWorldMtx(model, mSecondBone.mKey)));
    botw::GuestLocal<sead::Vector3f> pos{};
    botw::abi::call<void>(kGetPosition, controller, pos.ptr());
    pos->y = pos->y + 1.0f;
    return botw::abi::call<s32>(kCheckPath, this, pos.ptr(), first_pos.ptr(), second_pos.ptr()) !=
           0;
}

/// Accelerates the actor backwards. Returns false if that gives no velocity.
bool SandwormBlownOff::blowOff(void* controller) {
    constexpr u32 kRotateVector = 0x03c6fe08u;
    constexpr u32 kGetVelocity = 0x0344a890u;
    constexpr u32 kSetVelocity = 0x0344ae90u;
    constexpr u32 kPow = 0x0421067cu;
    constexpr f32 kBodyAngle = -0.17453292f;
    constexpr f32 kReduceRatio = 0.8f;
    constexpr f32 kMaxAcceleration = 0.65f;
    constexpr f32 kMinAcceleration = 0.05f;

    if (auto* sandworm = actor::dynamicCast<SandwormActor, kSandwormType>(detail::ptrOf(mActor))) {
        sandworm->mBodyAngle = kBodyAngle;
    }

    botw::GuestLocal<sead::Vector3f> direction(sead::Vector3f{0.0f, 0.0f, -1.0f});
    botw::abi::call<void>(kRotateVector, &actor::actorView(mActor)->mMtx, direction.ptr(),
                          direction.ptr());
    botw::GuestLocal<sead::Vector3f> velocity{};
    botw::abi::call<void>(kGetVelocity, controller, velocity.ptr());
    const f32 speed = std::fmaf(velocity->z, direction->z,
                                velocity->x * direction->x + velocity->y * direction->y);

    const f32 rate = 1.0f - botw::abi::call<f32>(kPow, kReduceRatio, actor::getDeltaTime());
    const f32 max_step = kMaxAcceleration * actor::getDeltaTime();
    const f32 min_step = kMinAcceleration * actor::getDeltaTime();
    const f32 new_speed = approachTargetSpeed(speed, rate, max_step, min_step);
    direction->x = direction->x * new_speed;
    direction->y = direction->y * new_speed;
    direction->z = direction->z * new_speed;
    if (direction->x == 0.0f && direction->y == 0.0f && direction->z == 0.0f)
        return false;

    direction->y = velocity->y;
    botw::abi::call<void>(kSetVelocity, controller, direction.ptr());
    return true;
}

/// Damage that the actor took since the action started.
s32 SandwormBlownOff::getDamage() const {
    constexpr s32 kGetLife = 0x2bc;
    const auto* life = detail::vcallAt<const be<s32>*>(detail::ptrOf(mActor),
                                                       actor::ActorView::kVtableOffset, kGetLife);
    const s32 current_life = life != nullptr ? static_cast<s32>(*life) : 1;
    return static_cast<s32>(static_cast<u32>(static_cast<s32>(mInitialLife)) -
                            static_cast<u32>(current_life));
}

bool SandwormBlownOff::isDamageRigidHit(const void* damage_mgr) const {
    constexpr u32 kGetSensorGroupName = 0x02c19610u;
    constexpr u32 kFindRigidBody = 0x037a7f44u;
    constexpr s32 kDamageMgrVtable = 0x1c;
    constexpr s32 kIsHit = 0x134;
    if (*mDamageRigidName_s.cstr() == '\0')
        return false;

    const auto* group = botw::abi::call<const sead::SafeString*>(kGetSensorGroupName);
    group->callAssureTermination();
    const char* const group_name = group->cstr();
    mDamageRigidName_s.callAssureTermination();
    auto* rigid_body = botw::abi::call<void*>(kFindRigidBody, detail::ptrOf(mActor), group_name,
                                              mDamageRigidName_s.cstr());
    return rigid_body != nullptr &&
           detail::vcallAt<u32>(damage_mgr, kDamageMgrVtable, kIsHit, rigid_body) != 0;
}

void SandwormBlownOff::playAS(const sead::SafeString& name) {
    constexpr u32 kPlayAS = 0x037946f0u;
    name.callAssureTermination();
    botw::abi::call<void>(kPlayAS, this, name.cstr(), 0, 0, 0, -1.0f);
}

void SandwormBlownOff::leave_() {
    mFirstBone.mKey.mModelUnitIndex = -1;
    mFirstBone.mKey.mBoneIndex = -1;
    mSecondBone.mKey.mModelUnitIndex = -1;
    mSecondBone.mKey.mBoneIndex = -1;
    if (auto* sandworm = actor::dynamicCast<SandwormActor, kSandwormType>(detail::ptrOf(mActor))) {
        sandworm->mBodyAngle = 0.0f;
    }
}

BOTW_EXPORT(0x02392cc4, &SandwormBlownOff::construct);
BOTW_EXPORT(0x023931dc, &SandwormBlownOff::calc_);
BOTW_EXPORT(0x023938c4, &SandwormBlownOff::leave_);
BOTW_EXPORT(0x02393d80, &SandwormBlownOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02392eac, &SandwormBlownOff::init_);
BOTW_EXPORT(0x02393964, &SandwormBlownOff::loadParams_);

} // namespace uking::action
