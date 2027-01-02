// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChemicalStayObject.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionVector.h"

namespace uking::action {

namespace {

constexpr actor::RuntimeType kActorType{0x10485cd8u, 0x10485cdcu, 0x1002bb68u};

/// Parameters of a chemical object.
struct ChemicalStayParams {
    enum Flag : u32 {
        Flag_Burnable = 0x1,
        Flag_Conductive = 0x8,
        Flag_Electric = 0x100,
        Flag_Icy = 0x8000,
    };

    BOTW_PAD(0x00, 0x19c);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(ChemicalStayParams, mFlags, 0x19c);

/// Chemical object of an actor.
struct ChemicalStayChemical {
    static constexpr u8 kStateFlag_NotBurnable = 1;
    static constexpr u8 kStateFlag_NotElectric = 4;
    static constexpr u8 kBurnState_Burning = 2;

    bool hasFlag(ChemicalStayParams::Flag flag) const {
        return (detail::ptrOf(mParams)->mFlags & flag) != 0;
    }
    bool canBurn() const {
        return hasFlag(ChemicalStayParams::Flag_Burnable) &&
               (mStateFlags & kStateFlag_NotBurnable) == 0;
    }
    bool isElectric() const {
        return (hasFlag(ChemicalStayParams::Flag_Electric) &&
                hasFlag(ChemicalStayParams::Flag_Conductive) &&
                (mStateFlags & kStateFlag_NotElectric) == 0) ||
               mElectricTime > 0.0f;
    }

