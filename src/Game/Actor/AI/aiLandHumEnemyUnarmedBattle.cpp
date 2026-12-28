// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiLandHumEnemyUnarmedBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

#include <array>
#include <cstring>

namespace uking::ai {

namespace {

using UnarmedEnemyTargetTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1011adb8u>;

struct UnarmedActorHandle {
    u8 mFlag0{};
    BOTW_PAD(0x01, 0x03);
    be<u32> mPtr4{};
    u8 mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(UnarmedActorHandle, 0x0c);

struct UnarmedParamSetterMfp {
    be<u16> mDelta{};
    be<s16> mIndex{};
    be<u32> mFn{};
};
BOTW_CHECK_SIZE(UnarmedParamSetterMfp, 0x08);

void copyRawVec3Bits(std::array<be<u32>, 3>& dst, const void* src, u32 off0, u32 off1, u32 off2) {
    u32 x = 0u;
    u32 y = 0u;
    u32 z = 0u;
    std::memcpy(&x, static_cast<const u8*>(src) + off0, sizeof(u32));
    std::memcpy(&y, static_cast<const u8*>(src) + off1, sizeof(u32));
    std::memcpy(&z, static_cast<const u8*>(src) + off2, sizeof(u32));
    std::memcpy(&dst[0], &x, sizeof(u32));
    std::memcpy(&dst[1], &y, sizeof(u32));
    std::memcpy(&dst[2], &z, sizeof(u32));
}

void acquireTargetHandle(const void* link, UnarmedActorHandle* handle) {
    handle->mFlag0 = 0u;
    handle->mPtr4 = 0u;
    handle->mFlag8 = 0u;
    const s32 id = static_cast<s32>(fieldAt<be<s32>>(link, 0x04u));
    if (id == -1) {
        botw::abi::call<void>(0x031f9dc0u, handle, nullptr);
        return;
    }

    void* mgr = rawPtr(fieldAt<gptr<void>>(link, 0x00u));
    void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
    const u8 flag = fieldAt<u8>(link, 0x08u);
    void* proc = botw::abi::call<void*>(0x0378d8dcu, mgr, id, flag);
    if (proc != nullptr) {
        void* cast_actor = dynamicCast<UnarmedEnemyTargetTypeNode>(proc, 0xe8u);
        botw::abi::call<void>(0x031f9dc0u, handle, cast_actor);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);
}

void propagateVec3Param(void* node, const void* vec_ptr, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(ptrFromGuest<const char>(key_addr));
    while (node != nullptr) {
        const u8 flags = fieldAt<u8>(node, 0x0bu);
        if ((flags & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(node, 0x0cu, 23);
            for (s32 i = 0; i < count; ++i) {
                void* sub = virtualCall<void*>(node, 0x0cu, 29, static_cast<u32>(i));
                botw::GuestLocal<UnarmedParamSetterMfp> setter;
                setter->mDelta = 0u;
                setter->mIndex = -1;
                setter->mFn = 0x02711618u;
                botw::abi::call<void>(0x02711968u, sub, vec_ptr, key.ptr(), setter.ptr());
            }
            return;
        }
        botw::abi::call<void>(0x02711618u, reinterpret_cast<u8*>(node) + 0x04u, vec_ptr, key.ptr());
        if ((flags & 0x10u) == 0u)
            return;
        node = virtualCall<void*>(node, 0x0cu, 25);
    }
}

void setTargetPosFromHandle(void* actor, UnarmedActorHandle* handle) {
    const void* mtx = botw::abi::call<const void*>(0x030e3a9cu, handle);
    botw::GuestLocal<std::array<be<u32>, 3>> pos;
    copyRawVec3Bits(*pos, mtx, 0x0cu, 0x1cu, 0x2cu);
    botw::abi::call<void>(0x029505e4u, actor, pos.ptr());
    botw::abi::call<void>(0x031f9d70u, handle, 2u);
}

bool propagateFromLink(LandHumEnemyUnarmedBattle* self, u32 link_offset) {
    const void* link = reinterpret_cast<const u8*>(self) + link_offset;
    if (botw::abi::call<u32>(0x0378db34u, link) == 0u)
        return false;
    botw::GuestLocal<UnarmedActorHandle> handle;
    acquireTargetHandle(link, handle.ptr());
    const void* mtx = botw::abi::call<const void*>(0x030e3a9cu, handle.ptr());
    botw::GuestLocal<std::array<be<u32>, 12>> mtx_copy;
    std::memcpy(mtx_copy->data(), mtx, sizeof(*mtx_copy));
    botw::GuestLocal<std::array<be<u32>, 3>> target_pos;
    copyRawVec3Bits(*target_pos, mtx_copy->data(), 0x0cu, 0x1cu, 0x2cu);
    void* child = virtualCall<void*>(self, 0x0cu, 25);
    propagateVec3Param(child, target_pos.ptr(), 0x1011af28u);
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
    return true;
}

void selectNextBattleMode(LandHumEnemyUnarmedBattle* self) {
    if (botw::abi::call<u32>(0x0270a43cu, self) != 0u) {
        fieldAt<be<s32>>(self, 0xbcu) = 0;
        return;
    }
    if (botw::abi::call<u32>(0x0270c174u, self) != 0u) {
        fieldAt<be<s32>>(self, 0xbcu) = 1;
        return;
    }
    botw::abi::call<void>(0x0270ce2cu, self);
}

} // namespace

LandHumEnemyUnarmedBattle* LandHumEnemyUnarmedBattle::construct(LandHumEnemyUnarmedBattle* self,
                                                                const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<LandHumEnemyUnarmedBattle*>(kOperatorNew, 0x634u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0277e77cu, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1011b160u);

    for (u32 off = 0x3cu; off <= 0x88u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x8cu);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x98u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xa4u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xb0u);
    fieldAt<be<u32>>(self, 0xbcu) = 0xffffffffu;

