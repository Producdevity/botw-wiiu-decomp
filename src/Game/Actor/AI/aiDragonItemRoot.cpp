// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDragonItemRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

constexpr u8 kFlagIsSkyDrop = 0x01u;
constexpr u8 kFlagHasTargetPos = 0x02u;
constexpr u8 kFlagLaunched = 0x04u;
constexpr u8 kFlagStickPending = 0x08u;
constexpr u8 kFlagActivated = 0x10u;
constexpr u8 kFlagDemo480_3Checked = 0x20u;

constexpr u32 kGdtMgrPtrAddr = 0x1046d5b0u;
constexpr u32 kVecZeroAddr = 0x10549dd0u;
constexpr u32 kVecEyAddr = 0x10549de8u;
constexpr u32 kStickActorRttiGuardAddr = 0x10485cd8u;
constexpr u32 kStickActorRttiTypeAddr = 0x10485cdcu;
constexpr u32 kStickActorRttiNameAddr = 0x100e3820u;
constexpr u32 kInlineParamCtorAddr = 0x02576f08u;
constexpr u32 kInlineParamDtorAddr = 0x02576fa4u;
constexpr u32 kInlineParamPackCap = 32u;
constexpr u32 kInlineParamEntrySize = 0x34u;

constexpr f32 kIdleVelSqLimit = 0.01f;
constexpr f32 kStickDisableTime = 15.0f;
constexpr f32 kLaunchForceScale = 30.0f;
constexpr f32 kTargetMaxDist = 1000.0f;
constexpr f32 kRigidDampingIdle = 0.1f;
constexpr f32 kRigidDampingHoming = 0.95f;
constexpr f32 kGroundRayScale = 0.25f;
constexpr f32 kGroundRayLength = 10.0f;
constexpr f32 kHomingMaxDist = 2.0f;
constexpr f32 kHomingPrevPosScale = 100.0f;
constexpr s32 kActivateDestroyFrames = 40;

const char* stateNormal() { return rodataStr<0x100e38f4u>("通常"); }
const char* stateLaunchUp() { return rodataStr<0x100e38fcu>("打ち上がる"); }
const char* stateStickToBody() { return rodataStr<0x100e392cu>("体に貼り付く"); }

void copyVec3Raw(sead::Vector3f& dst, const sead::Vector3f& src) {
    std::memcpy(&dst.x, &src.x, sizeof(f32));
    std::memcpy(&dst.y, &src.y, sizeof(f32));
    std::memcpy(&dst.z, &src.z, sizeof(f32));
}

void emitXLinkByEvent(void* actor, sead::SafeString& event_name, u32 fn) {
    virtualCall<void>(&event_name, 0x4u, 2u);
    botw::abi::call<void>(fn, actor, event_name.cstr(), 2u, 0u);
}

void* gdtMgrPtr() { return rawPtr(botw::global_at<gptr<void>, kGdtMgrPtrAddr>()); }

bool queryGdtBool(void* gdt_mgr, bool* out_value, const sead::SafeString& label) {
    botw::GuestLocal<u8> value(static_cast<u8>(*out_value ? 1u : 0u));
    void* flag_holder = rawPtr(fieldAt<gptr<void>>(gdt_mgr, 0x710u));
    void* flag_mgr = rawPtr(fieldAt<gptr<void>>(flag_holder, 0x0u));
    const u8 mode = fieldAt<u8>(gdt_mgr, 0x714u);
    const u32 res = botw::abi::call<u32>(0x0320fa14u, flag_mgr, value.ptr(), &label, mode, 1u);
    *out_value = *value != 0u;
    return res != 0u;
}

void* stickActorRttiType() {
    auto& guard = botw::global_at<be<u32>, kStickActorRttiGuardAddr>();
    auto& type_ptr = botw::global_at<be<u32>, kStickActorRttiTypeAddr>();
    if (static_cast<u32>(guard) == 0u) {
        guard = 1u;
        type_ptr = kStickActorRttiNameAddr;
    }
    return &type_ptr;
}