    BOTW_PAD(0x00, 0x14);
    gptr<const ChemicalStayParams> mParams;
    BOTW_PAD(0x18, 0x6e);
    u8 mStateFlags;
    BOTW_PAD(0x87, 0x01);
    u8 mBurnState;
    BOTW_PAD(0x89, 0xf7);
    be<f32> mElectricTime;
};
BOTW_CHECK_OFFSET(ChemicalStayChemical, mParams, 0x14);
BOTW_CHECK_OFFSET(ChemicalStayChemical, mStateFlags, 0x86);
BOTW_CHECK_OFFSET(ChemicalStayChemical, mBurnState, 0x88);
BOTW_CHECK_OFFSET(ChemicalStayChemical, mElectricTime, 0x180);

constexpr u32 kIsLinked = 0x0378da88u;
constexpr u32 kResetLink = 0x0378da14u;
constexpr u32 kClearParent = 0x0378b1f0u;
constexpr u32 kSetChemicalEnabled = 0x031983c8u;
constexpr u32 kSetChemicalNotBurnable = 0x03197e04u;

ChemicalStayChemical* getChemical(const gptr<ksys::act::Actor>& owner) {
    constexpr s32 kGetChemical = 0x30c;
    return detail::vcallAt<ChemicalStayChemical*>(detail::ptrOf(owner),
                                                  actor::ActorView::kVtableOffset, kGetChemical);
}

actor::ActorView* getParent(const gptr<ksys::act::Actor>& owner) {
    constexpr u32 kGetParent = 0x0378af6cu;
    return actor::dynamicCast<actor::ActorView, kActorType>(
        botw::abi::call<void*>(kGetParent, detail::ptrOf(owner)));
}

/// Asks the actor of a link to delete itself.
void deleteActor(const actor::ProcLink& link) {
    constexpr u32 kHasActor = 0x030e1054u;
    constexpr u32 kDeleteActor = 0x030e0984u;

    actor::ActorAccess access;
    access.acquire<kActorType>(link);
    if (botw::abi::call<u32>(kHasActor, access.ptr()) == 0u)
        botw::abi::call<void>(kDeleteActor, access.ptr(), 0u);
}

/// Random number between -range and range.
f32 getRandomOffset(f32 range) {
    const f32 random = actor::globalRandom()->getF32();
    return std::fmaf(random, range - -range, -range);
}

void scaleVector(sead::Vector3f& vector, f32 factor) {
    vector.x = vector.x * factor;
    vector.y = vector.y * factor;
    vector.z = vector.z * factor;
}

} // namespace

ChemicalStayObject* ChemicalStayObject::construct(ChemicalStayObject* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<ChemicalStayObject*>(detail::allocObject(0x128u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1002bd04u);

    for (s32 off = 0x10; off < 0x34; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeField<u32>(self, 0x3c, 0u);

    for (s32 off = 0x40; off < 0x50; off += 4)
        detail::writeField<u32>(self, off, 0u);

    self->mScaleStep = 0.0f;
    self->mTargetScale = 1.0f;
    self->mIsBound = 0;
    self->mVelocityRate = 0.0f;
    self->mCurveAngle = 0.0f;
    detail::writeField<f32>(self, 0x64, 0.0f);
    self->mCreatedNum = 0;
    detail::writeField<u32>(self, 0x6c, 0u);
    self->mIsFirstCreate = 0;
    self->mDeleteTimer.start(0.0f, 0.0f);
    self->mSwayTimer.start(0.0f, 0.0f);
    self->mCreateTimer.start(0.0f, 0.0f);

    botw::abi::call<void>(0x0312534cu, &self->mAttachment);
    botw::abi::call<void>(0x0378dca0u, &self->mParentLink);
    self->mCreatedLinks.mSize = 0;
    self->mCreatedLinks.mBuffer = nullptr;
    return self;
}

void ChemicalStayObject::destroy(ChemicalStayObject* self, u32 flags) {
    constexpr u32 kVtable = 0x1002bd04u;
    constexpr u32 kDestroyBoneKey = 0x039883bcu;
    constexpr u32 kDestroyParams = 0x030eb73cu;
    constexpr u32 kDestroyMembers = 2;
    constexpr u32 kFreeMemory = 1;
    if (self == nullptr)
        return;

    detail::writeGuestPtr(self, 0x0c, kVtable);
    self->destroyCreatedLinks();
    botw::abi::call<void>(kResetLink, &self->mParentLink);
    botw::abi::call<void>(kDestroyBoneKey, &self->mAttachment.mBoneKey, kDestroyMembers);
    botw::abi::call<void>(kResetLink, &self->mAttachment.mLink);
    botw::abi::call<void>(kDestroyParams, &self->mParams, kDestroyMembers);
    if ((flags & kFreeMemory) != 0)
        detail::freeObject(self);
}

/// Deletes the actors that this action created, and frees the links to them.
void ChemicalStayObject::destroyCreatedLinks() {
    constexpr u32 kHeapMgr = 0x1046c8b0u;
    constexpr u32 kFindContainHeap = 0x030a9eb8u;
    constexpr s32 kHeapVtableOffset = 0x0c;
    constexpr s32 kFree = 0x3c;
    if (detail::ptrOf(mCreatedLinks.mBuffer) == nullptr)
        return;

    for (s32 i = 0; i < mCreatedLinks.size(); ++i) {
        if (botw::abi::call<u32>(kIsLinked, &mCreatedLinks[static_cast<u32>(i)]) != 0u)
            deleteActor(mCreatedLinks[static_cast<u32>(i)]);
    }
    if (detail::ptrOf(mCreatedLinks.mBuffer) == nullptr)
        return;

    for (s32 i = 0; i < mCreatedLinks.size(); ++i)
        botw::abi::call<void>(kResetLink, detail::ptrOf(mCreatedLinks.mBuffer) + i);
    auto* heap = botw::abi::call<void*>(kFindContainHeap, detail::readGlobalPtr(kHeapMgr),
                                        detail::ptrOf(mCreatedLinks.mBuffer));
    detail::vcallAt<void>(heap, kHeapVtableOffset, kFree, detail::ptrOf(mCreatedLinks.mBuffer));
    mCreatedLinks.mSize = 0;
    mCreatedLinks.mBuffer = nullptr;
}

bool ChemicalStayObject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c74u, 0x10487c70u, 0x1002bb78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002bb58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002bb48u>>(type);
}

void ChemicalStayObject::loadParams_() {
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mDeleteTime_s, "DeleteTime");
    getStaticParam(&mCurveAng_s, "CurveAng");
    getStaticParam(&mReduceVelRate_s, "ReduceVelRate");
    getStaticParam(&mCurveAngRandomRange_s, "CurveAngRandomRange");
    getStaticParam(&mReduceVelRandomRange_s, "ReduceVelRandomRange");
    getStaticParam(&mSideAmplitude_s, "SideAmplitude");
    getStaticParam(&mIsBindToGeneratedActor_s, "IsBindToGeneratedActor");
    getStaticParam(&mIsChemicalAttack_s, "IsChemicalAttack");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getStaticParam(&mBindOffset_s, "BindOffset");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mCreateLimit_m, "CreateLimit");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
}

void ChemicalStayObject::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr f32 kMaxSwayPhase = 1.5707964f;
    constexpr f32 kSwayRate = 0.07853982f;
    constexpr f32 kCreateInterval = 5.0f;
    constexpr u32 kActorFlag_Bound = 0x2000;
    (void)params;

