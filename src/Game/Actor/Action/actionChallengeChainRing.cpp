// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChallengeChainRing.h"

#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct ScopedActorLink {
    be<u8> flag0;
    u8 pad0[3];
    be<u32> actor_ptr;
    be<u8> flag8;
    u8 pad1[3];
};

struct SafeStringArg {
    be<u32> top;
    be<u32> vtable;
};

struct ChainRingRawVec3 {
    be<u32> x;
    be<u32> y;
    be<u32> z;
};

void setChallengeNodeKey(ChallengeChainRing* self, u32 id, u32 str_addr) {
    botw::GuestLocal<be<u32>> key_id;
    *key_id = id;
    botw::abi::call<void>(0x02068120u, self, &*key_id, detail::globalPtr(str_addr));
}

} // namespace

ChallengeChainRing* ChallengeChainRing::construct(ChallengeChainRing* self, const InitArg& arg) {
    if (self == nullptr) {
        self = botw::abi::call<ChallengeChainRing*>(0x0308e578u, 0x890u);
        if (self == nullptr)
            return nullptr;
    }

    botw::abi::call<void>(0x020678f4u, self, &arg);
    detail::writeField<u32>(self, 0x0c, 0x1000b870u);
    detail::writeField<u32>(self, 0x7d4, 0u);
    detail::writeField<u32>(self, 0x7d8, 0u);

    for (s32 off = 0x7dc; off < 0x7fc; off += 4)
        detail::writeField<u32>(self, off, 0u);

    for (s32 i = 0; i < 3; ++i) {
        const u32 v = detail::readGlobal<u32>(0x10549dd0u + static_cast<u32>(i) * 4u);
        detail::writeField<u32>(self, 0x7fc + i * 4, v);
        detail::writeField<u32>(self, 0x808 + i * 4, v);
    }

    for (s32 i = 0; i < 12; ++i) {
        const u32 v = detail::readGlobal<u32>(0x10549864u + static_cast<u32>(i) * 4u);
        detail::writeField<u32>(self, 0x814 + i * 4, v);
    }

    detail::writeField<u32>(self, 0x844, 0u);
    for (s32 off = 0x848; off <= 0x860; off += 4)
        detail::writeField<f32>(self, off, 0.0f);
    detail::writeField<f32>(self, 0x864, 45.0f);

    detail::writeField<u8>(self, 0x868, 0u);
    detail::writeField<u8>(self, 0x869, 1u);
    detail::writeField<u8>(self, 0x86a, 0u);
    detail::writeField<u8>(self, 0x86b, 0u);
    detail::writeField<u8>(self, 0x86c, 0u);
    detail::writeField<u8>(self, 0x86d, 0u);
    detail::writeField<u8>(self, 0x86e, 0u);
    detail::writeField<u8>(self, 0x86f, 0u);
    detail::writeField<u8>(self, 0x870, 0u);
    detail::writeField<u32>(self, 0x874, 0u);

    detail::writeField<f32>(self, 0x884, 0.0f);
    detail::writeField<f32>(self, 0x888, 0.0f);
    detail::writeField<f32>(self, 0x88c, 0.0f);

    return self;
}

