// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAssassinBossIronBallAppear.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct IronBallAppearFixedString32 {
    be<u32> string_top;
    be<u32> vtable;
    be<s32> buffer_size;
    u8 buffer[32];
};

bool isIronBallAppearActor(void* actor) {
    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x1001dd08u);
    }
    if (actor == nullptr)
        return false;
    return detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) != 0u;
}

void initIronBallAppearFixedString32(IronBallAppearFixedString32* str) {
    detail::writePtr(str, 0x0, detail::fieldPtr(str, 0x0c));
    str->vtable = 0x10263950u;
    str->buffer_size = 32;
    botw::abi::call<void>(0x030b0fbcu, str);
    detail::writeField<u8>(detail::readPtr(str, 0x0), 0x0, detail::readGlobal<u8>(0x10263a00u));
    str->vtable = 0x1001dc60u;
}

u8* ironBallAppearSlotPtr(sead::Buffer<u8>& buf, s32 index) {
    u8* base = detail::ptrOf(buf.mBuffer);
    const u32 sz = static_cast<u32>(static_cast<s32>(buf.mSize));
    return (static_cast<u32>(index) < sz) ? (base + static_cast<u32>(index) * 0x5cu) : base;
}

} // namespace

void AssassinBossIronBallAppear::destroy(AssassinBossIronBallAppear* self, u32 flags) {
    if (self == nullptr)
        return;

    detail::writeField<u32>(self, 0x0c, 0x1001ddb4u);

    void* actor = detail::ptrOf(self->mActor);
    if (isIronBallAppearActor(actor)) {
        botw::GuestLocal<IronBallAppearFixedString32> name;
        initIronBallAppearFixedString32(&*name);
        for (s32 i = 0; i < detail::readField<s32>(detail::ptrOf(self->mIronBallNum_s), 0x0); ++i) {
            detail::vcallAt<void>(detail::fieldPtr(self, 0x28), 0x4, 0x1c);
            botw::abi::call<void>(0x030b0e10u, &*name, detail::globalPtr(0x1001dd18u),
                                  detail::readPtr(self, 0x28), i);
            botw::abi::call<void>(0x03126cb0u, detail::fieldPtr(actor, 0xbf0), &*name);
        }
    }

    void* elem_buf = detail::readPtr(self, 0x34);
    if (elem_buf != nullptr) {
        s32 count = detail::readField<s32>(self, 0x30);
        for (s32 i = 0; i < count; ++i) {
            void* elem = detail::fieldPtr(elem_buf, i * 0x5c);
            detail::vcallAt<void>(elem, 0x0c, 0x0c, 2u);
            count = detail::readField<s32>(self, 0x30);
            elem_buf = detail::readPtr(self, 0x34);
        }
        void* heap =
            botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u), elem_buf);
        detail::vcallAt<void>(heap, 0x0c, 0x3c, detail::readPtr(self, 0x34));
        detail::writeField<u32>(self, 0x30, 0u);
        detail::writePtr(self, 0x34, nullptr);
    }

    void* flags_buf = detail::readPtr(self, 0x3c);
    if (flags_buf != nullptr) {
        void* heap =
            botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u), flags_buf);
        detail::vcallAt<void>(heap, 0x0c, 0x3c, detail::readPtr(self, 0x3c));
        detail::writeField<u32>(self, 0x38, 0u);
        detail::writePtr(self, 0x3c, nullptr);
    }

    botw::abi::call<void>(0x030eb73cu, detail::fieldPtr(self, 0x04), 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void AssassinBossIronBallAppear::loadParams_() {
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mCreateDist_s, "CreateDist");
    getStaticParam(&mBackDist_s, "BackDist");
    getStaticParam(&mTopOffsetY_s, "TopOffsetY");
    getStaticParam(&mBaseOffsetY_s, "BaseOffsetY");
    getStaticParam(&mIronBallPartsName_s, "IronBallPartsName");
    getStaticParam(&mUDLimit_s, "UDLimit");
}