    startGrowing();
    startAttack(resetChemical());

    mIsBound = 0;
    mDeleteTimer.start(*detail::ptrOf(mDeleteTime_s), -1.0f);
    const f32 phase = actor::globalRandom()->getF32() * kMaxSwayPhase;
    mSwayTimer.start(phase, kSwayRate * std::fmaf(actor::globalRandom()->getF32(), 0.55f, 0.95f));
    if (detail::readBool(*detail::ptrOf(mIsBindToGeneratedActor_s))) {
        auto* owner = actor::actorView(mActor);
        owner->mFlags = owner->mFlags | kActorFlag_Bound;
    }

    const f32 velocity_offset = getRandomOffset(*detail::ptrOf(mReduceVelRandomRange_s));
    mVelocityRate = std::clamp(*detail::ptrOf(mReduceVelRate_s) + velocity_offset, 0.1f, 0.99f);
    f32 curve_angle = 0.0f;
    if (std::fabs(*detail::ptrOf(mCurveAng_s)) > std::numeric_limits<f32>::epsilon()) {
        const f32 angle_offset = getRandomOffset(*detail::ptrOf(mCurveAngRandomRange_s));
        curve_angle = *detail::ptrOf(mCurveAng_s) + angle_offset;
    }
    mCurveAngle = curve_angle;

    mCreatedNum = 0;
    mIsFirstCreate = 1;
    mLastCreatePos = actor::actorView(mActor)->getPosition();
    mCreateTimer.start(kCreateInterval, -1.0f);
}

/// Starts to grow from a part of the scale that the actor was created with.
void ChemicalStayObject::startGrowing() {
    auto* owner = actor::actorView(mActor);
    mTargetScale = owner->mScale.x;
    const auto scale_time = static_cast<f32>(static_cast<s32>(*detail::ptrOf(mScaleTime_m)));
    if (!(scale_time > 1.0f)) {
        mScaleStep = 0.0f;
        return;
    }
    const f32 step = owner->mScale.x / scale_time;
    mScaleStep = step;
    owner->mScale = sead::Vector3f::ones();
    scaleVector(owner->mScale, step);
}

/// Resets the chemical object of the actor, and returns the attributes for the attack.
u32 ChemicalStayObject::resetChemical() {
    constexpr u32 kResetChemical = 0x03195b04u;
    constexpr u32 kIgnite = 0x031979fcu;
    constexpr u32 kAttribute_Default = 0x18;
    constexpr u32 kAttribute_Fire = 0x200;
    constexpr u32 kAttribute_Ice = 0x400;
    constexpr u32 kAttribute_Electric = 0x800;

    // Shifting by more than 31 gives 0 on the console.
    const u32 shift = static_cast<u32>(static_cast<s32>(*detail::ptrOf(mAtAttr_s))) & 0x3fu;
    const u32 attributes = static_cast<u32>(u64{1} << shift) | kAttribute_Default;
    auto* chemical = getChemical(mActor);
    if (chemical == nullptr)
        return attributes;

    botw::abi::call<void>(kResetChemical, chemical);
    botw::abi::call<void>(kSetChemicalNotBurnable, chemical, 0);
    botw::abi::call<void>(kSetChemicalEnabled, chemical, 1);
    if (chemical->canBurn())
        botw::abi::call<void>(kIgnite, chemical, 0, 2, 0, 1, 0);

    if (*detail::ptrOf(mAtAttr_s) != 0)
        return attributes;
    if (chemical->mBurnState == ChemicalStayChemical::kBurnState_Burning)
        return kAttribute_Fire | kAttribute_Default;
    if (chemical->hasFlag(ChemicalStayParams::Flag_Icy))
        return kAttribute_Ice | kAttribute_Default;
    if (chemical->isElectric())
        return kAttribute_Electric | kAttribute_Default;
    return attributes;
}