void ChallengeChainRing::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02067bd8u, this, params);

    void* actor = detail::ptrOf(mActor);
    detail::writeField<f32>(this, 0x7fc, detail::readField<f32>(actor, 0x204));
    detail::writeField<f32>(this, 0x800, detail::readField<f32>(actor, 0x214));
    detail::writeField<f32>(this, 0x804, detail::readField<f32>(actor, 0x224));
    detail::writeField<f32>(this, 0x84c,
                            detail::readField<f32>(detail::ptrOf(mChainRingOrbitSpeed_m), 0x0));
    botw::abi::call<void>(0x03c6fe5cu, detail::fieldPtr(actor, 0x1f8),
                          detail::fieldPtr(this, 0x814));

    botw::GuestLocal<ScopedActorLink> link;
    link->flag0 = 0u;
    link->actor_ptr = 0u;
    link->flag8 = 0u;

    botw::GuestLocal<SafeStringArg> key_name;
    key_name->top = 0x1000b77cu;
    key_name->vtable = 0x10263910u;
    botw::abi::call<void>(0x0339a314u, &*link, detail::ptrOf(mActor), &*key_name);
    if (static_cast<u32>(link->actor_ptr) == 0u) {
        botw::GuestLocal<SafeStringArg> last_name;
        last_name->top = 0x1000b728u;
        last_name->vtable = 0x10263910u;
        botw::abi::call<void>(0x0339a314u, &*link, detail::ptrOf(mActor), &*last_name);
    }
    if (static_cast<u32>(link->actor_ptr) != 0u) {
        void* mtx = botw::abi::call<void*>(0x030e3a9cu, &*link);
        botw::abi::call<void>(0x03c6fe5cu, mtx, detail::fieldPtr(this, 0x814));
        void* scale = botw::abi::call<void*>(0x030e85ccu, &*link);
        detail::writeField<f32>(this, 0x808, detail::readField<f32>(scale, 0x0));
        detail::writeField<f32>(this, 0x80c, detail::readField<f32>(scale, 0x4));
        detail::writeField<f32>(this, 0x810, detail::readField<f32>(scale, 0x8));
    }

    if (botw::abi::call<u32>(0x0339a0e0u, detail::ptrOf(mActor)) == 0u) {
        detail::writeField<u8>(this, 0x86d, 1u);
        setChallengeNodeKey(this, 11u, 0x1000b744u);
        setChallengeNodeKey(this, 12u, 0x1000b6f8u);
        setChallengeNodeKey(this, 13u, 0x1000b794u);
        setChallengeNodeKey(this, 14u, 0x1000b710u);
        setChallengeNodeKey(this, 15u, 0x1000b7b0u);
        setChallengeNodeKey(this, 16u, 0x1000b758u);
    }

    botw::abi::call<void>(0x02068608u, this, detail::readField<u8>(this, 0x86c) != 0u ? 1u : 0u);

    if (detail::readField<u8>(this, 0x86d) == 0u) {
        void* rail = botw::abi::call<void*>(0x033aa78cu, detail::ptrOf(mActor), 0u);
        if (rail != nullptr) {
            detail::writeField<f32>(
                this, 0x858, detail::readField<f32>(detail::ptrOf(mChainRingOrbitSpeed_m), 0x0));
            for (s32 i = 0; i < botw::abi::call<s32>(0x0314dae8u, rail) - 1; ++i) {
                botw::GuestLocal<sead::Vector3f> p0;
                botw::GuestLocal<sead::Vector3f> p1;
                botw::GuestLocal<sead::Vector3f> diff;
                botw::abi::call<void>(0x0314e300u, &*p0, rail, static_cast<f32>(i));
                botw::abi::call<void>(0x0314e300u, &*p1, rail, static_cast<f32>(i + 1));
                diff->x = static_cast<f32>(p0->x) - static_cast<f32>(p1->x);
                diff->y = static_cast<f32>(p0->y) - static_cast<f32>(p1->y);
                diff->z = static_cast<f32>(p0->z) - static_cast<f32>(p1->z);
                const f32 seg_len = botw::abi::call<f32>(0x03c6fcf0u, &*diff);
                detail::writeField<f32>(this, 0x850, detail::readField<f32>(this, 0x850) + seg_len);
            }
            detail::writeField<f32>(this, 0x854, detail::readField<f32>(this, 0x850));

            void* rail_rider = detail::readPtr(this, 0x874);
            if (rail != detail::readPtr(rail_rider, 0x1c)) {
                void* a = detail::ptrOf(mActor);
                botw::GuestLocal<sead::Vector3f> actor_pos;
                actor_pos->x = detail::readField<f32>(a, 0x204);
                actor_pos->y = detail::readField<f32>(a, 0x214);
                actor_pos->z = detail::readField<f32>(a, 0x224);
                const f32 rail_pos =
                    botw::abi::call<f32>(0x033ab4f0u, rail, &*actor_pos, 0u, 0.1f, -0.0f);
                botw::abi::call<void>(0x0206d72cu, this, rail, 1u, rail_pos);
                botw::GuestLocal<sead::Vector3f> tmp_pos;
                if (botw::abi::call<u32>(0x0206d9c8u, this, rail, &*tmp_pos,
                                         detail::fieldPtr(this, 0x878), rail_pos) == 0u) {
                    detail::setFailed(this);
                    botw::abi::call<void>(0x031f9d70u, &*link, 2u);
                    return;
                }
                botw::abi::call<void>(0x033a613cu, detail::readPtr(this, 0x874), rail, rail_pos);
                botw::abi::call<void>(0x033a6174u, detail::readPtr(this, 0x874), 1u);
            }

            detail::writeField<f32>(this, 0x884, -1.0f);
            detail::writeField<f32>(this, 0x888, -1.0f);
            detail::writeField<f32>(this, 0x88c, -1.0f);

            void* a = detail::ptrOf(mActor);
            const f32 fx = detail::readField<f32>(a, 0x200);
            const f32 fy = detail::readField<f32>(a, 0x210);
            const f32 fz = detail::readField<f32>(a, 0x220);
            detail::writeField<f32>(this, 0x878, fx);
            detail::writeField<f32>(this, 0x87c, fy);
            detail::writeField<f32>(this, 0x880, fz);
            const f32 len_sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
            if (len_sq > 0.0f) {
                const f32 inv = detail::rsqrtFast(len_sq);
                detail::writeField<f32>(this, 0x878, fx * inv);
                detail::writeField<f32>(this, 0x87c, fy * inv);
                detail::writeField<f32>(this, 0x880, fz * inv);
            }
            detail::vcallAt<void>(this, 0x0c, 0x10c);
        }
    }

    botw::abi::call<void>(0x031f9d70u, &*link, 2u);
}

