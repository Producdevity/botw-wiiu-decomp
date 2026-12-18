// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiNPCConfront.h"
#include "math/seadVector.h"

namespace uking::ai {

namespace {

using NpcTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x1012e318u>;
using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1012e2e8u>;

struct ActorAcquireHandle {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};

struct InlineParamPackBuf {
    u8 entries[52 * 32]{};
    be<s32> count{};
};

} // namespace

bool NPCConfront::init_(sead::Heap* heap) {
    (void)heap;
    struct NpcGParamObjView {
        BOTW_PAD(0x00, 0x9c);
        u8 mField9c{};
    };
    BOTW_CHECK_OFFSET(NpcGParamObjView, mField9c, 0x9c);
    struct NpcActorFlagsView {
        BOTW_PAD(0x00, 0xb34);
        be<u32> mFlagsB34{};
    };
    BOTW_CHECK_OFFSET(NpcActorFlagsView, mFlagsB34, 0xb34);

    auto* gparam = rawPtr(rawPtr(actorView(rawPtr(mActor))->mParamHandler)->mGParamList);
    auto* obj = static_cast<const NpcGParamObjView*>(getGParamListObj(gparam, 38u));
    mField4c = obj->mField9c;

    if (auto* npc = dynamicCast<NpcTypeNode>(rawPtr(mActor), 0xe8u)) {
        auto* view = reinterpret_cast<NpcActorFlagsView*>(npc);
        view->mFlagsB34 = static_cast<u32>(view->mFlagsB34) | 4u;
    }
    return true;
}

void NPCConfront::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlag51 = 0u;
    mFlag52 = 0u;
    mFlag4d = 0u;
    mFlag4f = 0u;
    botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 0u);
    mInt78 = 0;

    if (void* npc = dynamicCast<NpcTypeNode>(rawPtr(mActor), 0xe8u)) {
        if ((static_cast<u32>(fieldAt<be<u32>>(npc, 0xb34u)) & 0x00800000u) != 0u)
            mFlag51 = 1u;
    }

    if (rawPtr(mTerrorEmitter_d) != nullptr) {
        if (botw::abi::call<u32>(0x03396390u, rawPtr(mTerrorEmitter_d)) != 0u) {
            botw::GuestLocal<ActorAcquireHandle> handle;
            handle->ptr4 = 0u;
            handle->flag0 = 0u;
            handle->flag8 = 0u;

            void* mgr = rawPtr(botw::global_at<gptr<void>, 0x10463f38u>());
            const s32 idx = static_cast<s32>(fieldAt<be<s32>>(mgr, 0x38u));
            u32 acquired = 0u;
            if (idx != -1) {
                void* lock =
                    botw::abi::call<void*>(0x0378d87cu, rawPtr(fieldAt<gptr<void>>(mgr, 0x34u)));
                void* target =
                    botw::abi::call<void*>(0x0378d8dcu, rawPtr(fieldAt<gptr<void>>(mgr, 0x34u)),
                                           idx, fieldAt<u8>(mgr, 0x3cu));
                if (target != nullptr) {
                    void* cast_t = dynamicCast<ActorTypeNode>(target, 0xe8u);
                    acquired = botw::abi::call<u32>(0x031f9dc0u, handle.ptr(), cast_t);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
                if (acquired != 0u) {
                    if (botw::abi::call<u32>(0x02d3df54u, handle.ptr()) != 0u) {
                        botw::GuestLocal<sead::SafeString> key(
                            rodataStr<0x1012e340u>("TerrorSword"));
                        botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), handle.ptr(), key.ptr());
                    } else if (botw::abi::call<u32>(0x02d3d5acu, handle.ptr()) != 0u) {
                        botw::GuestLocal<sead::SafeString> key(
                            rodataStr<0x1012e34cu>("TerrorArrow"));
                        botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), handle.ptr(), key.ptr());
                    }
                }
            } else {
                botw::abi::call<void>(0x031f9dc0u, handle.ptr(), nullptr);
            }
            botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
        } else if (botw::abi::call<u32>(0x0339488cu, rawPtr(mTerrorEmitter_d), 0xffb4932fu) != 0u) {
            botw::GuestLocal<ActorAcquireHandle> handle;
            handle->ptr4 = 0u;
            handle->flag8 = 0u;
            handle->flag0 = 0u;

            if (void* em = rawPtr(mTerrorEmitter_d)) {
                const s32 idx = static_cast<s32>(fieldAt<be<s32>>(em, 0x4u));
                if (idx != -1) {
                    void* lock =
                        botw::abi::call<void*>(0x0378d87cu, rawPtr(fieldAt<gptr<void>>(em, 0x0u)));
                    void* target =
                        botw::abi::call<void*>(0x0378d8dcu, rawPtr(fieldAt<gptr<void>>(em, 0x0u)),
                                               idx, fieldAt<u8>(em, 0x8u));
                    if (target != nullptr) {
                        void* cast_t = dynamicCast<ActorTypeNode>(target, 0xe8u);
                        botw::abi::call<void>(0x031f9dc0u, handle.ptr(), cast_t);
                    }
                    if (lock != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock);
                } else {
                    botw::abi::call<void>(0x031f9dc0u, handle.ptr(), nullptr);
                }
                botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012e370u>("TerrorBomb"));
                botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), handle.ptr(), key.ptr());
            }
            botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
        }
    }

    auto change_with_target = [&](const char* child_name, const sead::Vector3f* pos_ptr) {
        botw::GuestLocal<InlineParamPackBuf> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x027999f4u);
        pack->count = 0;

        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012e358u>("TargetPos"));
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), pos_ptr, key.ptr(), -1);
        aiChangeChildRaw(this, child_name,
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x02799a90u, 0u, 0u);
    };

    if (botw::abi::call<u32>(0x0279726cu, this, &mFlag4e) != 0u &&
        !static_cast<bool>(*rawPtr(mIsSitting_d))) {
        botw::abi::call<void>(0x027973c8u, this);
        botw::abi::call<void>(0x02797450u, this, mSub54);
        mFlag4d = 1u;

        botw::GuestLocal<InlineParamPackBuf> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x027999f4u);
        pack->count = 0;

        const sead::Vector3f* src = (mFlag50 != 0u)
                                        ? botw::abi::call<const sead::Vector3f*>(0x02b62a40u)
                                        : rawPtr(mTargetPos_d);
        botw::GuestLocal<sead::Vector3f> pos;
        pos->x = src->x;
        pos->y = src->y;
        pos->z = src->z;

        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012e358u>("TargetPos"));
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), pos.ptr(), key.ptr(), -1);
        aiChangeChildRaw(this, rodataStr<0x1012e37cu>("反応する"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x02799a90u, 0u, 0u);
        return;
    }

    const bool has_weapon = botw::abi::call<u32>(0x02950df8u, rawPtr(mActor), 0u) != 0u;
    const bool is_sitting = static_cast<bool>(*rawPtr(mIsSitting_d));
    if (has_weapon && !is_sitting) {
        change_with_target(rodataStr<0x1012e338u>("抜刀"), rawPtr(mTargetPos_d));
        return;
    }
    if (!is_sitting && mField4c == 0u &&
        botw::abi::call<u32>(0x02797538u, this, rawPtr(mTargetPos_d)) == 0u) {
        change_with_target(rodataStr<0x1012e364u>("気付く"), rawPtr(mTargetPos_d));
        return;
    }

    aiChangeChildRaw(this, rodataStr<0x1012e38cu>("アラート"));
}

