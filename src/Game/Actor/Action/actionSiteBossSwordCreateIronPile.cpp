// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordCreateIronPile.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct IronPileParamsBuf {
    be<u32> mHead{};
    u8 mPack[0xc4]{};
    gptr<const void> mVtable{};
};
BOTW_CHECK_SIZE(IronPileParamsBuf, 0xcc);

struct IronPileProcLink {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    be<u32> mWord4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(IronPileProcLink, 0x0c);

struct IronPileNameBuf {
    char mData[0x50]{};
};

[[maybe_unused]] bool checkIronPileDynamicCast(const void* obj, u32 guard_addr, u32 type_addr,
                                               u32 parent_addr) {
    if (detail::readGlobal<u32>(guard_addr) == 0u) {
        detail::writeGlobal<u32>(guard_addr, 1u);
        detail::writeGlobal<u32>(type_addr, parent_addr);
    }
    if (obj == nullptr)
        return false;
    return detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(type_addr)) != 0u;
}

[[maybe_unused]] u32 checkedIronPileStringSize(void* str_obj, const void*& out_cstr) {
    detail::vcallAt<void>(str_obj, 0x04, 0x1c);
    out_cstr = detail::readPtr(str_obj, 0x00);
    detail::vcallAt<void>(str_obj, 0x04, 0x1c);
    const void* p = detail::readPtr(str_obj, 0x00);
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    s32 len = 0;
    while (detail::readField<u8>(p, len) != nul) {
        ++len;
        if (len > 0x80000) {
            len = 0;
            break;
        }
    }
    return static_cast<u32>(len + 1);
}

struct IronPileScalarSlot {
    be<s32> mVal{};
    be<u32> mGuard{};
};

[[maybe_unused]] void addIronPileBoolParam(void* pack, u32 key_addr, u8 value) {
    botw::GuestLocal<sead::SafeString> key(detail::globalPtr<const char>(key_addr));
    botw::GuestLocal<IronPileScalarSlot> slot{};
    detail::writeField<u8>(slot.ptr(), 0, value);
    botw::abi::call<void>(0x031f9870u, pack, slot.ptr(), key.ptr(), 1u, 3u);
}

[[maybe_unused]] void addIronPileIntParam(void* pack, u32 key_addr, s32 value) {
    botw::GuestLocal<sead::SafeString> key(detail::globalPtr<const char>(key_addr));
    botw::GuestLocal<IronPileScalarSlot> slot{};
    slot->mVal = value;
    botw::abi::call<void>(0x031f9870u, pack, slot.ptr(), key.ptr(), 4u, 0u);
}

} // namespace

void SiteBossSwordCreateIronPile::destroy(SiteBossSwordCreateIronPile* self, u32 flags) {
    if (!self)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x100a526cu);
