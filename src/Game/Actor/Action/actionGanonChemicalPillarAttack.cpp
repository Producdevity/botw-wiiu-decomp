// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonChemicalPillarAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct GanonPillarParamsBuf {
    be<u32> mHead{};
    u8 mPack[0xc4]{};
    gptr<const void> mVtable{};
};
BOTW_CHECK_SIZE(GanonPillarParamsBuf, 0xcc);

struct GanonPillarProcLink {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    be<u32> mWord4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(GanonPillarProcLink, 0x0c);

struct GanonPillarNameBuf {
    char mData[0x50]{};
};

[[maybe_unused]] bool checkGanonDynamicCast(const void* obj, u32 guard_addr, u32 type_addr,
                                            u32 parent_addr) {
    if (detail::readGlobal<u32>(guard_addr) == 0u) {
        detail::writeGlobal<u32>(guard_addr, 1u);
        detail::writeGlobal<u32>(type_addr, parent_addr);
    }
    if (obj == nullptr)
        return false;
    return detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(type_addr)) != 0u;
}

[[maybe_unused]] u32 checkedSafeStringSize(void* str_obj, const void*& out_cstr) {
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

[[maybe_unused]] void addPillarBoolParam(void* pack, u32 key_addr, u8 value) {
    botw::GuestLocal<sead::SafeString> key(detail::globalPtr<const char>(key_addr));
    botw::GuestLocal<be<u8>> val(value);
    botw::abi::call<void>(0x031f9870u, pack, val.ptr(), key.ptr(), 1u, 3u);
}

[[maybe_unused]] void addPillarIntParam(void* pack, u32 key_addr, s32 value) {
    botw::GuestLocal<sead::SafeString> key(detail::globalPtr<const char>(key_addr));
    botw::GuestLocal<be<s32>> val(value);
    botw::abi::call<void>(0x031f9870u, pack, val.ptr(), key.ptr(), 4u, 0u);
}

} // namespace