void ChallengeChainRing::calc_() {
    botw::abi::call<void>(0x0206803cu, this);

    const f32 zero = detail::readGlobal<f32>(0x1000b658u);
    if (detail::readField<u8>(this, 0x86c) != 0u && detail::readField<f32>(this, 0x864) > zero) {
        botw::abi::call<void>(0x02068608u, this, 0u);
        void* const world_mgr = detail::readGlobalPtr(0x1047c258u);
        const u32 core_id = botw::abi::call<u32>(0x020077c4u);
        const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
        const s32 offset = 0xd8 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
        const f32 dt = detail::readField<f32>(detail::readPtr(world_mgr, offset), 0);
        const f32 scale = detail::readGlobal<f32>(0x1000b80cu);
        const f32 cur = detail::readField<f32>(this, 0x864);
        detail::writeField<f32>(this, 0x864, -std::fmaf(dt, scale, -cur));
        return;
    }

    botw::abi::call<void>(0x0206e368u, this);
    if (botw::abi::call<s32>(0x0339a0d8u, detail::ptrOf(mActor)) == 0 &&
        botw::abi::call<s32>(0x0339a270u, detail::ptrOf(mActor)) == 0 &&
        botw::abi::call<s32>(0x0339a0d0u, detail::ptrOf(mActor)) == 0 &&
        botw::abi::call<s32>(0x0339a268u, detail::ptrOf(mActor)) == 0) {
        detail::writeField<u8>(this, 0x2a8, 0u);
        botw::abi::call<void>(0x0206855cu, this);
        botw::abi::call<void>(0x0206e558u, this);
        detail::writeField<u32>(this, 0x844, 0u);
    }

    if (detail::readField<u8>(this, 0x86b) != 0u)
        botw::abi::call<void>(0x0206e610u, this);

    if (botw::abi::call<s32>(0x0339a268u, detail::ptrOf(mActor)) != 0 &&
        detail::readField<u8>(this, 0x86c) != 0u && detail::readField<u8>(this, 0x86a) == 0u) {
        detail::writeField<u8>(this, 0x86a, 1u);
        botw::abi::call<void>(0x0206e8a0u, this);
    }

    if (botw::abi::call<s32>(0x0339a0d8u, detail::ptrOf(mActor)) != 0)
        botw::abi::call<void>(0x0339a0c4u, detail::ptrOf(mActor));

    if (detail::readField<u8>(this, 0x869) != 0u) {
        void* const world_mgr = detail::readGlobalPtr(0x1047c258u);
        const u32 core_id = botw::abi::call<u32>(0x020077c4u);
        const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
        const s32 offset = 0xd8 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
        const f32 dt = detail::readField<f32>(detail::readPtr(world_mgr, offset), 0);
        const f32 next = detail::readField<f32>(this, 0x860) + dt;
        detail::writeField<f32>(this, 0x860, next);
        if (next > detail::readGlobal<f32>(0x1000b810u)) {
            detail::writeField<f32>(this, 0x860, zero);
            detail::writeField<u8>(this, 0x869, 0u);
        }
    }

    u32 cur_val = 0u;
    u32 saved_val = 0u;
    bool have_vals = false;

    if (botw::abi::call<s32>(0x0339a0d0u, detail::ptrOf(mActor)) != 0) {
        botw::abi::call<void>(0x0339a25cu, detail::ptrOf(mActor));
        botw::abi::call<void>(0x0339a080u, detail::ptrOf(mActor));
        if (detail::readField<u8>(this, 0x86c) != 0u && detail::readField<u8>(this, 0x86a) == 0u) {
            detail::writeField<u8>(this, 0x869, 1u);
            botw::abi::call<void>(0x0206e8a0u, this);
            cur_val = botw::abi::call<u32>(0x02e175d4u, 0u);
            saved_val = detail::readField<u32>(this, 0x844);
            have_vals = true;
        }
    } else if (detail::readField<u8>(this, 0x2a8) == 0u) {
        if ((botw::abi::call<s32>(0x0339a268u, detail::ptrOf(mActor)) == 0 &&
             detail::readField<u8>(this, 0x86c) == 0u) ||
            detail::readField<u8>(this, 0x868) != 0u || detail::readField<u8>(this, 0x869) != 0u) {
            botw::abi::call<void>(0x02068608u, this, 0u);
        } else {
            if (botw::abi::call<s32>(0x02069a8cu, this) == 0) {
                detail::writeField<u32>(this, 0x844, botw::abi::call<u32>(0x02e175d4u, 0u));
                botw::abi::call<void>(0x02068608u, this, 1u);
            }
            if (botw::abi::call<s32>(0x020698c4u, this) != 0 &&
                detail::readField<u8>(this, 0x2a9) == 0u) {
                botw::abi::call<void>(0x0339a250u, detail::ptrOf(mActor));
                botw::abi::call<void>(0x02068608u, this, 0u);
                detail::writeField<u8>(this, 0x2a8, 1u);
                botw::abi::call<void>(0x02068408u, this);
                botw::abi::call<void>(0x020683a0u, this);

                if (detail::readField<u8>(this, 0x86d) == 0u &&
                    detail::readField<u8>(this, 0x86b) == 0u) {
                    detail::writeField<u8>(this, 0x86b, 1u);
                    botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor),
                                          detail::globalPtr(0x1000b818u), 2u,
                                          detail::fieldPtr(this, 0x7ec));
                    void* const actor = detail::ptrOf(mActor);
                    botw::GuestLocal<ChainRingRawVec3> pos;
                    pos->x = detail::readField<u32>(actor, 0x204);
                    pos->y = detail::readField<u32>(actor, 0x214);
                    pos->z = detail::readField<u32>(actor, 0x224);
                    botw::abi::call<void>(0x0383f3d8u, detail::fieldPtr(this, 0x7ec), pos.ptr());
                }

                if (detail::readField<u8>(this, 0x86c) == 0u) {
                    botw::abi::call<void>(0x020684a4u, this);
                    cur_val = botw::abi::call<u32>(0x02e175d4u, 0u);
                    saved_val = detail::readField<u32>(this, 0x844);
                    have_vals = true;
                } else if (detail::readField<u8>(this, 0x86d) == 0u) {
                    botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor),
                                          detail::globalPtr(0x1000b82cu), 2u,
                                          detail::fieldPtr(this, 0x7dc));
                    void* const actor = detail::ptrOf(mActor);
                    botw::GuestLocal<ChainRingRawVec3> pos;
                    pos->x = detail::readField<u32>(actor, 0x204);
                    pos->y = detail::readField<u32>(actor, 0x214);
                    pos->z = detail::readField<u32>(actor, 0x224);
                    botw::abi::call<void>(0x0383f3d8u, detail::fieldPtr(this, 0x7dc), pos.ptr());

                    const u32 count = botw::abi::call<u32>(0x02e175d4u, 0u);
                    const f32 count_f = static_cast<f32>(static_cast<f64>(static_cast<s32>(count)));
                    if (!(count_f < detail::readGlobal<f32>(0x1000b814u)))
                        botw::abi::call<void>(0x02e17624u, 0u, 0u);
                    botw::abi::call<void>(0x02e175e4u, 1u, 0u);
                    cur_val = botw::abi::call<u32>(0x02e175d4u, 0u);
                    saved_val = detail::readField<u32>(this, 0x844);
                    have_vals = true;
                }
            } else if (detail::readField<u8>(this, 0x86c) == 0u &&
                       detail::vcallAt<s32>(this, 0x0c, 0x104) != 0) {
                botw::abi::call<void>(0x0339a080u, detail::ptrOf(mActor));
                detail::writeField<u8>(this, 0x2a8, 1u);
                const u32 cur_0 = botw::abi::call<u32>(0x02e175d4u, 0u);
                if (detail::readField<u32>(this, 0x844) == cur_0) {
                    botw::abi::call<void>(0x02e17624u, 0u, 0u);
                    cur_val = botw::abi::call<u32>(0x02e175d4u, 0u);
                    saved_val = detail::readField<u32>(this, 0x844);
                    have_vals = true;
                }
            }
        }
    }

    if (!have_vals) {
        cur_val = botw::abi::call<u32>(0x02e175d4u, 0u);
        saved_val = detail::readField<u32>(this, 0x844);
    }

    if (saved_val != 0u) {
        if (detail::readField<u8>(this, 0x86c) == 0u) {
            if (cur_val == 0u || saved_val < cur_val)
                botw::abi::call<void>(0x020685f4u, this);
        } else if (cur_val == 0u) {
            detail::writeField<u8>(this, 0x86e, 0u);
        }
    }

    botw::abi::call<void>(0x02068c34u, this);
    botw::abi::call<void>(0x02069488u, this);
}