#endif

    void* actor = detail::ptrOf(self->mActor);
    if (checkIronPileDynamicCast(actor, 0x104867bcu, 0x104867b8u, 0x100a4facu) &&
        detail::ptrOf(self->mCreateNum_s) != nullptr) {
        for (s32 i = 0; i < static_cast<s32>(*detail::ptrOf(self->mCreateNum_s)) + 1; ++i) {
            botw::GuestLocal<IronPileNameBuf> name_buf{};
            botw::abi::call<void>(0x023ded4cu, name_buf.ptr(), detail::globalPtr(0x100a5008u), i);
            void* part_mgr = detail::fieldPtr(actor, 0xbf0);
            void* link_check = botw::abi::call<void*>(0x031271f0u, part_mgr, name_buf.ptr());
            if (botw::abi::call<u32>(0x0378da88u, link_check) != 0u) {
                botw::GuestLocal<IronPileProcLink> link{};
                link->mFlag0 = 0u;
                link->mWord4 = 0u;
                link->mFlag8 = 0u;
                void* ref = botw::abi::call<void*>(0x031271f0u, part_mgr, name_buf.ptr());
                const s32 proc_id = detail::readField<s32>(ref, 4);
                if (proc_id == -1) {
                    botw::abi::call<void>(0x031f9dc0u, link.ptr(), nullptr);
                } else {
                    void* link_obj = detail::readPtr(ref, 0);
                    void* lock = botw::abi::call<void*>(0x0378d87cu, link_obj);
                    const u8 link_flag = detail::readField<u8>(ref, 8);
                    void* proc = botw::abi::call<void*>(0x0378d8dcu, link_obj, proc_id,
                                                        static_cast<u32>(link_flag));
                    if (proc != nullptr) {
                        void* target =
                            checkIronPileDynamicCast(proc, 0x10485cd8u, 0x10485cdcu, 0x100a4f6cu)
                                ? proc
                                : nullptr;
                        botw::abi::call<void>(0x031f9dc0u, link.ptr(), target);
                    }
                    if (lock != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock);
                }
                botw::abi::call<void>(0x030e0984u, link.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
            }
            botw::abi::call<void>(0x03126cb0u, part_mgr, name_buf.ptr());
        }
    }

    botw::abi::call<void>(kParamPackDtor, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
}

bool SiteBossSwordCreateIronPile::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x0294ba8cu) != 0u)
        return true;

    void* actor = detail::ptrOf(mActor);
    if (!checkIronPileDynamicCast(actor, 0x10487aa4u, 0x10487aa0u, 0x100a4fbcu))
        return true;

    botw::GuestLocal<IronPileParamsBuf> params_buf{};
    params_buf->mHead = 0u;
    params_buf->mVtable = detail::globalPtr<const void>(0x100a4f7cu);
    void* pack = &params_buf->mPack[0];
    botw::abi::call<void>(0x031f9818u, pack);

    {
        botw::GuestLocal<sead::SafeString> val_str(detail::globalPtr<const char>(0x100a5014u));
        botw::GuestLocal<sead::SafeString> key_str(detail::globalPtr<const char>(0x100a5040u));
        const void* cstr = nullptr;
        const u32 sz = checkedIronPileStringSize(val_str.ptr(), cstr);
        botw::abi::call<void>(0x031f9870u, pack, cstr, key_str.ptr(), sz, 5u);
    }
    addIronPileBoolParam(pack, 0x100a504cu, 0u);
    addIronPileBoolParam(pack, 0x100a5080u, 0u);
    addIronPileBoolParam(pack, 0x100a5090u, 1u);
    addIronPileIntParam(pack, 0x100a501cu, static_cast<s32>(*detail::ptrOf(mAttackPower_s)));

    s32 mult = botw::abi::call<s32>(0x02485dd8u);
    const s32 boss_type = detail::readField<s32>(actor, 0xedc);
    if (!detail::readBool(*detail::ptrOf(mIsRemainBoss_s)) &&
        static_cast<u32>(boss_type - 4) < 4u) {
        mult = 3;
    }
    if (static_cast<u32>(boss_type - 8) < 4u)
        mult = 4;
    const s32 add_power = mult * static_cast<s32>(*detail::ptrOf(mAddAttackPower_s));

    addIronPileIntParam(pack, 0x100a509cu,
                        static_cast<s32>(*detail::ptrOf(mAttackPowerForPlayer_s)));
    addIronPileIntParam(pack, 0x100a5028u, static_cast<s32>(*detail::ptrOf(mAtMinDamage_s)));
    addIronPileIntParam(pack, 0x100a5034u, add_power);
    {
        botw::GuestLocal<sead::SafeString> key_str(detail::globalPtr<const char>(0x100a505cu));
        const void* cstr = nullptr;
        const u32 sz = checkedIronPileStringSize(&mThunderActorName_s, cstr);
        botw::abi::call<void>(0x031f9870u, pack, cstr, key_str.ptr(), sz, 5u);
    }

    for (s32 i = 0; i < static_cast<s32>(*detail::ptrOf(mCreateNum_s)) + 1; ++i) {
        botw::GuestLocal<IronPileNameBuf> name_buf{};
        botw::abi::call<void>(0x023ded4cu, name_buf.ptr(), detail::globalPtr(0x100a50b4u), i);
        botw::abi::call<void>(0x03126af4u, detail::fieldPtr(actor, 0xbf0), name_buf.ptr(), heap);
        void* mgr = detail::readGlobalPtr(0x1047c2b8u);
        void* sub_mgr = detail::readPtr(detail::readGlobalPtr(0x10463f6cu), 0x10);
        if (void* created = botw::abi::call<void*>(0x037b5cb8u, mgr, detail::globalPtr(0x100a5068u),
                                                   sub_mgr, params_buf.ptr(), 1u, 0u);
            created != nullptr) {
            botw::abi::call<void>(0x0379a7a8u, created);
            botw::abi::call<void>(0x03126e5cu, detail::fieldPtr(actor, 0xbf0), name_buf.ptr(),
                                  created);
        }
    }
    return true;
}

