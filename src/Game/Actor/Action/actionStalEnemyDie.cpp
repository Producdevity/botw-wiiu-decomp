// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStalEnemyDie.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct StalEnemyDieFixedToken64 {
    gptr<char> stringTop{};
    be<u32> vtable{};
    be<s32> bufferSize{};
    char buf[64]{};
};

struct StalEnemyDieRawSafeString {
    be<u32> cstr{};
    be<u32> vtbl{};
};

s32 calcStalEnemyDieSafeStringLen(const char* s, u8 nul) {
    s32 len = 0;
    while (static_cast<u8>(s[len]) != nul) {
        ++len;
        if (len > 0x80000)
            return 0;
    }
    return len;
}

} // namespace

StalEnemyDie* StalEnemyDie::construct(StalEnemyDie* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<StalEnemyDie*>(detail::allocObject(0x54u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100a85a8u);
    for (s32 off = 0x10; off < 0x20; off += 4)
        detail::writeField<u32>(self, off, 0u);
    for (s32 off = 0x20; off < 0x40; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    detail::writeField<u8>(self, 0x40, 0u);
    const u32 init_val = detail::readGlobal<u32>(0x100a84f8u);
    detail::writeField<u32>(self, 0x44, init_val);
    detail::writeField<u32>(self, 0x48, init_val);
    detail::writeField<u32>(self, 0x4c, init_val);
    detail::writeField<u8>(self, 0x50, 0u);
    return self;
}

bool StalEnemyDie::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a910u, 0x1048a914u, 0x100a8460u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a8450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a8440u>>(type);
}

bool StalEnemyDie::init_(sead::Heap* heap) { return true; }

void StalEnemyDie::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mForceDropWeapon_s, "ForceDropWeapon");
    getStaticParam(&mPreDieASName_s, "PreDieASName");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mPosBaseRagdollName_s, "PosBaseRagdollName");
    getStaticParam(&mEnableConstraintName_s, "EnableConstraintName");
}

void StalEnemyDie::enter_(ksys::act::ai::InlineParamPack* params) {
    void* ptr_1 = detail::readPtr(this, 0x20);
    detail::writeField<u8>(this, 0x50, static_cast<u8>(1u));
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) != static_cast<u32>(gval_2)) {
        detail::vcallAt<void>(&mPreDieASName_s, 0x4, 0x1c, params, val_3);
        u32 val_4 = detail::readField<u32>(this, 0x20);
        botw::abi::call<void>(0x037946f0u, this, val_4, 0u, 0u, 0u, -1.0f);
        u32 res_6 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x2bc);
        if (res_6 == 0) {
            botw::abi::call<void>(0x02b5ecd4u, detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));
            return;
        }
        detail::writeField<u32>(detail::globalPtr(res_6), 0x0, static_cast<u32>(0u));
        botw::abi::call<void>(0x02b5ecd4u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));
        return;
    } else {
        botw::abi::call<void>(0x023f2b80u, this);
        u32 res_8 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x2bc);
        if (res_8 == 0) {
            botw::abi::call<void>(0x02b5ecd4u, detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));
            return;
        }
        detail::writeField<u32>(detail::globalPtr(res_8), 0x0, static_cast<u32>(0u));
        botw::abi::call<void>(0x02b5ecd4u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));
        return;
    }
}