void ChallengeChainRing::loadParams_() {
    botw::abi::call<void>(0x020680acu, this); // uking::action::AppearFollowChallenge::loadParams_
    getMapUnitParam(&mChainRingOrbitSpeed_m, "ChainRingOrbitSpeed");
    getMapUnitParam(&mIsFirstNode_m, "IsFirstNode");
}

bool ChallengeChainRing::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e08u, 0x10486e04u, 0x1000b6ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d58u, 0x10486d54u, 0x1000b6bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000b6acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000b69cu>>(type);
}

void ChallengeChainRing::leave_() { botw::abi::tail_call<void>(0x020680a8u, this); }

bool ChallengeChainRing::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x02067bb8u, this);
    if (res_1 == 0) {
        return false;
    }
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsFirstNode_m), 0x0);
    detail::writeField<u8>(this, 0x86c, static_cast<u8>(val_2));
    void* obj_3 = botw::abi::call<void*>(0x0308e5a0u, 0x48u, heap, 4u);
    if (obj_3 == nullptr) {
        detail::writePtr(this, 0x874, obj_3);
        botw::abi::call<void>(0x02e17634u, nullptr);
        return true;
    }
    u32 res_4 = botw::abi::call<u32>(0x033a5e34u, obj_3);
    detail::writeField<u32>(this, 0x874, static_cast<u32>(res_4));
    botw::abi::call<void>(0x02e17634u, nullptr);
    return true;
}

BOTW_EXPORT(0x0206d464, &ChallengeChainRing::construct);
BOTW_EXPORT(0x0206d690, &ChallengeChainRing::init_);
BOTW_EXPORT(0x0206decc, &ChallengeChainRing::enter_);
BOTW_EXPORT(0x0206e8a8, &ChallengeChainRing::calc_);
BOTW_EXPORT(0x0206ee50, &ChallengeChainRing::leave_);
BOTW_EXPORT(0x0206ee54, &ChallengeChainRing::loadParams_);

BOTW_EXPORT(0x0206d63c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02067b38u>);
BOTW_EXPORT(0x0206f544, &ChallengeChainRing::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