void SiteBossSwordCreateIronPile::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 f0 = detail::readGlobal<f32>(0x100a5004u);
    const f32 f31 = detail::readGlobal<f32>(0x100a50c0u);
    const f32 wait = static_cast<f32>(*detail::ptrOf(mCreateWaitTime_s));
    detail::writeField<f32>(this, 0xbc, f31);
    detail::writeField<f32>(this, 0xac, wait);
    detail::writeField<u8>(this, 0x6c, 0u);
    detail::writeField<f32>(this, 0xa8, wait);
    detail::writeField<u8>(this, 0x6d, 0u);
    detail::writeField<u32>(this, 0x70, 0u);
    detail::writeField<f32>(this, 0xb4, f0);
    detail::writeField<s32>(this, 0x74, -1);
    detail::writeField<f32>(this, 0xb8, f0);
    detail::writeField<f32>(this, 0xb0, f31);

    void* actor = detail::ptrOf(mActor);
    if (!checkIronPileDynamicCast(actor, 0x104867bcu, 0x104867b8u, 0x100a4facu))
        return;

    for (s32 i = 0; i < static_cast<s32>(*detail::ptrOf(mCreateNum_s)) + 1; ++i) {
        botw::GuestLocal<IronPileNameBuf> name_buf{};
        botw::abi::call<void>(0x023ded4cu, name_buf.ptr(), detail::globalPtr(0x100a50c4u), i);
        void* ref_check =
            botw::abi::call<void*>(0x031271f0u, detail::fieldPtr(actor, 0xbf0), name_buf.ptr());
        if (botw::abi::call<u32>(0x0378da88u, ref_check) == 0u)
            continue;

        botw::GuestLocal<IronPileProcLink> link{};
        link->mFlag0 = 0u;
        link->mWord4 = 0u;
        link->mFlag8 = 0u;
        void* ref =
            botw::abi::call<void*>(0x031271f0u, detail::fieldPtr(actor, 0xbf0), name_buf.ptr());
        if (detail::readField<s32>(ref, 4) == -1) {
            botw::abi::call<void>(0x031f9dc0u, link.ptr(), nullptr);
        } else {
            void* lock = botw::abi::call<void*>(0x0378d87cu, detail::readPtr(ref, 0));
            void* proc = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(ref, 0),
                                                detail::readField<s32>(ref, 4),
                                                detail::readField<u8>(ref, 8));
            if (proc != nullptr) {
                void* target = checkIronPileDynamicCast(proc, 0x10485cd8u, 0x10485cdcu, 0x100a4f6cu)
                                   ? proc
                                   : nullptr;
                botw::abi::call<void>(0x031f9dc0u, link.ptr(), target);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        }

        if (botw::abi::call<u32>(0x030e742cu, link.ptr()) != 0u) {
            detail::writeField<s32>(this, 0x74, i);
            botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
        } else {
            botw::GuestLocal<be<u32>> msg_type(0x08000004u);
            void* handle = botw::abi::call<void*>(0x030e0414u, link.ptr());
            botw::abi::call<void>(0x03799f3cu, actor, handle, msg_type.ptr(), 0u, 1u);
            botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
        }
    }

    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    if (detail::readField<u8>(detail::readPtr(&mWaitAS_s, 0), 0) != nul) {
        detail::vcallAt<void>(&mWaitAS_s, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, detail::readPtr(&mWaitAS_s, 0), 0u, 0u, 0u, f31);
    }
    detail::writeField<u8>(this, 0x6e, 0u);
}