bool AssassinBossIronBallAppear::init_(sead::Heap* heap) {
    const s32 num = static_cast<s32>(*detail::ptrOf(mIronBallNum_s));
    if (num > 0) {
        sead::Heap* alloc_heap = heap;
        if (alloc_heap == nullptr) {
            alloc_heap =
                botw::abi::call<sead::Heap*>(0x030aa1acu, detail::readGlobalPtr(0x1046c8b0u));
        }
        u8* buf = detail::vcallAt<u8*>(alloc_heap, 0x0c, 0x34,
                                       static_cast<s32>(static_cast<u32>(num) * 0x5cu), 4);
        if (buf != nullptr) {
            for (s32 i = 0; i < num; ++i) {
                u8* elem = buf + static_cast<u32>(i) * 0x5cu;
                detail::writeField<u32>(elem, 0x00, 0u);
                detail::writeField<u32>(elem, 0x04, 0x08000037u);
                detail::writeField<u8>(elem, 0x08, 0u);
                detail::writeField<u32>(elem, 0x0c, 0x1001dcc0u);
                u8* sub = elem + 0x10u;
                botw::abi::call<void>(0x0378dca0u, sub);
                botw::abi::call<void>(0x0378dca0u, sub + 0x0cu);
                detail::writeField<u32>(sub, 0x18, detail::readGlobal<u32>(0x10549dd0u));
                detail::writeField<u32>(sub, 0x1c, detail::readGlobal<u32>(0x10549dd4u));
                detail::writeField<u32>(sub, 0x20, detail::readGlobal<u32>(0x10549dd8u));
                detail::writeField<u32>(sub, 0x3c, 0u);
                detail::writeField<u32>(sub, 0x40, 0u);
                detail::writeField<u32>(sub, 0x44, 0u);
                detail::writeField<u32>(sub, 0x48, 0u);
            }
            mIronBalls.mSize = num;
            mIronBalls.mBuffer = buf;
        }
    }
    if (detail::ptrOf(mIronBalls.mBuffer) == nullptr)
        return false;

    const s32 flag_num = static_cast<s32>(*detail::ptrOf(mIronBallNum_s));
    if (flag_num > 0) {
        sead::Heap* alloc_heap = heap;
        if (alloc_heap == nullptr) {
            alloc_heap =
                botw::abi::call<sead::Heap*>(0x030aa1acu, detail::readGlobalPtr(0x1046c8b0u));
        }
        be<u8>* flags_buf = detail::vcallAt<be<u8>*>(alloc_heap, 0x0c, 0x34, flag_num, 4);
        if (flags_buf != nullptr) {
            mSpawnedFlags.mSize = flag_num;
            mSpawnedFlags.mBuffer = flags_buf;
        }
    }
    if (detail::ptrOf(mSpawnedFlags.mBuffer) == nullptr)
        return false;

    if (botw::global_at<be<u32>, 0x104867bcu>() == 0u) {
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1001dd08u;
    }

    void* actor = detail::ptrOf(mActor);
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x104867b8u>()) != 0u) {
        if (static_cast<s32>(*detail::ptrOf(mIronBallNum_s)) > 0) {
            botw::GuestLocal<sead::FixedSafeString<0x20>> name_buf(0x10263950u);
#if BOTW_GUEST_LAYOUT
            name_buf->mVtable = gptr<const void>::from_raw(0x1001dc60u);
#endif
            for (s32 i = 0; i < static_cast<s32>(*detail::ptrOf(mIronBallNum_s)); ++i) {
                mIronBallPartsName_s.callAssureTermination();
                botw::abi::call<void>(0x030b0e10u, name_buf.ptr(), detail::globalPtr(0x1001dd20u),
                                      mIronBallPartsName_s.cstr(), i);
                botw::abi::call<void>(0x03126af4u, reinterpret_cast<u8*>(actor) + 0xbf0u,
                                      name_buf.ptr(), heap);
            }
        }
    }

    for (s32 i = 0; i < static_cast<s32>(*detail::ptrOf(mIronBallNum_s)); ++i) {
        u8* base = detail::ptrOf(mIronBalls.mBuffer);
        const u32 sz = static_cast<u32>(static_cast<s32>(mIronBalls.mSize));
        u8* elem = (static_cast<u32>(i) < sz) ? (base + static_cast<u32>(i) * 0x5cu) : base;
        void* owner = detail::ptrOf(mActor);
        if (owner != nullptr) {
            detail::writePtr(elem, 0x00, reinterpret_cast<u8*>(owner) + 0x3d4u);
        } else {
            detail::writeField<u32>(elem, 0x00, 0x3d4u);
        }
    }
    return true;
}