void StalEnemyDie::calc_() {
    if (detail::readField<u8>(this, 0x50) != 0u) {
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) == 0u) {
            void* actor = detail::ptrOf(mActor);
            botw::GuestLocal<sead::Vector3f> vel{};
            botw::abi::call<void>(0x02b6659cu, vel.ptr(), actor);
            const f32 scale = detail::readGlobal<f32>(0x100a851cu);
            botw::GuestLocal<sead::Vector3f> scaled_vel{};
            scaled_vel->x = static_cast<f32>(vel->x) * scale;
            scaled_vel->y = static_cast<f32>(vel->y) * scale;
            scaled_vel->z = static_cast<f32>(vel->z) * scale;
            botw::abi::call<void>(0x02b74230u, actor, scaled_vel.ptr(),
                                  detail::readField<f32>(detail::ptrOf(mPosReduceRatio_s), 0));
            botw::abi::call<void>(0x02b746c0u, actor,
                                  detail::readField<f32>(detail::ptrOf(mAngReduceRatio_s), 0));
        } else {
            botw::abi::call<void>(0x023f2b80u, this);
        }
        if (detail::readField<u8>(this, 0x50) != 0u)
            return;
    }

    void* actor = detail::ptrOf(mActor);
    void* ragdoll_ctrl = detail::readPtr(actor, 0x3a0);
    void* ragdoll = ragdoll_ctrl ? detail::readPtr(ragdoll_ctrl, 0x58) : nullptr;
    void* body = botw::abi::call<void*>(0x037966a8u, actor);
    if (!body || !ragdoll) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x44));
    const f32 c_thresh = detail::readGlobal<f32>(0x100a8504u);
    if (!(detail::readField<f32>(this, 0x44) > c_thresh) ||
        botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
        if (detail::readField<u8>(detail::ptrOf(mForceDropWeapon_s), 0) != 0u)
            botw::abi::call<void>(0x02b5ed54u, actor, detail::globalPtr(0x10549dd0u));
        detail::vcallAt<void>(actor, 0xe8, 0x1b4, 0u);
        detail::setFinished(this);
        return;
    }

    if (detail::readField<u8>(this, 0x40) == 0u) {
        if (botw::abi::call<u32>(0x0380f978u, ragdoll) == 0u &&
            ((detail::readField<u32>(ragdoll, 0x64) >> 3) & 1u) != 0u) {
            detail::writeField<u8>(this, 0x40, 1u);
            botw::GuestLocal<be<u32>> mode(3u);
            botw::abi::call<void>(0x0344a898u, body, mode.ptr());

            const s32 num_parts = botw::abi::call<s32>(0x0381264cu, ragdoll);
            for (s32 i = 0; i < num_parts; ++i)
                botw::abi::call<void>(0x0381261cu, ragdoll, i, 0u);

            const f32 vel_scale = detail::readGlobal<f32>(0x100a8500u);
            botw::GuestLocal<sead::Vector3f> vel_a{};
            vel_a->x = detail::readField<f32>(actor, 0x25c) * vel_scale;
            vel_a->y = detail::readField<f32>(actor, 0x260) * vel_scale;
            vel_a->z = detail::readField<f32>(actor, 0x264) * vel_scale;

            botw::GuestLocal<sead::Vector3f> vel_b{};
            vel_b->x = detail::readField<f32>(actor, 0x268) * vel_scale;
            vel_b->y = detail::readField<f32>(actor, 0x26c) * vel_scale;
            vel_b->z = detail::readField<f32>(actor, 0x270) * vel_scale;

            const s32 count = detail::readField<s32>(ragdoll, 0x14);
            void* parts_buf = detail::readPtr(ragdoll, 0x18);
            void* part0 = detail::readPtr(parts_buf, 0x0);
            botw::abi::call<void>(0x03489868u, part0, vel_b.ptr(), c_thresh);

            const f32 vel_a_mul = detail::readGlobal<f32>(0x100a8508u);
            vel_a->x = static_cast<f32>(vel_a->x) * vel_a_mul;
            vel_a->y = static_cast<f32>(vel_a->y) * vel_a_mul;
            vel_a->z = static_cast<f32>(vel_a->z) * vel_a_mul;

            for (s32 i = 0; i < count; ++i) {
                const u32 buf_size = detail::readField<u32>(ragdoll, 0x14);
                void* buf_base = detail::readPtr(ragdoll, 0x18);
                void* slot = (static_cast<u32>(i) < buf_size) ? detail::addOffset(buf_base, i * 4)
                                                              : buf_base;
                botw::abi::call<void>(0x03489708u, detail::readPtr(slot, 0x0), vel_a.ptr(),
                                      c_thresh);
            }

            const u8 nul = detail::readGlobal<u8>(0x10263a00u);
            const char* constraint_cstr = mEnableConstraintName_s.cstr();
            if (constraint_cstr && static_cast<u8>(*constraint_cstr) != nul) {
                botw::GuestLocal<StalEnemyDieRawSafeString> src{};
                src->cstr = detail::readField<u32>(this, 0x38);
                src->vtbl = 0x10263910u;

                botw::GuestLocal<StalEnemyDieFixedToken64> token{};
                token->stringTop = token->buf;
                token->vtable = 0x10263950u;
                token->bufferSize = 64;
                botw::abi::call<void>(0x030b0fbcu, token.ptr());
                token->buf[0] = static_cast<char>(nul);
                token->vtable = 0x100a84a0u;

                botw::GuestLocal<StalEnemyDieRawSafeString> delim{};
                delim->cstr = 0x100a8520u;
                delim->vtbl = 0x10263910u;

                const void* src_ptr = src.ptr();
                detail::vcallAt<void>(src_ptr, 0x4, 0x1c);
                const s32 end_pos =
                    calcStalEnemyDieSafeStringLen(detail::readPtr<const char>(src.ptr(), 0), nul) +
                    1;
                s32 cur_pos = 0;

                while (cur_pos != end_pos) {
                    detail::vcallAt<void>(src_ptr, 0x4, 0x1c);
                    const char* s = detail::readPtr<const char>(src_ptr, 0);
                    const s32 cur_len = calcStalEnemyDieSafeStringLen(s, nul);
                    if (cur_pos >= 0 && cur_pos <= cur_len) {
                        detail::vcallAt<void>(token.ptr(), 0x4, 0x1c);
                        char* out = detail::readPtr<char>(token.ptr(), 0);
                        const s32 max_chars = static_cast<s32>(token->bufferSize) - 1;
                        s32 out_len = 0;
                        s32 next_pos = cur_pos + 1;
                        bool truncated = false;
                        while (true) {
                            if (out_len > max_chars) {
                                truncated = true;
                                break;
                            }
                            const char ch = s[cur_pos];
                            if (static_cast<u8>(ch) == nul)
                                break;
                            detail::vcallAt<void>(delim.ptr(), 0x4, 0x1c);
                            const char* d = detail::readPtr<const char>(delim.ptr(), 0);
                            bool is_delim = false;
                            for (u32 k = 0; k <= 0x80000u; ++k) {
                                if (static_cast<u8>(d[k]) == nul)
                                    break;
                                if (d[k] == ch) {
                                    is_delim = true;
                                    break;
                                }
                            }
                            if (is_delim)
                                break;
                            out[out_len] = ch;
                            ++out_len;
                            ++next_pos;
                            ++cur_pos;
                        }
                        if (!truncated) {
                            out[out_len] = static_cast<char>(nul);
                            cur_pos = next_pos;
                        }
                    }

                    const u8* tok_cstr = detail::readPtr<const u8>(token.ptr(), 0);
                    if (*tok_cstr != nul) {
                        const s32 idx = botw::abi::call<s32>(0x038124f4u, ragdoll, token.ptr());
                        if (idx >= 0)
                            botw::abi::call<void>(0x0381261cu, ragdoll, idx, 1u);
                    }
                }
            }

            const s32 state_idx =
                static_cast<s32>(static_cast<s8>(detail::readField<u8>(ragdoll_ctrl, 0x9a)));
            botw::abi::call<void>(0x034c3c64u, ragdoll_ctrl, state_idx,
                                  detail::readGlobal<f32>(0x100a8518u));
        }

        if (detail::readField<u8>(this, 0x40) == 0u)
            return;
    }

    void* part = botw::abi::call<void*>(0x03812978u, ragdoll, &mPosBaseRagdollName_s);
    if (part != nullptr) {
        botw::GuestLocal<detail::LocalStorage<0x30u>> mtx{};
        botw::abi::call<void>(0x03488a84u, mtx.ptr(), part);
        botw::abi::call<void>(0x0344b07cu, body, mtx.ptr());
    }
}

BOTW_EXPORT(0x023f29d8, &StalEnemyDie::construct);
BOTW_EXPORT(0x023f2e58, &StalEnemyDie::enter_);
BOTW_EXPORT(0x023f2f38, &StalEnemyDie::calc_);
BOTW_EXPORT(0x023f3a7c, &StalEnemyDie::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023f2b24, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f2b78, &StalEnemyDie::init_);
BOTW_EXPORT(0x023f3684, &StalEnemyDie::loadParams_);

} // namespace uking::action