    u8* list_base = reinterpret_cast<u8*>(self) + 0xc0u;
    fieldAt<gptr<void>>(list_base, 0x0u) = list_base;
    fieldAt<gptr<void>>(list_base, 0x4u) = list_base;
    fieldAt<be<u32>>(list_base, 0x8u) = 0u;
    fieldAt<gptr<void>>(list_base, 0xcu) = list_base + 0x18u;
    for (u32 i = 0; i < 7u; ++i)
        fieldAt<gptr<void>>(list_base, 0x18u + i * 0xa8u) = list_base + 0x18u + (i + 1u) * 0xa8u;
    fieldAt<be<u32>>(list_base, 0x18u + 7u * 0xa8u) = 0u;
    fieldAt<gptr<void>>(list_base, 0x10u) = list_base + 0x18u;
    fieldAt<be<u32>>(list_base, 0x14u) = 8u;

    const u32 val_ae28 = static_cast<u32>(botw::global_at<be<u32>, 0x1011ae28u>());
    const u32 val_ae2c = static_cast<u32>(botw::global_at<be<u32>, 0x1011ae2cu>());
    fieldAt<be<u32>>(self, 0x618u) = val_ae28;
    fieldAt<be<u32>>(self, 0x61cu) = val_ae28;
    fieldAt<be<u32>>(self, 0x620u) = val_ae2c;
    fieldAt<be<u32>>(self, 0x624u) = val_ae28;
    fieldAt<be<u32>>(self, 0x628u) = 0u;
    fieldAt<be<u32>>(self, 0x62cu) = 0u;
    fieldAt<u8>(self, 0x630u) = 1u;
    fieldAt<u8>(self, 0x631u) = 1u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void LandHumEnemyUnarmedBattle::loadParams_() {
    botw::abi::call<void>(0x0277eed4u, this); // base::loadParams_
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mEquipItemSearchIdx_s, "EquipItemSearchIdx");
    getStaticParam(&mSearchWeaponDist_s, "SearchWeaponDist");
    getStaticParam(&mSearchBaseWeaponDist_s, "SearchBaseWeaponDist");
    getStaticParam(&mSearchWeaponTargetDist_s, "SearchWeaponTargetDist");
    getStaticParam(&mSearchBowTargetDist_s, "SearchBowTargetDist");
    getStaticParam(&mGrabCheckRadius_s, "GrabCheckRadius");
    getStaticParam(&mSearchObjectDist_s, "SearchObjectDist");
    getStaticParam(&mItemChaseableSpd_s, "ItemChaseableSpd");
    getStaticParam(&mAttOffset_s, "AttOffset");
    getStaticParam(&mCanGrabHeavy_s, "CanGrabHeavy");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mExplosivesAvoidDist_s, "ExplosivesAvoidDist");
    getStaticParam(&mExplosivesAvoidSpeed_s, "ExplosivesAvoidSpeed");
    getStaticParam(&mExplosivesAvoidAng_s, "ExplosivesAvoidAng");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mOnCoHitAllowGrabAngle_s, "OnCoHitAllowGrabAngle");
}

void LandHumEnemyUnarmedBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* head = &mPoolC0.mHead;
    for (auto* node = rawPtr(head->mNext); node != head;) {
        auto* next = rawPtr(node->mNext);
        botw::abi::call<void>(0x0308e808u, node);
        mPoolC0.mCount = static_cast<s32>(mPoolC0.mCount) - 1;
        auto* elem = reinterpret_cast<gptr<void>*>(reinterpret_cast<u8*>(node) - 0xa0u);
        if (elem != nullptr)
            botw::abi::call<void>(0x03176280u, elem, 2u);
        *elem = mPoolC0.mFreeHead;
        mPoolC0.mFreeHead = elem;
        node = next;
    }
    fieldAt<be<s32>>(this, 0xbcu) = -1;
    const u8 flag = botw::abi::call<u8>(0x02b5d770u, rawPtr(mActor));
    fieldAt<u8>(this, 0x630u) = flag;
    fieldAt<u8>(this, 0x631u) = 1u;
    botw::abi::call<void>(0x0277e918u, this, params);
}

void LandHumEnemyUnarmedBattle::calc_() {
    botw::abi::call<void>(0x0277e9d4u, this);
    if (botw::abi::call<u32>(0x0277f32cu, this) == 0u) {
        botw::GuestLocal<sead::SafeString> key(ptrFromGuest<const char>(0x1011af10u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 1u)
            botw::abi::call<void>(0x02950880u, rawPtr(mActor));
    } else {
        botw::GuestLocal<UnarmedActorHandle> handle;
        const s32 mode = static_cast<s32>(fieldAt<be<s32>>(this, 0xbcu));
        if (mode == 0 &&
            botw::abi::call<u32>(0x0378db34u, reinterpret_cast<u8*>(this) + 0x8cu) != 0u) {
            acquireTargetHandle(reinterpret_cast<u8*>(this) + 0x8cu, handle.ptr());
            setTargetPosFromHandle(rawPtr(mActor), handle.ptr());
        } else if (mode == 1 &&
                   botw::abi::call<u32>(0x0378db34u, reinterpret_cast<u8*>(this) + 0x98u) != 0u) {
            acquireTargetHandle(reinterpret_cast<u8*>(this) + 0x98u, handle.ptr());
            setTargetPosFromHandle(rawPtr(mActor), handle.ptr());
        } else {
            const void* fallback = botw::abi::call<const void*>(0x0294e940u, rawPtr(mActor));
            botw::GuestLocal<std::array<be<u32>, 3>> pos;
            copyRawVec3Bits(*pos, fallback, 0x00u, 0x04u, 0x08u);
            botw::abi::call<void>(0x029505e4u, rawPtr(mActor), pos.ptr());
            botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
        }
    }

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25);
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        const bool is_weapon_state =
            aiIsCurrentChildRaw(this, ptrFromGuest<const char>(0x1011af18u)) ||
            aiIsCurrentChildRaw(this, ptrFromGuest<const char>(0x1011af20u)) ||
            aiIsCurrentChildRaw(this, ptrFromGuest<const char>(0x1011af34u));
        if (!is_weapon_state) {
            if (aiIsCurrentChildRaw(this, ptrFromGuest<const char>(0x1011af44u))) {
                auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25);
                if (aiIsChildFinished(cur)) {
                    botw::abi::call<void>(0x0270ce2cu, this);
                    return;
                }
                if (botw::abi::call<u32>(0x0270cee0u, this) != 0u) {
                    botw::abi::call<void>(0x0270d038u, this);
                    return;
                }
            } else if (aiIsCurrentChildRaw(this, ptrFromGuest<const char>(0x1011af54u))) {
                auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25);
                if (aiIsChildFinished(cur)) {
                    botw::abi::call<void>(0x0270ce2cu, this);
                    return;
                }
            } else {
                if (botw::abi::call<u32>(0x0277f32cu, this) != 0u)
                    return;
                auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25);
                if (!aiIsChildFinished(cur)) {
                    aiSetFailed(this);
                    return;
                }
            }
        }
        selectNextBattleMode(this);
        return;
    }

    auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25);
    if (!aiIsChildChangeable(cur))
        return;

    if (aiIsCurrentChildRaw(this, ptrFromGuest<const char>(0x1011af10u))) {
        if (botw::abi::call<u32>(0x0270d2f8u, this) != 0u) {
            fieldAt<be<s32>>(this, 0xbcu) = 0;
        } else if (botw::abi::call<u32>(0x0270d55cu, this) != 0u) {
            fieldAt<be<s32>>(this, 0xbcu) = 1;
        } else if (botw::abi::call<u32>(0x0270da50u, this) != 0u) {
            return;
        }
        void* next = virtualCall<void*>(this, 0x0cu, 25);
        const void* vec = botw::abi::call<const void*>(0x0294ef2cu, rawPtr(mActor));
        propagateVec3Param(next, vec, 0x1011af28u);
        return;
    }

    if (aiIsCurrentChildRaw(this, ptrFromGuest<const char>(0x1011af18u))) {
        if (botw::abi::call<u32>(0x0270a43cu, this) != 0u) {
            fieldAt<be<s32>>(this, 0xbcu) = 0;
        } else if (botw::abi::call<u32>(0x0270c174u, this) != 0u) {
            fieldAt<be<s32>>(this, 0xbcu) = 1;
        } else if (botw::abi::call<u32>(0x0270da50u, this) != 0u) {
            return;
        }
        void* next = virtualCall<void*>(this, 0x0cu, 25);
        const void* vec = botw::abi::call<const void*>(0x0294ef2cu, rawPtr(mActor));
        propagateVec3Param(next, vec, 0x1011af28u);
        return;
    }

    if (aiIsCurrentChildRaw(this, ptrFromGuest<const char>(0x1011af20u))) {
        (void)propagateFromLink(this, 0xa4u);
        return;
    }

    if (aiIsCurrentChildRaw(this, ptrFromGuest<const char>(0x1011af54u))) {
        void* next = virtualCall<void*>(this, 0x0cu, 25);
        const void* vec = botw::abi::call<const void*>(0x0294ef2cu, rawPtr(mActor));
        propagateVec3Param(next, vec, 0x1011af28u);
        return;
    }

    if (aiIsCurrentChildRaw(this, ptrFromGuest<const char>(0x1011af34u))) {
        (void)propagateFromLink(this, 0xb0u);
        return;
    }

    if (aiIsCurrentChildRaw(this, ptrFromGuest<const char>(0x1011af68u))) {
        if (botw::abi::call<u32>(0x0270a43cu, this) != 0u) {
            fieldAt<be<s32>>(this, 0xbcu) = 0;
            return;
        }
        if (botw::abi::call<u32>(0x0270c174u, this) != 0u) {
            fieldAt<be<s32>>(this, 0xbcu) = 1;
            return;
        }
        if (botw::abi::call<u32>(0x0270da50u, this) != 0u)
            return;
        botw::abi::call<void>(0x0270ce2cu, this);
    }
}

