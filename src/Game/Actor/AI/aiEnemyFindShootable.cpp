// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyFindShootable.h"

#include <array>
#include <cstring>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct ShootableLinkBuf {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mProc{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(ShootableLinkBuf, 0x0c);

struct ShootableGrabParam {
    std::array<be<f32>, 12> mMtx{};
    be<u32> mRadiusBits{};
    u8 mCanGrabHeavy{};
    u8 mFlag35{};
    u8 mFlag36{};
    u8 mPad37{};
};
BOTW_CHECK_SIZE(ShootableGrabParam, 0x38);

template <typename T> inline T readShootableField(const void* base, s32 offset) {
#if BOTW_GUEST_LAYOUT
    const u32 ea = botw::host_to_guest(base) + static_cast<u32>(offset);
    be<T> val{};
    std::memcpy(&val, botw::guest_to_host<const void>(ea), sizeof(val));
    return static_cast<T>(val);
#else
    (void)base;
    (void)offset;
    return T{};
#endif
}

template <typename T> inline void writeShootableField(void* base, s32 offset, T value) {
#if BOTW_GUEST_LAYOUT
    const u32 ea = botw::host_to_guest(base) + static_cast<u32>(offset);
    const be<T> val(value);
    std::memcpy(botw::guest_to_host<void>(ea), &val, sizeof(val));
#else
    (void)base;
    (void)offset;
    (void)value;
#endif
}

inline void* shootableFieldPtr(void* base, s32 offset) {
#if BOTW_GUEST_LAYOUT
    const u32 ea = botw::host_to_guest(base) + static_cast<u32>(offset);
    return botw::guest_to_host<u8>(ea);
#else
    (void)base;
    (void)offset;
    return nullptr;
#endif
}

inline u32 readShootableGlobalU32(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    be<u32> val{};
    std::memcpy(&val, botw::guest_to_host<const void>(guest_addr), sizeof(val));
    return static_cast<u32>(val);
#else
    (void)guest_addr;
    return 0u;
#endif
}

inline f32 readShootableGlobalF32(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    be<f32> val{};
    std::memcpy(&val, botw::guest_to_host<const void>(guest_addr), sizeof(val));
    return static_cast<f32>(val);
#else
    (void)guest_addr;
    return 0.0f;
#endif
}

inline void writeShootableGlobalU32(u32 guest_addr, u32 value) {
#if BOTW_GUEST_LAYOUT
    const be<u32> val(value);
    std::memcpy(botw::guest_to_host<void>(guest_addr), &val, sizeof(val));
#else
    (void)guest_addr;
    (void)value;
#endif
}

void acquireShootableTargetLink(const void* link_desc, ShootableLinkBuf* out_link) {
    out_link->mFlag0 = 0u;
    out_link->mFlag8 = 0u;
    out_link->mProc = 0u;
    const s32 id = readShootableField<s32>(link_desc, 0x04);
    if (id == -1) {
        botw::abi::call<void>(0x031f9dc0u, out_link, nullptr);
        return;
    }

    const u32 mgr = readShootableField<u32>(link_desc, 0x00);
    void* lock_obj = botw::abi::call<void*>(0x0378d87cu, mgr);
    const u32 flag = readShootableField<u8>(link_desc, 0x08);
    void* proc = botw::abi::call<void*>(0x0378d8dcu, mgr, static_cast<u32>(id), flag);
    if (proc != nullptr) {
        if (readShootableGlobalU32(0x10485cd8u) == 0u) {
            writeShootableGlobalU32(0x10485cdcu, 0x100ead58u);
            writeShootableGlobalU32(0x10485cd8u, 1u);
        }
        if (virtualCall<u32>(proc, 0xe8u, 0u, botw::global_ptr_at<u8, 0x10485cdcu>()) == 0u) {
            proc = nullptr;
        }
        botw::abi::call<void>(0x031f9dc0u, out_link, proc);
    }
    if (lock_obj != nullptr) {
        botw::abi::call<void>(0x030bb69cu, lock_obj);
    }
}

} // namespace

bool EnemyFindShootable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bcc8u, 0x1048bcccu, 0x100ead48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ead38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ead28u>>(type);
}

bool EnemyFindShootable::init_(sead::Heap* heap) { return true; }