void AssassinBossIronBallAppear::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const s32 count = mSpawnedFlags.mSize;
    for (s32 i = 0; i < count; ++i)
        detail::ptrOf(mSpawnedFlags.mBuffer)[i] = 0;
    mSpawnCount = 0;
    mFlags.set(Flag_Changeable);
}

void AssassinBossIronBallAppear::leave_() {}

void AssassinBossIronBallAppear::calc_() {
    botw::GuestLocal<ksys::act::ai::GhsPmf> is_active;
    detail::copyWords(is_active.ptr(), detail::globalPtr(0x1001dc08u), 2u);

    void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
    if (botw::abi::call<u32>(0x0370f324u, as_ctrl, 0x47u, 0u, 0u, 0u, is_active.ptr(), 1u) == 0u)
        return;

    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> base_pos;
    detail::writeField<u32>(base_pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(base_pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(base_pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));

    if (!isIronBallAppearActor(actor))
        return;

    if (static_cast<s32>(mSpawnCount) >= static_cast<s32>(mSpawnedFlags.mSize)) {
        detail::setFailed(this);
        return;
    }

    botw::GuestLocal<IronBallAppearFixedString32> name;
    initIronBallAppearFixedString32(&*name);

    botw::GuestLocal<sead::Vector3f> front;
    const f32 fx = detail::readField<f32>(actor, 0x200);
    const f32 fy = detail::readField<f32>(actor, 0x210);
    const f32 fz = detail::readField<f32>(actor, 0x220);
    const f32 back_dist = detail::readField<f32>(detail::ptrOf(mBackDist_s), 0x0);
    detail::writeField<u32>(front.ptr(), 0x0, detail::readField<u32>(actor, 0x200));
    detail::writeField<u32>(front.ptr(), 0x4, detail::readField<u32>(actor, 0x210));
    detail::writeField<u32>(front.ptr(), 0x8, detail::readField<u32>(actor, 0x220));

    const f32 neg_fx = -fx;
    const f32 neg_fy = -fy;
    const f32 neg_fz = -fz;
    botw::GuestLocal<sead::Vector3f> origin;
    origin->x = detail::readField<f32>(base_pos.ptr(), 0x0) + neg_fx * back_dist;
    origin->y = detail::readField<f32>(base_pos.ptr(), 0x4) + neg_fy * back_dist;
    origin->z = detail::readField<f32>(base_pos.ptr(), 0x8) + neg_fz * back_dist;

    const f32 kZero = 0.0f;
    f32 min_cos = kZero;
    s32 count = detail::readField<s32>(detail::ptrOf(mIronBallNum_s), 0x0);
    for (s32 i = 0; i < count; ++i) {
        const f32 ang = detail::readGlobal<f32>(0x1049ec5cu + static_cast<u32>(i) * 4u);
        const f32 cos_val = botw::abi::call<f32>(0x0205495cu, ang);
        if (cos_val < min_cos)
            min_cos = cos_val;
        count = detail::readField<s32>(detail::ptrOf(mIronBallNum_s), 0x0);
    }

    const f32 create_dist_y = detail::readField<f32>(detail::ptrOf(mCreateDist_s), 0x0);
    const f32 base_offset_y = detail::readField<f32>(detail::ptrOf(mBaseOffsetY_s), 0x0);
    origin->y = static_cast<f32>(origin->y) + detail::nmsub(create_dist_y, min_cos, base_offset_y);

    const s32 spawn_idx = static_cast<s32>(mSpawnCount);
    detail::vcallAt<void>(this, 0x0c, 0x104, spawn_idx);

    botw::GuestLocal<sead::Vector3f> dir;
    detail::copyWords(dir.ptr(), detail::globalPtr(0x10549de8u), 3u);
    botw::GuestLocal<detail::LocalStorage<0x30>> rot_mtx;
    if (spawn_idx < 2) {
        const f32 ang = detail::readGlobal<f32>(0x1049ec5cu + static_cast<u32>(spawn_idx) * 4u);
        botw::abi::call<void>(0x02017804u, rot_mtx.ptr(), front.ptr(), ang);
        botw::abi::call<void>(0x03c6fe08u, rot_mtx.ptr(), dir.ptr(), dir.ptr());
    } else {
        const f32 kStepDeg = 22.5f;
        const f32 kDegToRad = 0.01745329238474369f;
        const f32 angle = (kStepDeg * static_cast<f32>(spawn_idx - 3)) * kDegToRad;
        botw::GuestLocal<sead::Vector3f> euler;
        euler->x = kZero;
        euler->y = angle;
        euler->z = kZero;
        botw::abi::call<void>(0x020225b4u, rot_mtx.ptr(), euler.ptr());
        botw::abi::call<void>(0x03c6fe08u, rot_mtx.ptr(), dir.ptr(), dir.ptr());
    }

    detail::vcallAt<void>(detail::fieldPtr(this, 0x28), 0x4, 0x1c);
    botw::abi::call<void>(0x030b0e10u, &*name, detail::globalPtr(0x1001dd44u),
                          detail::readPtr(this, 0x28), spawn_idx);

    botw::GuestLocal<sead::Vector3f> spawn_pos;
    detail::copyWords(spawn_pos.ptr(), origin.ptr(), 3u);
    const f32 create_dist = detail::readField<f32>(detail::ptrOf(mCreateDist_s), 0x0);
    spawn_pos->x = static_cast<f32>(spawn_pos->x) + static_cast<f32>(dir->x) * create_dist;
    spawn_pos->y = static_cast<f32>(spawn_pos->y) + static_cast<f32>(dir->y) * create_dist;
    spawn_pos->z = static_cast<f32>(spawn_pos->z) + static_cast<f32>(dir->z) * create_dist;
    if (spawn_idx == 0) {
        spawn_pos->y = static_cast<f32>(spawn_pos->y) +
                       detail::readField<f32>(detail::ptrOf(mTopOffsetY_s), 0x0);
    }

    void* link_info = botw::abi::call<void*>(0x031271f0u, detail::fieldPtr(actor, 0xbf0), &*name);
    botw::GuestLocal<detail::LocalStorage<0x0c>> actor_ref;
    detail::writeField<u8>(actor_ref.ptr(), 0x0, 0u);
    detail::writeField<u32>(actor_ref.ptr(), 0x4, 0u);
    detail::writeField<u8>(actor_ref.ptr(), 0x8, 0u);

    const s32 link_id = detail::readField<s32>(link_info, 0x4);
    if (link_id == -1) {
        botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr(), 0u);
    } else {
        void* lock = botw::abi::call<void*>(0x0378d87cu, detail::readPtr(link_info, 0x0));
        const u8 link_flag = detail::readField<u8>(link_info, 0x8);
        void* target = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(link_info, 0x0),
                                              detail::readField<s32>(link_info, 0x4), link_flag);
        if (target != nullptr) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x1001dc98u);
            }
            if (detail::vcallAt<u32>(target, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
                target = nullptr;
            botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    if (botw::abi::call<u32>(0x030e0f04u, actor_ref.ptr()) != 0u) {
        void* target_pos = botw::abi::call<void*>(0x0294e940u, detail::ptrOf(mActor));
        botw::GuestLocal<sead::Vector3f> delta;
        detail::copyWords(delta.ptr(), target_pos, 3u);
        delta->x = static_cast<f32>(delta->x) - static_cast<f32>(spawn_pos->x);
        delta->y = static_cast<f32>(delta->y) - static_cast<f32>(spawn_pos->y);
        delta->z = static_cast<f32>(delta->z) - static_cast<f32>(spawn_pos->z);

        const f32 dx = static_cast<f32>(delta->x);
        const f32 dy = static_cast<f32>(delta->y);
        const f32 dz = static_cast<f32>(delta->z);
        const f32 len_sq = std::fmaf(dy, dy, dx * dx) + dz * dz;
        if (len_sq > kZero) {
            const f32 inv = detail::invSqrt(len_sq);
            delta->x = static_cast<f32>(delta->x) * inv;
            delta->y = static_cast<f32>(delta->y) * inv;
            delta->z = static_cast<f32>(delta->z) * inv;
        }

        const f32 ndx = static_cast<f32>(delta->x);
        const f32 ndz = static_cast<f32>(delta->z);
        const f32 xz_sq = ndx * ndx + ndz * ndz;
        const f32 xz_len = (xz_sq > kZero) ? (detail::invSqrt(xz_sq) * xz_sq) : (kZero * xz_sq);
        const f32 pitch = botw::abi::call<f32>(0x02022574u, static_cast<f32>(delta->y), xz_len);
        const f32 ud_limit = detail::readField<f32>(detail::ptrOf(mUDLimit_s), 0x0);
        if (std::fabs(pitch) > ud_limit) {
            const f32 sin_lim = botw::abi::call<f32>(0x020ef178u, ud_limit);
            const f32 sign = (-static_cast<f32>(delta->y) >= kZero) ? -1.0f : 1.0f;
            const f32 clamped_y = (xz_len * sin_lim) * sign;
            delta->y = clamped_y;
            const f32 new_len_sq =
                std::fmaf(static_cast<f32>(delta->z), static_cast<f32>(delta->z),
                          std::fmaf(static_cast<f32>(delta->x), static_cast<f32>(delta->x),
                                    clamped_y * clamped_y));
            if (new_len_sq > kZero) {
                const f32 inv = detail::invSqrt(new_len_sq);
                delta->x = static_cast<f32>(delta->x) * inv;
                delta->y = static_cast<f32>(delta->y) * inv;
                delta->z = static_cast<f32>(delta->z) * inv;
            }
        }

        botw::abi::call<void>(0x037d045cu, rot_mtx.ptr(), delta.ptr(),
                              detail::globalPtr(0x10549de8u), spawn_pos.ptr(), 0u);
        botw::abi::call<u32>(0x030e0e24u, actor_ref.ptr(), rot_mtx.ptr(), 0u, 0u, 0u, 0u, 6u, -1);
        botw::abi::call<void>(0x030e895cu, actor_ref.ptr(), detail::ptrOf(mActor));

        const u32 flag_sz = static_cast<u32>(static_cast<s32>(mSpawnedFlags.mSize));
        be<u8>* flag_base = detail::ptrOf(mSpawnedFlags.mBuffer);
        const u32 flag_idx =
            (static_cast<u32>(spawn_idx) < flag_sz) ? static_cast<u32>(spawn_idx) : 0u;
        flag_base[flag_idx] = 1u;
        mSpawnCount = static_cast<s32>(mSpawnCount) + 1;
        botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
        return;
    }

    u8* slot = ironBallAppearSlotPtr(mIronBalls, spawn_idx);
    void* actor_base = detail::ptrOf(mActor);
    while (detail::readField<u32>(slot, 0x58) == 1u) {
    }
    while (detail::readField<u32>(slot, 0x58) != 0u) {
    }
    detail::writeField<u32>(slot, 0x58, 1u);

    botw::abi::call<void>(0x0378dce8u, detail::fieldPtr(slot, 0x10), actor_base, 0u);
    botw::abi::call<void>(0x0378dc60u, detail::fieldPtr(slot, 0x1c),
                          detail::fieldPtr(actor, 0x844));
    detail::writeField<u32>(slot, 0x4c, 0u);
    detail::copyWords(detail::fieldPtr(slot, 0x28), spawn_pos.ptr(), 3u);
    detail::copyWords(detail::fieldPtr(slot, 0x34), detail::globalPtr(0x10549dd0u), 3u);
    detail::writeField<u32>(slot, 0x50, 1u);
    detail::copyWords(detail::fieldPtr(slot, 0x40), spawn_pos.ptr(), 3u);
    detail::writeField<u32>(slot, 0x54, 0u);
    botw::abi::call<void>(0x02022594u);

    while (detail::readField<u32>(slot, 0x58) != 1u) {
    }
    detail::writeField<u32>(slot, 0x58, 0u);

    u8* slot_after = ironBallAppearSlotPtr(mIronBalls, spawn_idx);
    botw::abi::call<u32>(0x02b38a6cu, slot_after, link_info, 1u);
    mSpawnCount = static_cast<s32>(mSpawnCount) + 1;
    botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
}

bool AssassinBossIronBallAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487720u, 0x1048771cu, 0x1001dcd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001dc20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001dc10u>>(type);
}

BOTW_EXPORT(0x020edbc4, &AssassinBossIronBallAppear::destroy);
BOTW_EXPORT(0x020eddd0, &AssassinBossIronBallAppear::init_);
BOTW_EXPORT(0x020ee1dc, &AssassinBossIronBallAppear::calc_);
BOTW_EXPORT(0x020eea84, &AssassinBossIronBallAppear::loadParams_);

BOTW_EXPORT(0x020ee19c, &AssassinBossIronBallAppear::enter_);
BOTW_EXPORT(0x020eea80, &AssassinBossIronBallAppear::leave_);
BOTW_EXPORT(0x020ef0b8, &AssassinBossIronBallAppear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
