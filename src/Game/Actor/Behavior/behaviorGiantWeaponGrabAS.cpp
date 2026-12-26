// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGiantWeaponGrabAS.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
/// Array of strings that the array constructor of the game sets up.
struct BoneNames {
    sead::SafeString& operator[](u32 i) { return mNames[i]; }

    std::array<sead::SafeString, 3> mNames{sead::SafeString(sead::SafeString::NoInitTag{}),
                                           sead::SafeString(sead::SafeString::NoInitTag{}),
                                           sead::SafeString(sead::SafeString::NoInitTag{})};
};
BOTW_CHECK_SIZE(BoneNames, 0x18);

template <typename T> struct BoneSelection {
    T mNames;
    be<u32> mCount;
    be<bool> mIsReady;
};

/// Unit that the behaviors of a giant share. It is deleted with its last reference.
struct GiantRefUnitView {
    gptr<const be<u32>> mVtable;
    gptr<ksys::act::Actor> mActor;
    BoneSelection<sead::SafeString> mTarget;
    BoneSelection<BoneNames> mRight;
    BoneSelection<BoneNames> mLeft;
    be<s32> mRefCount;
};
BOTW_CHECK_OFFSET(GiantRefUnitView, mTarget, 0x08);
BOTW_CHECK_OFFSET(GiantRefUnitView, mRight, 0x18);
BOTW_CHECK_OFFSET(GiantRefUnitView, mLeft, 0x38);
BOTW_CHECK_SIZE(GiantRefUnitView, 0x5c);
BOTW_CHECK_OFFSET(GiantRefUnitView, mVtable, 0x00);
BOTW_CHECK_OFFSET(GiantRefUnitView, mRefCount, 0x58);
struct GrabWeaponView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(GrabWeaponView, mVtable, 0xe8);

GiantRefUnitView* castUnit(void* unit) {
    static constexpr RuntimeType kType{0x1048eebcu, 0x1048eeb8u, 0x1017c92cu};
    return dynamicCast<GiantRefUnitView, kType, 0>(unit);
}

void constructBoneNames(BoneNames* names) {
    botw::abi::call<void>(0x0420cbd8u, names, 3u, static_cast<u32>(sizeof(sead::SafeString)),
                          0x029bfedcu);
}

void destroyBoneNames(BoneNames* names) {
    botw::abi::call<void>(0x0420cd64u, names, 3u, static_cast<u32>(sizeof(sead::SafeString)),
                          0x029bfec8u, 0u, 0u);
}

GiantRefUnitView* createUnit(ksys::act::Actor* actor, sead::Heap* heap) {
    auto* unit = botw::abi::call<GiantRefUnitView*>(
        0x0308e5a0u, static_cast<u32>(sizeof(GiantRefUnitView)), heap, 4u);
    if (unit == nullptr)
        return nullptr;
    unit->mActor = actor;
    unit->mTarget.mNames = sead::SafeString::fromGuestAddr(0x10263a00u);
    unit->mTarget.mIsReady = false;
    unit->mTarget.mCount = 0u;
    constructBoneNames(&unit->mRight.mNames);
    unit->mRight.mCount = 0u;
    unit->mRight.mIsReady = false;
    constructBoneNames(&unit->mLeft.mNames);
    unit->mLeft.mCount = 0u;
    unit->mLeft.mIsReady = false;
    unit->mRefCount = 1;
    unit->mVtable = gptr<const be<u32>>::from_raw(0x1017c96cu);
    return unit;
}
#endif
} // namespace

GiantWeaponGrabAS* GiantWeaponGrabAS::construct(GiantWeaponGrabAS* self, const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<GiantWeaponGrabAS*>(kOperatorNew, 0x74u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kBehaviorCtor, self, arg);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1017ca84u);
    auto* base = reinterpret_cast<u8*>(self);
    for (u32 off = 0x14u; off <= 0x2cu; off += 4u)
        *reinterpret_cast<be<u32>*>(base + off) = 0u;
    for (u32 off = 0x30u; off <= 0x60u; off += 8u) {
        *reinterpret_cast<be<u32>*>(base + off) = 0x10263a00u;
        *reinterpret_cast<be<u32>*>(base + off + 4u) = 0x10263910u;
    }
    *reinterpret_cast<be<u32>*>(base + 0x68u) = 0u;
    self->mIsGrabbing = 0u;
    self->mFlag6d = 0u;
    self->mUnitHolder = nullptr;
#else
    (void)arg;
#endif
    return self;
}