void GanonChemicalPillarAttack::destroy(GanonChemicalPillarAttack* self, u32 flags) {
    if (!self)
        return;

    detail::writeField<u32>(self, 0x0c, 0x1005fc94u);
    void* actor = detail::ptrOf(self->mActor);
    if (checkGanonDynamicCast(actor, 0x104867bcu, 0x104867b8u, 0x1005fa44u) && actor != nullptr &&
        detail::ptrOf(self->mPillarNum_s) != nullptr) {
        void* part_mgr = detail::fieldPtr(actor, 0xbf0);
        for (s32 i = 0; i < static_cast<s32>(*detail::ptrOf(self->mPillarNum_s)) + 1; ++i) {
            botw::GuestLocal<GanonPillarNameBuf> name_buf{};
            botw::abi::call<void>(0x02242708u, name_buf.ptr(),
                                  botw::global_ptr_at<u8, 0x1005fa90u>(), i);
            void* ref_check = botw::abi::call<void*>(0x031271f0u, part_mgr, name_buf.ptr());
            if (botw::abi::call<u32>(0x0378da88u, ref_check) != 0u) {
                botw::GuestLocal<GanonPillarProcLink> proc_link{};
                proc_link->mFlag0 = 0u;
                proc_link->mWord4 = 0u;
                proc_link->mFlag8 = 0u;
                void* ref = botw::abi::call<void*>(0x031271f0u, part_mgr, name_buf.ptr());
                const s32 proc_id = detail::readField<s32>(ref, 4);
                if (proc_id == -1) {
                    botw::abi::call<void>(0x031f9dc0u, proc_link.ptr(), nullptr);
                } else {
                    void* link_obj = detail::readPtr(ref, 0);
                    void* lock = botw::abi::call<void*>(0x0378d87cu, link_obj);
                    void* proc =
                        botw::abi::call<void*>(0x0378d8dcu, link_obj, proc_id,
                                               static_cast<u32>(detail::readField<u8>(ref, 8)));
                    if (proc != nullptr) {
                        void* target =
                            checkGanonDynamicCast(proc, 0x10485cd8u, 0x10485cdcu, 0x1005f9f4u)
                                ? proc
                                : nullptr;
                        botw::abi::call<void>(0x031f9dc0u, proc_link.ptr(), target);
                    }
                    if (lock != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock);
                }
                botw::abi::call<void>(0x030e0984u, proc_link.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, proc_link.ptr(), 2u);
            }
            botw::abi::call<void>(0x03126cb0u, part_mgr, name_buf.ptr());
        }
    }

    botw::abi::call<void>(ksys::act::ai::ActionBase::kParamPackDtor, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

bool GanonChemicalPillarAttack::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x0294ba8cu) != 0u)
        return true;

    void* actor = detail::ptrOf(mActor);
    if (!checkGanonDynamicCast(actor, 0x104867bcu, 0x104867b8u, 0x1005fa44u))
        return true;

    botw::GuestLocal<GanonPillarParamsBuf> params_buf{};
    params_buf->mHead = 0u;
    params_buf->mVtable = detail::globalPtr<const void>(0x1005fa14u);
    void* pack = &params_buf->mPack[0];
    botw::abi::call<void>(0x031f9818u, pack);

    {
        botw::GuestLocal<sead::SafeString> val_str(detail::globalPtr<const char>(0x1005fa9cu));
        botw::GuestLocal<sead::SafeString> key_str(detail::globalPtr<const char>(0x1005fac8u));
        const void* cstr = nullptr;
        const u32 sz = checkedSafeStringSize(val_str.ptr(), cstr);
        botw::abi::call<void>(0x031f9870u, pack, cstr, key_str.ptr(), sz, 5u);
    }
    addPillarBoolParam(pack, 0x1005fad4u, 0u);
    addPillarBoolParam(pack, 0x1005fb00u, 0u);
    addPillarBoolParam(pack, 0x1005fb10u, 1u);
    addPillarIntParam(pack, 0x1005faa4u, static_cast<s32>(*detail::ptrOf(mAttackPower_s)));
    addPillarIntParam(pack, 0x1005fb1cu, static_cast<s32>(*detail::ptrOf(mAttackPowerForPlayer_s)));
    addPillarIntParam(pack, 0x1005fab0u, static_cast<s32>(*detail::ptrOf(mAtMinPower_s)));
    addPillarIntParam(pack, 0x1005fabcu, 0);
    {
        botw::GuestLocal<sead::SafeString> key_str(detail::globalPtr<const char>(0x1005fae4u));
        const void* cstr = nullptr;
        const u32 sz = checkedSafeStringSize(&mCreateActorName_s, cstr);
        botw::abi::call<void>(0x031f9870u, pack, cstr, key_str.ptr(), sz, 5u);
    }

    for (s32 i = 0; i < static_cast<s32>(*detail::ptrOf(mPillarNum_s)) + 1; ++i) {
        botw::GuestLocal<GanonPillarNameBuf> name_buf{};
        botw::abi::call<void>(0x02242708u, name_buf.ptr(), detail::globalPtr(0x1005fb34u), i);
        botw::abi::call<void>(0x03126af4u, detail::fieldPtr(actor, 0xbf0), name_buf.ptr(), heap);
        void* mgr = detail::readGlobalPtr(0x1047c2b8u);
        void* sub_mgr = detail::readPtr(detail::readGlobalPtr(0x10463f6cu), 0x10);
        if (void* created = botw::abi::call<void*>(0x037b5cb8u, mgr, detail::globalPtr(0x1005faf0u),
                                                   sub_mgr, params_buf.ptr(), 1u, 0u);
            created != nullptr) {
            botw::abi::call<void>(0x0379a7a8u, created);
            botw::abi::call<void>(0x03126e5cu, detail::fieldPtr(actor, 0xbf0), name_buf.ptr(),
                                  created);
        }
    }
    return true;
}

void GanonChemicalPillarAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 f30 = detail::readGlobal<f32>(0x1005fa8cu);
    const f32 f31 = detail::readGlobal<f32>(0x1005fb40u);
    detail::writeField<f32>(this, 0x8c, f30);
    detail::writeField<s32>(this, 0x6c, -1);
    detail::writeField<f32>(this, 0x90, f31);
    detail::writeField<u8>(this, 0x5c, 1u);
    detail::writeField<u32>(this, 0x60, 0u);
    detail::writeField<f32>(this, 0x88, f30);
    detail::writeField<u8>(this, 0x5e, 0u);
    detail::writeField<u8>(this, 0x5d, 1u);

    void* actor = detail::ptrOf(mActor);
    if (!checkGanonDynamicCast(actor, 0x104867bcu, 0x104867b8u, 0x1005fa44u))
        return;

    for (s32 i = 0; i < static_cast<s32>(*detail::ptrOf(mPillarNum_s)) + 1; ++i) {
        botw::GuestLocal<GanonPillarNameBuf> name_buf{};
        botw::abi::call<void>(0x02242708u, name_buf.ptr(), detail::globalPtr(0x1005fb48u), i);
        void* ref_check =
            botw::abi::call<void*>(0x031271f0u, detail::fieldPtr(actor, 0xbf0), name_buf.ptr());
        if (botw::abi::call<u32>(0x0378da88u, ref_check) == 0u)
            continue;

        botw::GuestLocal<GanonPillarProcLink> link{};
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
                void* target = checkGanonDynamicCast(proc, 0x10485cd8u, 0x10485cdcu, 0x1005f9f4u)
                                   ? proc
                                   : nullptr;
                botw::abi::call<void>(0x031f9dc0u, link.ptr(), target);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        }

        if (botw::abi::call<u32>(0x030e742cu, link.ptr()) != 0u) {
            detail::writeField<s32>(this, 0x6c, i);
            botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
        } else {
            botw::GuestLocal<be<u32>> msg_type(0x08000004u);
            void* handle = botw::abi::call<void*>(0x030e0414u, link.ptr());
            botw::abi::call<void>(0x03799f3cu, actor, handle, msg_type.ptr(), 0u, 1u);
            botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
        }
    }

    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    if (detail::readField<u8>(detail::readPtr(&mCreatePileASName_s, 0), 0) != nul) {
        detail::vcallAt<void>(&mCreatePileASName_s, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, detail::readPtr(&mCreatePileASName_s, 0), 0u, 0u,
                              0u, f31);
    } else if (detail::readField<u8>(detail::readPtr(&mWaitASName_s, 0), 0) != nul) {
        detail::vcallAt<void>(&mWaitASName_s, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, detail::readPtr(&mWaitASName_s, 0), 0u, 0u, 0u,
                              f31);
    }

    const auto* target_pos = detail::ptrOf(mTargetPos_d);
    detail::writeField<f32>(this, 0x7c, static_cast<f32>(target_pos->x));
    detail::writeField<f32>(this, 0x80, static_cast<f32>(target_pos->y));
    detail::writeField<f32>(this, 0x84, static_cast<f32>(target_pos->z));
    detail::writeField<u32>(this, 0x64, 0u);
    detail::writeField<s32>(this, 0x70, -1);
    detail::writeField<f32>(this, 0x78, detail::readGlobal<f32>(0x1005fb44u));
    mFlags.setDirect(static_cast<u8>(mFlags.getDirect() | 4u));
    detail::writeField<f32>(this, 0x74, f30);
    const s32 base_num = static_cast<s32>(*detail::ptrOf(mPillarNum_s));
    const s32 extra = (detail::readField<s32>(this, 0x6c) != -1) ? 1 : 0;
    detail::writeField<s32>(this, 0x68, base_num + extra);
}

bool GanonChemicalPillarAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f98u, 0x10488f9cu, 0x1005fa04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005f9e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005f96cu>>(type);
}

void GanonChemicalPillarAttack::loadParams_() {
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAtMinPower_s, "AtMinPower");
    getStaticParam(&mAttackPowerForPlayer_s, "AttackPowerForPlayer");
    getStaticParam(&mPillarNum_s, "PillarNum");
    getStaticParam(&mPillarInterval_s, "PillarInterval");
    getStaticParam(&mPillarOffset_s, "PillarOffset");
    getStaticParam(&mAppearPosDist_s, "AppearPosDist");
    getStaticParam(&mAppearPosHeight_s, "AppearPosHeight");
    getStaticParam(&mIgnitionInterval_s, "IgnitionInterval");
    getStaticParam(&mPileScale_s, "PileScale");
    getStaticParam(&mCreateActorName_s, "CreateActorName");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mWaitASName_s, "WaitASName");
    getStaticParam(&mCreatePileASName_s, "CreatePileASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void GanonChemicalPillarAttack::leave_() {
    botw::abi::tail_call<void>(0x0294c588u, detail::ptrOf(mActor));
}