void SiteBossSwordCreateIronPile::calc_() {
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr) {
        setFailed();
        return;
    }

    const f32 neg_one = detail::readGlobal<f32>(0x100a50c0u);
    if (detail::readBool(*detail::ptrOf(mIsGuard_s))) {
        void* ai = botw::abi::call<void*>(0x02b62bc8u, detail::ptrOf(mActor));
        if (ai != nullptr && detail::vcallAt<s32>(ai, 0x1c, 0x44) == 12) {
            botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x100a5110u), 2u, 0u);
            botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100a5120u), 0u, 0u, 0u,
                                  neg_one);
        }
    }

    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    if (detail::readField<u8>(this, 0x6e) != 0u &&
        botw::abi::call<s32>(0x03794838u, this, 0u, 0u) != 0) {
        if (detail::readField<u8>(this, 0x6c) == 0u) {
            if (detail::readField<u8>(detail::readPtr(&mWaitAS_s, 0), 0) != nul) {
                mWaitAS_s.callAssureTermination();
                botw::abi::call<void>(0x037946f0u, this, detail::readPtr(&mWaitAS_s, 0), 0u, 0u, 0u,
                                      neg_one);
            }
        } else {
            if (detail::readField<u8>(detail::readPtr(&mCreatePileAS_s, 0), 0) != nul) {
                mCreatePileAS_s.callAssureTermination();
                botw::abi::call<void>(0x037946f0u, this, detail::readPtr(&mCreatePileAS_s, 0), 0u,
                                      0u, 0u, neg_one);
            }
        }
        detail::writeField<u8>(this, 0x6e, 0u);
    }

    botw::abi::call<void>(0x0344ae90u, body, detail::globalPtr(0x10549dd0u));

    if (detail::readBool(*detail::ptrOf(mIsRotate_s))) {
        botw::GuestLocal<sead::Vector3f> ey{};
        detail::writeField<u32>(ey.ptr(), 0x0, detail::readGlobal<u32>(0x10549de8u));
        detail::writeField<u32>(ey.ptr(), 0x4, detail::readGlobal<u32>(0x10549decu));
        detail::writeField<u32>(ey.ptr(), 0x8, detail::readGlobal<u32>(0x10549df0u));

        botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x84), detail::ptrOf(mActor));

        void* actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> dir{};
        dir->x = static_cast<f32>(mTargetPos_d->x) - detail::readField<f32>(actor, 0x204);
        dir->y = static_cast<f32>(mTargetPos_d->y) - detail::readField<f32>(actor, 0x214);
        dir->z = static_cast<f32>(mTargetPos_d->z) - detail::readField<f32>(actor, 0x224);

        const f32 len_sq =
            std::fmaf(static_cast<f32>(dir->z), static_cast<f32>(dir->z),
                      std::fmaf(static_cast<f32>(dir->x), static_cast<f32>(dir->x),
                                static_cast<f32>(dir->y) * static_cast<f32>(dir->y)));
        const f32 eps = detail::readGlobal<f32>(0x100a5004u);
        if (len_sq > eps) {
            const f32 inv = detail::invSqrt(len_sq);
            dir->x = static_cast<f32>(dir->x) * inv;
            dir->y = static_cast<f32>(dir->y) * inv;
            dir->z = static_cast<f32>(dir->z) * inv;
        }

        botw::abi::call<void>(0x037cfcc4u, dir.ptr(), dir.ptr(), ey.ptr());
        botw::abi::call<void>(0x02b7fe28u, detail::fieldPtr(this, 0x84), dir.ptr(), ey.ptr(), 1u,
                              detail::readGlobal<f32>(0x100a5104u),
                              detail::readGlobal<f32>(0x100a5108u), eps);
        botw::abi::call<void>(0x02b81480u, detail::fieldPtr(this, 0x84), body);
    }

    const f32 zero = detail::readGlobal<f32>(0x100a510cu);
    if (detail::readField<u8>(this, 0x6c) != 0u) {
        if (detail::readField<u32>(this, 0x70) >= static_cast<u32>(*detail::ptrOf(mCreateNum_s))) {
            setFinished();
            return;
        }
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0xb4));
        if (detail::readField<f32>(this, 0xb4) > zero)
            return;

        botw::abi::call<void>(0x023dd6e0u, this, detail::readField<u32>(this, 0x70));
        const u32 next_idx = detail::readField<u32>(this, 0x70) + 1u;
        detail::writeField<u32>(this, 0x70, next_idx);
        if (next_idx < static_cast<u32>(*detail::ptrOf(mCreateNum_s))) {
            const u32 interval_bits =
                detail::readField<u32>(detail::ptrOf(mIgnitionInterval_s), 0x0);
            detail::writeField<f32>(this, 0xbc, neg_one);
            detail::writeField<u32>(this, 0xb8, interval_bits);
            detail::writeField<u32>(this, 0xb4, interval_bits);
        }
        return;
    }

    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0xa8));
    void* actor = detail::ptrOf(mActor);
    if (!checkIronPileDynamicCast(actor, 0x104867bcu, 0x104867b8u, 0x100a4facu))
        return;

    for (s32 i = 0; i < static_cast<s32>(*detail::ptrOf(mCreateNum_s)); ++i) {
        if (i == detail::readField<s32>(this, 0x74))
            continue;
        botw::GuestLocal<IronPileNameBuf> name_buf{};
        botw::abi::call<void>(0x023ded4cu, name_buf.ptr(), detail::globalPtr(0x100a512cu), i);
        void* part_mgr = detail::fieldPtr(actor, 0xbf0);
        void* ref_check = botw::abi::call<void*>(0x031271f0u, part_mgr, name_buf.ptr());
        if (botw::abi::call<u32>(0x0378da88u, ref_check) == 0u)
            continue;

        botw::GuestLocal<IronPileProcLink> link{};
        link->mFlag0 = 0u;
        link->mWord4 = 0u;
        link->mFlag8 = 0u;
        void* ref = botw::abi::call<void*>(0x031271f0u, part_mgr, name_buf.ptr());
        const s32 proc_id = detail::readField<s32>(ref, 4);
        if (proc_id == -1) {
            botw::abi::call<void>(0x031f9dc0u, link.ptr(), nullptr);
        } else {
            void* link_obj = detail::readPtr(ref, 0);
            void* lock = botw::abi::call<void*>(0x0378d87cu, link_obj);
            const u8 link_flag = detail::readField<u8>(ref, 8);
            void* proc =
                botw::abi::call<void*>(0x0378d8dcu, link_obj, proc_id, static_cast<u32>(link_flag));
            if (proc != nullptr) {
                void* target = checkIronPileDynamicCast(proc, 0x10485cd8u, 0x10485cdcu, 0x100a4f6cu)
                                   ? proc
                                   : nullptr;
                botw::abi::call<void>(0x031f9dc0u, link.ptr(), target);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        }

        const s32 active = botw::abi::call<s32>(0x030e0f04u, link.ptr());
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
        if (active == 0)
            return;
    }

    if (detail::readField<f32>(this, 0xa8) > zero)
        return;

    detail::writeField<u8>(this, 0x6c, 1u);
    if (detail::readField<u8>(detail::readPtr(&mCreatePileAS_s, 0), 0) != nul) {
        mCreatePileAS_s.callAssureTermination();
        botw::abi::call<void>(0x037946f0u, this, detail::readPtr(&mCreatePileAS_s, 0), 0u, 0u, 0u,
                              neg_one);
    }
    const u32 interval_bits = detail::readField<u32>(detail::ptrOf(mIgnitionInterval_s), 0x0);
    detail::writeField<f32>(this, 0xbc, neg_one);
    detail::writeField<u32>(this, 0xb4, interval_bits);
    detail::writeField<u32>(this, 0xb8, interval_bits);
    detail::writeField<u32>(this, 0x70, 0u);
    detail::writeField<u32>(this, 0x78, detail::readField<u32>(detail::ptrOf(mTargetPos_d), 0x0));
    detail::writeField<u32>(this, 0x7c, detail::readField<u32>(detail::ptrOf(mTargetPos_d), 0x4));
    detail::writeField<u32>(this, 0x80, detail::readField<u32>(detail::ptrOf(mTargetPos_d), 0x8));
    botw::abi::call<void>(0x023dd6e0u, this, 0u);
    detail::writeField<s32>(this, 0x70, detail::readField<s32>(this, 0x70) + 1);
}