void GiantWeaponGrabAS::destroy(GiantWeaponGrabAS* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    self->mVtable = gptr<const void>::from_raw(0x1017ca84u);
    if (self->mUnitHolder) {
        auto* guard = botw::guest_to_host<be<u32>>(0x1048eebcu);
        auto* rtti = botw::guest_to_host<be<u32>>(0x1048eeb8u);
        auto* obj = static_cast<GiantRefUnitView*>(self->mUnitHolder->get());
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x1017c92cu;
        }
        if (obj) {
            const u32 check_fn = static_cast<u32>(obj->mVtable[3]);
            if (botw::abi::call<s32>(check_fn, obj, rtti) == 0)
                obj = nullptr;
        }
        if (obj) {
            s32 ref = static_cast<s32>(obj->mRefCount);
            if (ref > 0) {
                --ref;
                obj->mRefCount = ref;
                if (ref <= 0) {
                    *self->mUnitHolder = gptr<void>::from_raw(0u);
                    const u32 dtor_fn = static_cast<u32>(obj->mVtable[7]);
                    botw::abi::call<void>(dtor_fn, obj, 3);
                }
            }
        }
        self->mUnitHolder = gptr<gptr<void>>::from_raw(0u);
    }
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

bool GiantWeaponGrabAS::init_([[maybe_unused]] sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    auto* holder = detail::ptrOf(mGiantPartBoneUnit_a);
    mUnitHolder = nullptr;
    if (holder == nullptr)
        return false;

    if (auto* shared_unit = detail::ptrOf(*holder)) {
        auto* unit = castUnit(shared_unit);
        if (unit == nullptr)
            return false;
        unit->mRefCount = unit->mRefCount + 1;
    } else {
        auto* unit = createUnit(detail::ptrOf(mActor), heap);
        if (unit == nullptr)
            return false;
        *holder = unit;
    }
    mUnitHolder = holder;

    auto* unit = castUnit(detail::ptrOf(*holder));
    if (unit == nullptr)
        return true;

    botw::GuestLocal<BoneNames> names;
    constructBoneNames(names.ptr());
    (*names)[0].assignVirtual(mPartialBone0_s);
    (*names)[1].assignVirtual(mPartialBone1_s);
    (*names)[2].assignVirtual(mPartialBone2_s);
    botw::abi::call<void>(0x02b30df4u, &unit->mActor, static_cast<s32>(*mTargetBone_s),
                          names.ptr());

    botw::GuestLocal<BoneNames> left_names;
    constructBoneNames(left_names.ptr());
    (*left_names)[0].assignVirtual(mLeftPartialBone0_s);
    (*left_names)[1].assignVirtual(mLeftPartialBone1_s);
    (*left_names)[2].assignVirtual(mLeftPartialBone2_s);
    botw::abi::call<void>(0x02b30e98u, &unit->mActor, static_cast<s32>(*mLeftTargetBone_s),
                          left_names.ptr());

    destroyBoneNames(left_names.ptr());
    destroyBoneNames(names.ptr());
#endif
    return true;
}

void GiantWeaponGrabAS::enter() {
    mIsGrabbing = 0;
    mFlag6d = 0;
}

void GiantWeaponGrabAS::calc() {
#if BOTW_GUEST_LAYOUT
    auto* weapon = botw::abi::call<GrabWeaponView*>(0x0294d734u, static_cast<void*>(mActor), 0u);
    if (!weapon) {
        if (mIsGrabbing != 0u) {
            mIsGrabbing = 0u;
            botw::abi::call<void>(0x029bf874u, this);
        }
        return;
    }
    const u32 is_held_fn = static_cast<u32>(weapon->mVtable[0x74c / 4]);
    const s32 held = botw::abi::call<s32>(is_held_fn, weapon);
    if (mIsGrabbing == 0u) {
        mIsGrabbing = 1u;
        const s32 flag =
            botw::abi::call<s32>(0x029534d8u, static_cast<void*>(mActor), 53u, 0u, 0u, 0u);
        mFlag6d = (held != 0 && flag == 0) ? 1u : 0u;
        botw::abi::call<void>(0x029bf5b4u, this, weapon);
        botw::abi::call<void>(0x029bf4b8u, this, static_cast<u32>(mFlag6d));
        return;
    }
    if (botw::abi::call<s32>(0x02953444u, static_cast<void*>(mActor), 53u, 0u, 0u, 0u) != 0)
        botw::abi::call<void>(0x029bf698u, this);
    if (botw::abi::call<s32>(0x02953354u, static_cast<void*>(mActor), 53u, 0u, 0u, 0u) != 0)
        botw::abi::call<void>(0x029bf7e0u, this);
#endif
}

void GiantWeaponGrabAS::leave() {
#if BOTW_GUEST_LAYOUT
    if (mIsGrabbing == 0)
        return;
    mIsGrabbing = 0;
    botw::abi::tail_call<void>(0x029bf874u, this);
#endif
}

BOTW_EXPORT(0x029bf024, &GiantWeaponGrabAS::init_);
BOTW_EXPORT(0x029bed68, &GiantWeaponGrabAS::construct);
BOTW_EXPORT(0x029bef14, &GiantWeaponGrabAS::destroy);
BOTW_EXPORT(0x029bf3b0, &GiantWeaponGrabAS::enter);
BOTW_EXPORT(0x029bf908, &GiantWeaponGrabAS::calc);
BOTW_EXPORT(0x029bfa74, &GiantWeaponGrabAS::leave);

} // namespace uking::behavior