void GanonChemicalPillarAttack::calc_() {
    if (detail::readField<u8>(this, 0x5c) != 0u) {
        detail::writeField<u8>(this, 0x5c, 0u);
        return;
    }

    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!body) {
        setFailed();
        return;
    }

    void* zero_vec = detail::globalPtr(0x10549dd0u);
    botw::abi::call<void>(0x0344ae90u, body, zero_vec);
    botw::abi::call<void>(0x0344afc8u, body, zero_vec);
    botw::abi::call<void>(0x0294c4d4u, detail::ptrOf(mActor), detail::ptrOf(mTargetPos_d), 1u, 1u);

    const f32 one = detail::readGlobal<f32>(0x1005fb40u);
    u32 ret_47 = 0u;
    bool checked_47 = false;
    if (detail::readField<u8>(this, 0x5d) != 0u) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x88));
        if (!(detail::readField<f32>(this, 0x88) > detail::readGlobal<f32>(0x1005fba4u))) {
            botw::abi::call<void>(0x022411d0u, this, detail::readField<s32>(this, 0x60));
            s32 idx = detail::readField<s32>(this, 0x60) + 1;
            detail::writeField<s32>(this, 0x60, idx);
            s32 num = static_cast<s32>(*detail::ptrOf(mPillarNum_s));
            if (idx < num / 2) {
                mASName_s.callAssureTermination();
                botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), 1u, 0u, 0u, one);
                idx = detail::readField<s32>(this, 0x60);
                num = static_cast<s32>(*detail::ptrOf(mPillarNum_s));
            }
            if (idx >= num) {
                detail::writeField<u8>(this, 0x5d, 0u);
            } else {
                const u32 interval_bits =
                    detail::readField<u32>(detail::ptrOf(mIgnitionInterval_s), 0);
                detail::writeField<u32>(this, 0x88, interval_bits);
                detail::writeField<u32>(this, 0x8c, interval_bits);
                detail::writeField<f32>(this, 0x90, one);
                ret_47 =
                    botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 0x47u, 0u, 0u, 0u);
                checked_47 = true;
            }
        }
    }
    if (!checked_47)
        ret_47 = botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 0x47u, 0u, 0u, 0u);

    if (ret_47 != 0u) {
        const s32 interval = static_cast<s32>(*detail::ptrOf(mPillarInterval_s));
        detail::writeField<u8>(this, 0x5e, 1u);
        detail::writeField<f32>(this, 0x74, static_cast<f32>(interval));
        return;
    }

    if (detail::readField<u8>(this, 0x5e) == 0u)
        return;

    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
        mWaitASName_s.callAssureTermination();
        botw::abi::call<void>(0x037946f0u, this, mWaitASName_s.cstr(), 0u, 0u, 0u, one);
    }

    const f32 prev_t = detail::readField<f32>(this, 0x74);
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x74), one);
    const f32 cur_t = detail::readField<f32>(this, 0x74);
    const f32 eps = detail::readGlobal<f32>(0x1005fa8cu);
    if (cur_t > eps)
        return;

    if (prev_t > eps) {
        const f32 step_dt = detail::readGlobal<f32>(0x1005fba8u);
        const u32 finish_time_bits = detail::readGlobal<u32>(0x1005fb44u);
        for (s32 i = 0; i < detail::readGlobal<s32>(0x10463074u); ++i) {
            botw::abi::call<void>(0x02240f58u, this);
            if (botw::abi::call<u32>(0x022419ecu, this, detail::readField<s32>(this, 0x64)) == 0u) {
                botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x78), step_dt);
                if (detail::readField<f32>(this, 0x78) < eps)
                    setFinished();
            } else {
                const s32 next_ign = detail::readField<s32>(this, 0x64) + 1;
                detail::writeField<s32>(this, 0x64, next_ign);
                detail::writeField<u32>(this, 0x78, finish_time_bits);
                if (next_ign >= detail::readField<s32>(this, 0x68)) {
                    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x78), one);
                    if (botw::abi::call<u32>(0x02241ac0u, this) != 0u ||
                        detail::readField<f32>(this, 0x78) < eps) {
                        setFinished();
                    }
                    return;
                }
            }
        }
        if (detail::readField<s32>(this, 0x64) < detail::readField<s32>(this, 0x68)) {
            const s32 interval = static_cast<s32>(*detail::ptrOf(mPillarInterval_s));
            detail::writeField<f32>(this, 0x74, static_cast<f32>(interval));
            return;
        }
    } else if (detail::readField<s32>(this, 0x64) < detail::readField<s32>(this, 0x68)) {
        return;
    }

    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x78), one);
    if (botw::abi::call<u32>(0x02241ac0u, this) != 0u || detail::readField<f32>(this, 0x78) < eps)
        setFinished();
}

BOTW_EXPORT(0x022405e4, &GanonChemicalPillarAttack::destroy);
BOTW_EXPORT(0x02240804, &GanonChemicalPillarAttack::init_);
BOTW_EXPORT(0x02240bec, &GanonChemicalPillarAttack::enter_);
BOTW_EXPORT(0x02241cb0, &GanonChemicalPillarAttack::calc_);
BOTW_EXPORT(0x022421b4, &GanonChemicalPillarAttack::leave_);
BOTW_EXPORT(0x02242cd0, &GanonChemicalPillarAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022421bc, &GanonChemicalPillarAttack::loadParams_);

} // namespace uking::action