void* queryStickTarget(void* actor) {
    void* link = botw::abi::call<void*>(0x0378af6cu, actor);
    void* type = stickActorRttiType();
    if (!link)
        return nullptr;
    return virtualCall<bool>(link, 0xe8u, 0u, type) ? link : nullptr;
}

} // namespace

DragonItemRoot* DragonItemRoot::construct(DragonItemRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<DragonItemRoot*>(kOperatorNew, 0xccu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026dc4a8u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x100e3aacu);

    for (u32 off = 0x2cu; off <= 0x38u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    for (u32 off = 0x3cu; off <= 0x84u; off += 8u) {
        fieldAt<be<u32>>(self, off) = 0x10263a00u;
        fieldAt<be<u32>>(self, off + 4u) = 0x10263910u;
    }
    for (u32 off = 0x8cu; off <= 0x98u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    const u32 val_3870 = static_cast<u32>(botw::global_at<be<u32>, 0x100e3870u>());
    fieldAt<be<u32>>(self, 0xb4u) = val_3870;
    fieldAt<u8>(self, 0xb8u) = 0u;
    fieldAt<be<u32>>(self, 0xbcu) = val_3870;
    fieldAt<be<u32>>(self, 0xc0u) = val_3870;
    fieldAt<be<u32>>(self, 0xc4u) = val_3870;
    fieldAt<be<u32>>(self, 0xc8u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void DragonItemRoot::loadParams_() {
    botw::abi::call<void>(0x026dc8d8u, this); // uking::ai::ItemRoot::loadParams_
    getStaticParam(&mFlyStartTime_s, "FlyStartTime");
    getStaticParam(&mClearFlagTimeAtRunel_s, "ClearFlagTimeAtRunel");
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mFlyStartHeightAtRunel_s, "FlyStartHeightAtRunel");
    getStaticParam(&mTailXLinkEventName_s, "TailXLinkEventName");
    getStaticParam(&mAuraXLinkEventName_s, "AuraXLinkEventName");
    getStaticParam(&mFlyPrepareXinkEventName_s, "FlyPrepareXinkEventName");
    getStaticParam(&mFlyStartXinkEventName_s, "FlyStartXinkEventName");
    getStaticParam(&mHitGroundXLinkEventName_s, "HitGroundXLinkEventName");
    getStaticParam(&mLightShaftXLinkEventName_s, "LightShaftXLinkEventName");
    getStaticParam(&mActivateXlinkEventName_s, "ActivateXlinkEventName");
    getStaticParam(&mDestroySwitchGameData_s, "DestroySwitchGameData");
    getStaticParam(&mClearFlagLabel_s, "ClearFlagLabel");
    getStaticParam(&mDropItemFlagLabel_s, "DropItemFlagLabel");
    getMapUnitParam(&mTargetPosition_m, "TargetPosition");
    getAITreeVariable(&mIsInitFromCarryBox_a, "IsInitFromCarryBox");
    getAITreeVariable(&mIsInsideObserverArea_a, "IsInsideObserverArea");
}

bool DragonItemRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026dc570u, this, heap);
}

void DragonItemRoot::leave_() { botw::abi::call<void>(0x026dc8d4u, this); }

void DragonItemRoot::tryActivateOnAreaEnter_() {
    if (!*rawPtr(mIsInsideObserverArea_a) || (mFlags & kFlagActivated) != 0u)
        return;
    mDestroyDelayTimer = kActivateDestroyFrames;
    mFlags |= kFlagActivated;
    emitXLinkByEvent(rawPtr(mActor), mActivateXlinkEventName_s, 0x0383e968u);
    fieldAt<u8>(rawPtr(mActor), 0x431u) = 1u;
}

void DragonItemRoot::tryPlayIdleXLink_() {
    if (!aiIsCurrentChildRaw(this, stateNormal()))
        return;

    void* actor = rawPtr(mActor);
    const f32 vx = fieldAt<be<f32>>(actor, 0x25cu);
    const f32 vy = fieldAt<be<f32>>(actor, 0x260u);
    const f32 vz = fieldAt<be<f32>>(actor, 0x264u);
    const f32 vel_sq = std::fma(vz, vz, std::fma(vx, vx, vy * vy));
    if (!(vel_sq < kIdleVelSqLimit))
        return;

    bool should_emit = true;
    if ((mFlags & kFlagIsSkyDrop) != 0u && (mFlags & kFlagDemo480_3Checked) == 0u) {
        void* gdt_mgr = gdtMgrPtr();
        botw::GuestLocal<sead::SafeString> demo_flag(rodataStr<0x100e3918u>("IsPlayed_Demo480_3"));
        const bool flagged = queryGdtBool(gdt_mgr, &should_emit, *demo_flag);
        if (!should_emit)
            return;
        if (flagged)
            mFlags |= kFlagDemo480_3Checked;
    }

    emitXLinkByEvent(actor, mLightShaftXLinkEventName_s, 0x0383ea00u);
    emitXLinkByEvent(actor, mAuraXLinkEventName_s, 0x0383ea00u);
}

void DragonItemRoot::updateClearFlagTimer_() {
    if (!(static_cast<f32>(mClearFlagTimer) > 0.0f))
        return;

    botw::abi::call<void>(0x0379241cu, &mClearFlagTimer, -1.0f);
    if (static_cast<f32>(mClearFlagTimer) > 0.0f)
        return;

    if (void* gdt_mgr = gdtMgrPtr())
        botw::abi::call<void>(0x032002d4u, gdt_mgr, 1u, &mClearFlagLabel_s);
}

void DragonItemRoot::updateStickFlag_() {
    bool active = true;
    if (!aiIsCurrentChildRaw(this, stateStickToBody()) &&
        !aiIsCurrentChildRaw(this, stateLaunchUp()) && (mFlags & kFlagActivated) == 0u &&
        !(static_cast<f32>(mStickTimer) < kStickDisableTime)) {
        active = false;
    }
    fieldAt<u8>(rawPtr(mActor), 0x431u) = active ? 1u : 0u;
    botw::abi::call<void>(0x0379241cu, &mStickTimer, 1.0f);
}

void DragonItemRoot::handleLaunchEnter_(void* child) {
    void* actor = rawPtr(mActor);
    emitXLinkByEvent(actor, mHitGroundXLinkEventName_s, 0x0383e968u);
    if (virtualCall<u32>(child, 0x0cu, 3u) != 0u)
        mFlags &= static_cast<u8>(~kFlagHasTargetPos);

    if ((mFlags & kFlagIsSkyDrop) != 0u) {
        const f32 vx = fieldAt<be<f32>>(actor, 0x25cu);
        const f32 vz = fieldAt<be<f32>>(actor, 0x264u);
        const f32 neg_zero = -0.0f;
        botw::GuestLocal<sead::Vector3f> impulse;
        impulse->x = (-vx) * kLaunchForceScale;
        impulse->y = neg_zero * kLaunchForceScale;
        impulse->z = (-vz) * kLaunchForceScale;
        botw::abi::call<void>(0x0348ca28u, rawPtr(mRigidBody), impulse.ptr());
    }

    mFlags |= kFlagLaunched;

    if (void* gdt_mgr = gdtMgrPtr()) {
        bool drop_flag = false;
        queryGdtBool(gdt_mgr, &drop_flag, mDropItemFlagLabel_s);
        if (!drop_flag)
            botw::abi::call<void>(0x032002d4u, gdt_mgr, 1u, &mDropItemFlagLabel_s);
    }

    aiChangeChildRaw(this, stateNormal());
}

void DragonItemRoot::handleStickPending_() {
    if ((mFlags & kFlagStickPending) == 0u)
        return;

    void* actor = rawPtr(mActor);
    if (!queryStickTarget(actor))
        return;

    void* target = queryStickTarget(actor);
    botw::abi::call<void>(0x02575910u, this, target);
    mFlags &= static_cast<u8>(~kFlagStickPending);
}

void DragonItemRoot::resolveTargetPos_(const sead::Vector3f& actor_pos) {
    if (const sead::Vector3f* map_target = rawPtr(mTargetPosition_m)) {
        if (!(map_target->x == 0.0f) || !(map_target->y == 0.0f) || !(map_target->z == 0.0f)) {
            copyVec3Raw(mTargetPos, *map_target);
            mFlags |= kFlagHasTargetPos;
            return;
        }
    }

    botw::GuestLocal<sead::Vector3f> candidate;
    copyVec3Raw(*candidate, botw::global_at<sead::Vector3f, kVecZeroAddr>());
    botw::GuestLocal<sead::Vector3f> origin(actor_pos);
    if (botw::abi::call<u32>(0x0200dcbcu, candidate.ptr(), origin.ptr()) != 0u) {
        botw::GuestLocal<sead::Vector3f> diff;
        diff->x = candidate->x - actor_pos.x;
        diff->y = candidate->y - actor_pos.y;
        diff->z = candidate->z - actor_pos.z;
        if (botw::abi::call<f32>(0x03c6fcf0u, diff.ptr()) < kTargetMaxDist) {
            copyVec3Raw(mTargetPos, *candidate);
            mFlags |= kFlagHasTargetPos;
        }
    }

    if ((mFlags & kFlagHasTargetPos) != 0u)
        return;

    botw::GuestLocal<sead::Vector3f> dir;
    dir->x = actor_pos.x - static_cast<f32>(mPrevPos.x);
    dir->y = actor_pos.y - static_cast<f32>(mPrevPos.y);
    dir->z = actor_pos.z - static_cast<f32>(mPrevPos.z);
    const f32 len_sq = std::fma(dir->z, dir->z, std::fma(dir->x, dir->x, dir->y * dir->y));
    if (len_sq > 0.0f) {
        const f32 inv_len = invSqrt(len_sq);
        dir->x = static_cast<f32>(dir->x) * inv_len;
        dir->y = static_cast<f32>(dir->y) * inv_len;
        dir->z = static_cast<f32>(dir->z) * inv_len;
    }
    dir->y = -1.0f;

    botw::GuestLocal<sead::Vector3f> ray_origin(actor_pos);
    if (botw::abi::call<u32>(0x02b67150u, &mTargetPos, ray_origin.ptr(), dir.ptr(),
                             kTargetMaxDist) != 0u) {
        mFlags |= kFlagHasTargetPos;
    }
}

void DragonItemRoot::tryStartLaunch_(const sead::Vector3f& actor_pos) {
    if ((mFlags & kFlagIsSkyDrop) != 0u) {
        if (botw::abi::call<u32>(0x025758f0u, this) == 0u)
            return;
        if (!(actor_pos.y > static_cast<f32>(*rawPtr(mFlyStartHeightAtRunel_s))))
            return;
    } else {
        botw::abi::call<void>(0x0379241cu, &mFlyStartTimer, 1.0f);
        if (!(static_cast<f32>(mFlyStartTimer) > static_cast<f32>(mFlyWaitTime)))
            return;
    }

    botw::GuestLocal<be<f32>> ground_y(-1.0f);
    botw::GuestLocal<be<f32>> water_y(-1.0f);
    botw::GuestLocal<sead::Vector3f> pos_a(actor_pos);
    const bool has_ground = botw::abi::call<u32>(0x02b636b4u, ground_y.ptr(), pos_a.ptr()) != 0u;
    botw::GuestLocal<sead::Vector3f> pos_b(actor_pos);
    const bool has_water = botw::abi::call<u32>(0x02b639bcu, water_y.ptr(), pos_b.ptr()) != 0u;
    if (has_water && has_ground) {
        const f32 g = static_cast<f32>(*ground_y);
        const f32 w = static_cast<f32>(*water_y);
        const f32 max_y = (w - g >= 0.0f) ? w : g;
        if (actor_pos.y < max_y)
            return;
    }

    void* actor = rawPtr(mActor);
    botw::abi::call<void>(0x0348799cu, rawPtr(fieldAt<gptr<void>>(actor, 0xf8u)));
    emitXLinkByEvent(actor, mFlyStartXinkEventName_s, 0x0383e968u);
    botw::abi::call<void>(0x0378b1f0u, actor, 0u);
    mFlags &= static_cast<u8>(~kFlagHasTargetPos);

    resolveTargetPos_(actor_pos);

    if ((mFlags & kFlagIsSkyDrop) != 0u && botw::abi::call<u32>(0x025758f0u, this) != 0u) {
        const s32 clear_frames = static_cast<s32>(*rawPtr(mClearFlagTimeAtRunel_s));
        mClearFlagTimer = static_cast<f32>(clear_frames);
    }

    botw::GuestLocal<LocalStorage<kInlineParamPackCap * kInlineParamEntrySize>> param_pack;
    botw::abi::call<void>(0x0420cbd8u, param_pack.ptr(), kInlineParamPackCap, kInlineParamEntrySize,
                          kInlineParamCtorAddr);
    botw::GuestLocal<sead::SafeString> target_key(rodataStr<0x100e390cu>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, param_pack.ptr(), &mTargetPos, target_key.ptr(),
                          0xffffffffu);
    aiChangeChildRaw(this, stateLaunchUp(),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(param_pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, param_pack.ptr(), kInlineParamPackCap, kInlineParamEntrySize,
                          kInlineParamDtorAddr, 0u, 0u);
}

void DragonItemRoot::applyHomingForce_(const sead::Vector3f& actor_pos) {
    botw::GuestLocal<sead::Vector3f> hit_pos;
    copyVec3Raw(*hit_pos, botw::global_at<sead::Vector3f, kVecZeroAddr>());
    botw::GuestLocal<sead::Vector3f> origin(actor_pos);
    const auto& ey = botw::global_at<sead::Vector3f, kVecEyAddr>();
    botw::GuestLocal<sead::Vector3f> ray_dir;
    ray_dir->x = (-static_cast<f32>(ey.x)) * kGroundRayScale;
    ray_dir->y = (-static_cast<f32>(ey.y)) * kGroundRayScale;
    ray_dir->z = (-static_cast<f32>(ey.z)) * kGroundRayScale;
    const bool hit_ground = botw::abi::call<u32>(0x02b67150u, hit_pos.ptr(), origin.ptr(),
                                                 ray_dir.ptr(), kGroundRayLength) != 0u;

    botw::GuestLocal<sead::Vector3f> diff;
    diff->x = static_cast<f32>(mTargetPos.x) - actor_pos.x;
    diff->y = static_cast<f32>(mTargetPos.y) - actor_pos.y;
    diff->z = static_cast<f32>(mTargetPos.z) - actor_pos.z;
    const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, diff.ptr());
    if (dist > kHomingMaxDist || !hit_ground) {
        mFlags &= static_cast<u8>(~kFlagHasTargetPos);
        return;
    }

    botw::GuestLocal<sead::Vector3f> target_force;
    target_force->x = static_cast<f32>(diff->x) * kLaunchForceScale;
    target_force->y = static_cast<f32>(diff->y) * kLaunchForceScale;
    target_force->z = static_cast<f32>(diff->z) * kLaunchForceScale;
    botw::abi::call<void>(0x0348ca28u, rawPtr(mRigidBody), target_force.ptr());

    botw::GuestLocal<sead::Vector3f> prev_force;
    prev_force->x = (static_cast<f32>(mPrevPos.x) - actor_pos.x) * kHomingPrevPosScale;
    prev_force->y = (static_cast<f32>(mPrevPos.y) - actor_pos.y) * kHomingPrevPosScale;
    prev_force->z = (static_cast<f32>(mPrevPos.z) - actor_pos.z) * kHomingPrevPosScale;
    botw::abi::call<void>(0x0348ca28u, rawPtr(mRigidBody), prev_force.ptr());
    botw::abi::call<void>(0x0348ce64u, rawPtr(mRigidBody), kRigidDampingHoming);
}

void DragonItemRoot::updateEndXLinkAndDestroy_() {
    void* actor = rawPtr(mActor);
    if (aiIsCurrentChildRaw(this, stateStickToBody()))
        emitXLinkByEvent(actor, mFlyPrepareXinkEventName_s, 0x0383ea00u);
    else
        emitXLinkByEvent(actor, mTailXLinkEventName_s, 0x0383ea00u);

    const s32 timer = static_cast<s32>(mDestroyDelayTimer);
    if (timer > 0) {
        const s32 next = timer - 1;
        mDestroyDelayTimer = next;
        if (next <= 0)
            botw::abi::call<void>(0x0378a374u, actor, 0u);
    }

    if ((mFlags & kFlagIsSkyDrop) != 0u && (mFlags & kFlagLaunched) == 0u &&
        botw::abi::call<u32>(0x0378da88u, static_cast<u8*>(actor) + 0x4b4u) == 0u) {
        botw::abi::call<void>(0x0378a374u, actor, 0u);
    }
}

void DragonItemRoot::calc_() {
    botw::abi::call<void>(0x026dc754u, this);

    tryActivateOnAreaEnter_();
    tryPlayIdleXLink_();
    updateClearFlagTimer_();

    void* child = virtualCall<void*>(this, 0x0cu, 25u);
    updateStickFlag_();

    const sead::Vector3f pos = actorPosition(rawPtr(mActor));
    if (virtualCall<u32>(child, 0x0cu, 4u) != 0u || virtualCall<u32>(child, 0x0cu, 3u) != 0u) {
        if (aiIsCurrentChildRaw(this, stateLaunchUp()))
            handleLaunchEnter_(child);
    } else if (virtualCall<u32>(child, 0x0cu, 5u) != 0u) {
        if (aiIsCurrentChildRaw(this, stateStickToBody()))
            tryStartLaunch_(pos);
        else
            handleStickPending_();
    }

    botw::abi::call<void>(0x0348cfa4u, rawPtr(mRigidBody), static_cast<f32>(*rawPtr(mGravity_s)));
    botw::abi::call<void>(0x0348ce64u, rawPtr(mRigidBody), kRigidDampingIdle);

    if ((mFlags & kFlagLaunched) != 0u && (mFlags & kFlagHasTargetPos) != 0u &&
        (mFlags & kFlagIsSkyDrop) != 0u) {
        applyHomingForce_(pos);
    }

    const u32 disable_flag = aiIsCurrentChildRaw(this, stateStickToBody()) ? 0u : 1u;
    botw::abi::call<void>(0x03487a04u, rawPtr(mRigidBody), disable_flag);

    updateEndXLinkAndDestroy_();
    copyVec3Raw(mPrevPos, pos);
}

bool DragonItemRoot::handleMessage_(const ksys::Message& msg) {
    if (msgType(msg) == 0x03000009u) {
        *rawPtr(mIsInsideObserverArea_a) = true;
        return true;
    }
    return false;
}

bool DragonItemRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048baf0u, 0x1048baecu, 0x100e3810u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b214u, 0x1048b218u, 0x100e3800u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e37f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e37e0u>>(type);
}

BOTW_EXPORT(0x02575414, &DragonItemRoot::construct);
BOTW_EXPORT(0x02576a08, &DragonItemRoot::loadParams_);

BOTW_EXPORT(0x0257566c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026dc51cu>);
BOTW_EXPORT(0x025756c0, &DragonItemRoot::init_);
BOTW_EXPORT(0x02575af0, &DragonItemRoot::calc_);
BOTW_EXPORT(0x02576a04, &DragonItemRoot::leave_);
BOTW_EXPORT(0x02576c64, &DragonItemRoot::handleMessage_);
BOTW_EXPORT(0x02577058, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025770a0, &DragonItemRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