void ChemicalStayObject::startAttack(u32 attributes) {
    constexpr u32 kGetSensorGroupName = 0x02c1960cu;
    constexpr u32 kFindRigidBody = 0x037a7f44u;
    constexpr u32 kSetTransform = 0x03486cd4u;
    constexpr u32 kResetSensor = 0x02c199ecu;
    constexpr u32 kRegisterSensor = 0x02c19d74u;
    constexpr u32 kGetAttackMgr = 0x02c199c0u;
    constexpr u32 kStartAttack = 0x02c14f90u;
    constexpr u32 kAttackType_Default = 0x10;
    constexpr u32 kAttackType_Chemical = 0x800;

    const u32 type = detail::readBool(*detail::ptrOf(mIsChemicalAttack_s)) ? kAttackType_Chemical
                                                                           : kAttackType_Default;
    auto* owner = actor::actorView(mActor);
    const auto* group = botw::abi::call<const sead::SafeString*>(kGetSensorGroupName);
    group->callAssureTermination();
    auto* body = botw::abi::call<void*>(kFindRigidBody, owner, group->cstr(),
                                        botw::guest_rodata_cstr("AtkBody"));
    if (body == nullptr)
        return;

    botw::abi::call<void>(kSetTransform, body, &owner->mMtx, 1);
    botw::abi::call<void>(kResetSensor, body, 0);
    botw::abi::call<void>(kRegisterSensor, body, owner, 0);
    auto* attack_mgr = botw::abi::call<void*>(kGetAttackMgr, owner);
    botw::abi::call<void>(kStartAttack, attack_mgr, type, attributes,
                          static_cast<s32>(*detail::ptrOf(mAttackPower_m)), 0, 0, 1, -1, 0,
                          static_cast<s32>(*detail::ptrOf(mAtMinDamage_m)), -1, 0.0f);
}

void ChemicalStayObject::calc_() {
    constexpr u32 kUpdateCreation = 0x02141a18u;

    if (!detail::readBool(*detail::ptrOf(mIsBindToGeneratedActor_s))) {
        if (auto* body = detail::ptrOf(actor::actorView(mActor)->mMainBody))
            fly(body);
    } else if (mIsBound == 0) {
        bindToParent();
    } else if (botw::abi::call<s32>(kIsLinked, &mParentLink) == 0) {
        setFinished();
    }

    botw::abi::call<void>(kUpdateCreation, this);
    grow();

    if (!(*detail::ptrOf(mDeleteTime_s) > 0.0f))
        return;
    mDeleteTimer.update();
    if (!mDeleteTimer.isRunning())
        finish();
}

/// Slows the object down while it moves in a curve and sways from side to side.
void ChemicalStayObject::fly(void* body) {
    constexpr u32 kGetVelocity = 0x03488b40u;
    constexpr u32 kSetVelocity = 0x03489708u;
    constexpr u32 kMakeRotation = 0x0203d528u;
    constexpr u32 kCross = 0x03c6fc8cu;
    constexpr u32 kSin = 0x02034470u;
    constexpr u32 kUp = 0x10549de8u;
    constexpr f32 kEpsilon = std::numeric_limits<f32>::epsilon();
    const auto* up = &botw::global_at<sead::Vector3f, kUp>();

    botw::GuestLocal<sead::Vector3f> velocity{};
    botw::abi::call<void>(kGetVelocity, velocity.ptr(), body);
    const f32 speed = detail::normalize(*velocity) * mVelocityRate;

    const f32 angle = mCurveAngle;
    if (std::fabs(angle) > kEpsilon) {
        botw::GuestLocal<std::array<std::array<be<f32>, 3>, 3>> rotation{};
        botw::abi::call<void>(kMakeRotation, rotation.ptr(), up, angle);
        const auto rotate = [&](const std::array<be<f32>, 3>& row) {
            return std::fmaf(row[2], velocity->z,
                             std::fmaf(row[0], velocity->x, row[1] * velocity->y));
        };
        *velocity = {rotate((*rotation)[0]), rotate((*rotation)[1]), rotate((*rotation)[2])};
    }
    scaleVector(*velocity, speed);

    if (std::fabs(*detail::ptrOf(mSideAmplitude_s)) > kEpsilon) {
        const auto* owner = actor::actorView(mActor);
        botw::GuestLocal<sead::Vector3f> front(
            sead::Vector3f{owner->mMtx[0][2], owner->mMtx[1][2], owner->mMtx[2][2]});
        detail::normalize(*front);
        botw::GuestLocal<sead::Vector3f> side{};
        botw::abi::call<void>(kCross, front.ptr(), up, side.ptr());
        detail::normalize(*side);

        scaleVector(*side, botw::abi::call<f32>(kSin, static_cast<f32>(mSwayTimer.mValue)));
        mSwayTimer.update();
        scaleVector(*side, *detail::ptrOf(mSideAmplitude_s));
        velocity->x = velocity->x + side->x;
        velocity->y = velocity->y + side->y;
        velocity->z = velocity->z + side->z;
    }
    botw::abi::call<void>(kSetVelocity, body, velocity.ptr(), kEpsilon);
}