void NPCConfront::leave_() { botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 1); }

void NPCConfront::loadParams_() {
    getStaticParam(&mCounterGuardCount_s, "CounterGuardCount");
    getStaticParam(&mReleaseDistance_s, "ReleaseDistance");
    getStaticParam(&mReleaseTime_s, "ReleaseTime");
    getStaticParam(&mCounterRate_s, "CounterRate");
    getStaticParam(&mDirectTurnAngle_s, "DirectTurnAngle");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mIsTimeOver_d, "IsTimeOver");
    getDynamicParam(&mIsSitting_d, "IsSitting");
    getDynamicParam(&mIsNeedUnEquipWeapon_d, "IsNeedUnEquipWeapon");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTerrorEmitter_d, "TerrorEmitter");
}

bool NPCConfront::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce34u, 0x1048ce30u, 0x1012e2d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012e2c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012e2b8u>>(type);
}

BOTW_EXPORT(0x027971b0, &NPCConfront::init_);
BOTW_EXPORT(0x02797700, &NPCConfront::enter_);
BOTW_EXPORT(0x02798ee0, &NPCConfront::leave_);
BOTW_EXPORT(0x02798eec, &NPCConfront::loadParams_);

BOTW_EXPORT(0x0279715c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0279a320, &NPCConfront::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