void LandHumEnemyUnarmedBattle::leave_() {
    using LandHumEnemyTypeNode =
        sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1011ae08u>;

    botw::abi::call<void>(0x0277eed0u, this);
    botw::abi::call<void>(0x02950880u, rawPtr(mActor));

    if (void* enemy = dynamicCast<LandHumEnemyTypeNode>(rawPtr(mActor), 0xe8u)) {
        const s32 idx = static_cast<s32>(*rawPtr(mEquipItemSearchIdx_s));
        void* slot = botw::abi::call<void*>(0x0294d734u, enemy, idx);
        botw::abi::call<void>(0x020196d0u, enemy, slot);
        botw::abi::call<void>(0x0201975cu, enemy, mSub98);
        botw::abi::call<void>(0x0201975cu, enemy, mSub8C);
    }

    botw::abi::call<void>(0x0270ccc4u, this);

    auto* head = &mPoolC0.mHead;
    for (auto* node = rawPtr(head->mNext); node != head;) {
        auto* next = rawPtr(node->mNext);
        botw::abi::call<void>(0x0308e808u, node);
        mPoolC0.mCount = static_cast<s32>(mPoolC0.mCount) - 1;
        auto* elem = reinterpret_cast<gptr<void>*>(reinterpret_cast<u8*>(node) - 0xa0u);
        if (elem != nullptr)
            botw::abi::call<void>(0x03176280u, elem, 2u);
        *elem = mPoolC0.mFreeHead;
        mPoolC0.mFreeHead = elem;
        node = next;
    }
}

bool LandHumEnemyUnarmedBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c868u, 0x1048c864u, 0x1011adc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc40u, 0x1048bc44u, 0x1011ada8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011ad98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011ad88u>>(type);
}

BOTW_EXPORT(0x027092e4, &LandHumEnemyUnarmedBattle::construct);
BOTW_EXPORT(0x027095c4, &LandHumEnemyUnarmedBattle::enter_);
BOTW_EXPORT(0x0270db34, &LandHumEnemyUnarmedBattle::calc_);
BOTW_EXPORT(0x0270eb48, &LandHumEnemyUnarmedBattle::leave_);
BOTW_EXPORT(0x0270ec80, &LandHumEnemyUnarmedBattle::loadParams_);

BOTW_EXPORT(0x02711ab4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02711c08, &LandHumEnemyUnarmedBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