void EnemyFindShootable::calc_() {
    botw::GuestLocal<ShootableLinkBuf> target_link{};
    acquireShootableTargetLink(rawPtr(mTargetActor_d), target_link.ptr());

    const void* target_mtx = botw::abi::call<const void*>(0x030e3a9cu, target_link.ptr());
    writeShootableField<u32>(&mTargetPos, 0x00, readShootableField<u32>(target_mtx, 0x0c));
    writeShootableField<u32>(&mTargetPos, 0x04, readShootableField<u32>(target_mtx, 0x1c));
    writeShootableField<u32>(&mTargetPos, 0x08, readShootableField<u32>(target_mtx, 0x2c));
    mTargetFlag = static_cast<u8>(botw::abi::call<u32>(0x030e44e4u, target_link.ptr(), 0x1eu));

    botw::GuestLocal<sead::SafeString> chase_key(sead::SafeString::fromGuestAddr(0x100eada8u));
    ksys::act::ai::ActionBase* child = nullptr;
    u32 is_finished = 0u;
    if (botw::abi::call<u32>(0x037b82e8u, this, chase_key.ptr()) != 0u) {
        botw::GuestLocal<sead::Vector3f> pos{};
        writeShootableField<u32>(pos.ptr(), 0x00, readShootableField<u32>(&mTargetPos, 0x00));
        writeShootableField<u32>(pos.ptr(), 0x04, readShootableField<u32>(&mTargetPos, 0x04));
        writeShootableField<u32>(pos.ptr(), 0x08, readShootableField<u32>(&mTargetPos, 0x08));
        botw::abi::call<void>(0x02950718u, rawPtr(mActor), pos.ptr());
        child = vcallGetCurrentChild();
        is_finished = virtualCall<u32>(child, 0x0cu, 4u);
    } else {
        botw::abi::call<void>(0x02950880u, rawPtr(mActor));
        child = vcallGetCurrentChild();
        is_finished = virtualCall<u32>(child, 0x0cu, 4u);
    }

    auto try_grab_target = [&](bool set_flag36) {
        botw::GuestLocal<ShootableLinkBuf> action_link{};
        acquireShootableTargetLink(rawPtr(mTargetActor_d), action_link.ptr());

        void* actor = rawPtr(mActor);
        botw::GuestLocal<ShootableGrabParam> grab{};
        botw::abi::call<void>(0x03c6fe5cu, shootableFieldPtr(actor, 0x1f8), grab.ptr());

        botw::GuestLocal<sead::Vector3f> scaled_offset{};
        const void* att_offset = rawPtr(mAttOffset_s);
        writeShootableField<u32>(scaled_offset.ptr(), 0x00,
                                 readShootableField<u32>(att_offset, 0x00));
        writeShootableField<u32>(scaled_offset.ptr(), 0x04,
                                 readShootableField<u32>(att_offset, 0x04));
        writeShootableField<u32>(scaled_offset.ptr(), 0x08,
                                 readShootableField<u32>(att_offset, 0x08));

        const f32 sx = readShootableField<f32>(scaled_offset.ptr(), 0x00) *
                       readShootableField<f32>(actor, 0x274);
        const f32 sy = readShootableField<f32>(scaled_offset.ptr(), 0x04) *
                       readShootableField<f32>(actor, 0x278);
        const f32 sz = readShootableField<f32>(scaled_offset.ptr(), 0x08) *
                       readShootableField<f32>(actor, 0x27c);
        writeShootableField<f32>(scaled_offset.ptr(), 0x00, sx);
        writeShootableField<f32>(scaled_offset.ptr(), 0x04, sy);
        writeShootableField<f32>(scaled_offset.ptr(), 0x08, sz);

        botw::abi::call<void>(0x03c6fe08u, grab.ptr(), scaled_offset.ptr(), scaled_offset.ptr());

        void* actor_after = rawPtr(mActor);
        const f32 tx = readShootableField<f32>(actor_after, 0x204) +
                       readShootableField<f32>(scaled_offset.ptr(), 0x00);
        const f32 ty = readShootableField<f32>(actor_after, 0x214) +
                       readShootableField<f32>(scaled_offset.ptr(), 0x04);
        const f32 tz = readShootableField<f32>(actor_after, 0x224) +
                       readShootableField<f32>(scaled_offset.ptr(), 0x08);
        grab->mMtx[3] = tx;
        grab->mMtx[7] = ty;
        grab->mMtx[11] = tz;
        if (set_flag36) {
            grab->mFlag36 = 0u;
        }
        grab->mFlag35 = 1u;
        grab->mCanGrabHeavy = readShootableField<u8>(rawPtr(mCanGrabHeavy_s), 0x00);
        grab->mRadiusBits = readShootableField<u32>(rawPtr(mGrabCheckRadius_s), 0x00);

        botw::GuestLocal<sead::SafeString> action_key(sead::SafeString::fromGuestAddr(0x100eadb0u));
        const u32 result = botw::abi::call<u32>(0x030e7324u, action_link.ptr(), action_key.ptr(),
                                                actor_after, grab.ptr(), 0u);
        if (result != 0u) {
            botw::abi::call<void>(0x025ab9f0u, this);
        } else if (!set_flag36) {
            aiSetFailed(this);
        }
        botw::abi::call<void>(0x031f9d70u, action_link.ptr(), 2u);
    };

    if (is_finished != 0u || virtualCall<u32>(child, 0x0cu, 3u) != 0u) {
        botw::GuestLocal<sead::SafeString> chase_key2(sead::SafeString::fromGuestAddr(0x100eada8u));
        if (botw::abi::call<u32>(0x037b82e8u, this, chase_key2.ptr()) == 0u) {
            aiSetFinished(this);
            botw::abi::call<void>(0x031f9d70u, target_link.ptr(), 2u);
            return;
        }
        try_grab_target(false);
    } else {
        ksys::act::ai::ActionBase* active_child = vcallGetCurrentChild();
        if (virtualCall<u32>(active_child, 0x0cu, 5u) != 0u) {
            botw::GuestLocal<sead::SafeString> chase_key3(
                sead::SafeString::fromGuestAddr(0x100eada8u));
            if (botw::abi::call<u32>(0x037b82e8u, this, chase_key3.ptr()) != 0u) {
                const u32 target_valid = botw::abi::call<u32>(0x0378da88u, rawPtr(mTargetActor_d));
                if (target_valid == 0u || mTargetFlag != 0u ||
                    botw::abi::call<u32>(0x0295545cu, rawPtr(mTargetActor_d), rawPtr(mActor),
                                         readShootableField<f32>(rawPtr(mChaseItemDist_s), 0x00),
                                         readShootableField<f32>(rawPtr(mChaseItemSpeed_s), 0x00),
                                         readShootableGlobalF32(0x100eada4u)) != 0u) {
                    aiSetFailed(this);
                    botw::abi::call<void>(0x031f9d70u, target_link.ptr(), 2u);
                    return;
                }
                try_grab_target(true);
            }
        }
    }

    botw::GuestLocal<sead::SafeString> chase_key_end(sead::SafeString::fromGuestAddr(0x100eada8u));
    const u32 in_chase = botw::abi::call<u32>(0x037b82e8u, this, chase_key_end.ptr());
    ksys::act::ai::ActionBase* target_child = vcallGetCurrentChild();
    if (target_child != nullptr) {
        void* pos_ptr = in_chase != 0u ? static_cast<void*>(&mTargetPos)
                                       : botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
        botw::GuestLocal<sead::SafeString> target_pos_key(
            sead::SafeString::fromGuestAddr(0x100eadb8u));
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter{};
        setter->delta = 0;
        setter->index = -1;
        setter->fn_or_vptr_off = 0x025ac720u;
        target_child->setDynamicParamImpl<0x025aca70u>(pos_ptr, target_pos_key.ptr(), setter.ptr());
    }

    botw::abi::call<void>(0x031f9d70u, target_link.ptr(), 2u);
}

void EnemyFindShootable::loadParams_() {
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mAttOffset_s, "AttOffset");
    getStaticParam(&mCanGrabHeavy_s, "CanGrabHeavy");
    getStaticParam(&mGrabCheckRadius_s, "GrabCheckRadius");
    getStaticParam(&mChaseItemDist_s, "ChaseItemDist");
    getStaticParam(&mChaseItemSpeed_s, "ChaseItemSpeed");
}

BOTW_EXPORT(0x025acc04, &EnemyFindShootable::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025accc0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025ab7b4, &EnemyFindShootable::init_);
BOTW_EXPORT(0x025abacc, &EnemyFindShootable::calc_);
BOTW_EXPORT(0x025ac498, &EnemyFindShootable::loadParams_);

} // namespace uking::ai