/// Takes over the parent of the actor, and then follows its bone.
void ChemicalStayObject::bindToParent() {
    constexpr u32 kAcquireLink = 0x0378dce8u;
    constexpr u32 kCopyLink = 0x0378dc60u;
    constexpr u32 kCopyMtx = 0x03c6fe5cu;
    constexpr u32 kAttach = 0x03798804u;
    constexpr s32 kResetBoneKey = 0x54;

    auto* parent = getParent(mActor);
    if (parent != nullptr) {
        if (botw::abi::call<s32>(kIsLinked, &mParentLink) == 0)
            botw::abi::call<void>(kAcquireLink, &mParentLink, parent, 0);
        botw::abi::call<void>(kClearParent, detail::ptrOf(mActor), 0);
    }
    if (botw::abi::call<s32>(kIsLinked, &mParentLink) == 0)
        return;

    botw::abi::call<void>(kCopyLink, &mAttachment.mLink, &mParentLink);
    detail::vcallAt<void>(&mAttachment, Attachment::kVtableOffset, kResetBoneKey,
                          &mAttachment.mLink);
    if (*mBindNodeName_s.cstr() != '\0') {
        mBindNodeName_s.callAssureTermination();
        mAttachment.mBoneName = mBindNodeName_s.mStringTop;
        mAttachment.mBoneKey.mBoneIndex = -1;
        mAttachment.mBoneKey.mModelUnitIndex = -1;
    }
    botw::GuestLocal<actor::Mtx34> offset(actor::makeTranslation(*detail::ptrOf(mBindOffset_s)));
    botw::abi::call<void>(kCopyMtx, offset.ptr(), &mAttachment.mOffset);
    botw::abi::call<void>(kAttach, detail::ptrOf(mActor), &mAttachment);
    mIsBound = 1;
}

void ChemicalStayObject::grow() {
    auto* owner = actor::actorView(mActor);
    f32 scale = owner->mScale.x + mScaleStep;
    if (scale > mTargetScale)
        scale = mTargetScale;
    owner->mScale = sead::Vector3f::ones();
    scaleVector(owner->mScale, scale);
}

/// Ends the attack and the action.
void ChemicalStayObject::finish() {
    constexpr u32 kRemoveSensor = 0x02c19c50u;
    botw::GuestLocal<sead::SafeString> body_name(botw::guest_rodata_cstr("AtkBody"));
    botw::abi::call<void>(kRemoveSensor, detail::ptrOf(mActor), body_name.ptr());
    botw::GuestLocal<sead::SafeString> chemical_name(botw::guest_rodata_cstr("AtkChemical"));
    botw::abi::call<void>(kRemoveSensor, detail::ptrOf(mActor), chemical_name.ptr());

    if (auto* chemical = getChemical(mActor)) {
        botw::abi::call<void>(kSetChemicalEnabled, chemical, 0);
        if (chemical->canBurn())
            botw::abi::call<void>(kSetChemicalNotBurnable, chemical, 1);
    }
    setFinished();
}

void ChemicalStayObject::leave_() {
    constexpr u32 kDetach = 0x0379884cu;

    if (detail::readBool(*detail::ptrOf(mIsBindToGeneratedActor_s)))
        botw::abi::call<void>(kDetach, detail::ptrOf(mActor), &mAttachment);
    if (getParent(mActor) != nullptr)
        botw::abi::call<void>(kClearParent, detail::ptrOf(mActor), 0);
}

BOTW_EXPORT(0x02140d7c, &ChemicalStayObject::construct);
BOTW_EXPORT(0x02140f90, &ChemicalStayObject::destroy);
BOTW_EXPORT(0x02141460, &ChemicalStayObject::enter_);
BOTW_EXPORT(0x02141ce0, &ChemicalStayObject::calc_);
BOTW_EXPORT(0x0214237c, &ChemicalStayObject::leave_);
BOTW_EXPORT(0x02142760, &ChemicalStayObject::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02142438, &ChemicalStayObject::loadParams_);

} // namespace uking::action