bool SiteBossSwordCreateIronPile::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7e4u, 0x1048a7e0u, 0x100a4ef4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a4ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a4ed4u>>(type);
}

void SiteBossSwordCreateIronPile::leave_() {}

void SiteBossSwordCreateIronPile::loadParams_() {
    getStaticParam(&mCreateNum_s, "CreateNum");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAttackPowerForPlayer_s, "AttackPowerForPlayer");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mAppearPosDist_s, "AppearPosDist");
    getStaticParam(&mAppearPosHeight_s, "AppearPosHeight");
    getStaticParam(&mCreateWaitTime_s, "CreateWaitTime");
    getStaticParam(&mIgnitionInterval_s, "IgnitionInterval");
    getStaticParam(&mPileScale_s, "PileScale");
    getStaticParam(&mNotCreateRange_s, "NotCreateRange");
    getStaticParam(&mIsRotate_s, "IsRotate");
    getStaticParam(&mIsGuard_s, "IsGuard");
    getStaticParam(&mIsChasePlayer_s, "IsChasePlayer");
    getStaticParam(&mIsRemainBoss_s, "IsRemainBoss");
    getStaticParam(&mWaitAS_s, "WaitAS");
    getStaticParam(&mCreatePileAS_s, "CreatePileAS");
    getStaticParam(&mThunderActorName_s, "ThunderActorName");
    getStaticParam(&mNotCreatePosBase_s, "NotCreatePosBase");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x023dcdc0, &SiteBossSwordCreateIronPile::destroy);
BOTW_EXPORT(0x023dcfe0, &SiteBossSwordCreateIronPile::init_);
BOTW_EXPORT(0x023dd420, &SiteBossSwordCreateIronPile::enter_);
BOTW_EXPORT(0x023de0d4, &SiteBossSwordCreateIronPile::calc_);
BOTW_EXPORT(0x023df314, &SiteBossSwordCreateIronPile::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023de75c, &SiteBossSwordCreateIronPile::leave_);
BOTW_EXPORT(0x023de760, &SiteBossSwordCreateIronPile::loadParams_);

} // namespace uking::action
