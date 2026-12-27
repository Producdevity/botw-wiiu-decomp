// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerElectric.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct ElectricEffectNode {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mGen{};
    gptr<void> mEmitter{};
    gptr<const be<u32>> mIndexPtr{};
};
BOTW_CHECK_OFFSET(ElectricEffectNode, mGen, 0x0c);
BOTW_CHECK_OFFSET(ElectricEffectNode, mEmitter, 0x10);
BOTW_CHECK_OFFSET(ElectricEffectNode, mIndexPtr, 0x14);

struct ElectricSubObjView {
    BOTW_PAD(0x00, 0x1a1);
    be<u8> mFlag1a1{};
};
BOTW_CHECK_OFFSET(ElectricSubObjView, mFlag1a1, 0x1a1);

struct ElectricPlayerView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mSub388{};
    BOTW_PAD(0x38c, 0x08);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x844 - 0x398);
    be<u32> mFlags844{};
    BOTW_PAD(0x848, 0x1700 - 0x848);
    be<u32> mField1700{};
    BOTW_PAD(0x1704, 0x1d6c - 0x1704);
    gptr<void> mEffectHandle{};
    be<u32> mEffectGen{};
    BOTW_PAD(0x1d74, 0x1e7c - 0x1d74);
    u8 mSub1e7c[0x10]{};
};
BOTW_CHECK_OFFSET(ElectricPlayerView, mSub388, 0x388);
BOTW_CHECK_OFFSET(ElectricPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(ElectricPlayerView, mFlags844, 0x844);
BOTW_CHECK_OFFSET(ElectricPlayerView, mField1700, 0x1700);
BOTW_CHECK_OFFSET(ElectricPlayerView, mEffectHandle, 0x1d6c);
BOTW_CHECK_OFFSET(ElectricPlayerView, mSub1e7c, 0x1e7c);

struct ElectricPair {
    be<u32> mWord0{};
    be<u32> mWord4{};
};
BOTW_CHECK_SIZE(ElectricPair, 0x08);

struct ElectricActorRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(ElectricActorRef, 0x0c);

void resolveElectricActorLink2388(void* actor, ElectricActorRef* out_ref) {
    out_ref->mFlag0 = 0u;
    out_ref->mActor = nullptr;
    out_ref->mFlag8 = 0u;

    const s32 idx = detail::readField<s32>(actor, 0x238c);
    if (idx == -1) {
        botw::abi::call<void>(0x031f9dc0u, out_ref, static_cast<void*>(nullptr));
        return;
    }

    void* mgr = detail::readPtr(actor, 0x2388);
    const u8 flag = detail::readField<u8>(actor, 0x2390);
    void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
    void* obj = botw::abi::call<void*>(0x0378d8dcu, mgr, idx, static_cast<u32>(flag));
    if (obj != nullptr) {
        const auto* type =
            sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101cdf54u>::get();
        if (!detail::vcallAt<bool>(obj, 0xe8, 0x0c, type))
            obj = nullptr;
        botw::abi::call<void>(0x031f9dc0u, out_ref, obj);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);
}

} // namespace

void PlayerElectric::enter_(ksys::act::ai::InlineParamPack* params) {
    void* actor = detail::ptrOf(mActor);
    const bool has_512 = (detail::readField<u32>(actor, 0x854) & 0x200u) != 0u;
    const u32 bit20 = (detail::readField<u32>(actor, 0x8dc) >> 20) & 1u;
    const u32 bit23 = (detail::readField<u32>(actor, 0x8e0) >> 23) & 1u;
    const u32 res644 = detail::vcallAt<u32>(actor, 0xe8, 0x644);
    const bool needs_jump = (res644 | bit20) != 0u;

    PlayerAction::enter_(params);

    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x80000000u);
    if (has_512) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 4u);
    }
    if (bit23 != 0u) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x00800000u);
    }

    botw::GuestLocal<ElectricActorRef> actor_ref{};
    resolveElectricActorLink2388(detail::ptrOf(mActor), actor_ref.ptr());
    if (detail::ptrOf(actor_ref->mActor) != nullptr &&
        botw::abi::call<u32>(0x030e0f04u, actor_ref.ptr()) == 0u) {
        botw::GuestLocal<be<u32>> msg_type{0x08000036u};
        void* transceiver = botw::abi::call<void*>(0x030e0414u, actor_ref.ptr());
        botw::abi::call<void>(0x030e9a28u, this, transceiver, msg_type.ptr(), nullptr);
    }

    if (botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor)) == 0u) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x100u);
        if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c) != 0u) {
            botw::abi::call<void>(0x0330556cu, detail::fieldPtr(detail::ptrOf(mActor), 0x1f74));
            if (void* comp = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
                comp != nullptr) {
                const f32 scale = detail::readGlobal<f32>(0x101ce1b8u);
                botw::GuestLocal<sead::Vector3f> vel{};
                vel->x = detail::readField<f32>(detail::ptrOf(mActor), 0x25c) * scale;
                vel->y = detail::readField<f32>(detail::ptrOf(mActor), 0x260) * scale;
                vel->z = detail::readField<f32>(detail::ptrOf(mActor), 0x264) * scale;
                botw::abi::call<void>(0x0344ae90u, comp, vel.ptr());
            }
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x850, detail::readField<u32>(actor, 0x850) | 8u);
            botw::abi::call<void>(0x03713120u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x42u,
                                  0x1bu, 0u, 0u);
        }
    }

    const u32 res63c = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x63c);
    const f32 blend_f = detail::readGlobal<f32>(0x101ce1bcu);
    if (res63c != 0u) {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101ce1e4u),
                              1u, blend_f);
        botw::abi::call<void>(0x02d4b14cu, detail::ptrOf(mActor), detail::globalPtr(0x101ce1d8u),
                              0u, blend_f);
        if (void* comp = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            comp != nullptr) {
            botw::abi::call<void>(0x0344a830u, comp,
                                  detail::readField<u32>(detail::ptrOf(mActor), 0x1704));
        }
        void* sub388 = detail::readPtr(detail::ptrOf(mActor), 0x388);
        void* target = detail::vcallAt<void*>(sub388, 0x04, 0x44);
        detail::vcallAt<void>(target, 0x00, 0x54, 0u, 1u);
        botw::abi::call<void>(0x02d4b72cu, detail::ptrOf(mActor), blend_f);
    } else if (needs_jump) {
        if (void* comp = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            comp != nullptr) {
            if (bit20 != 0u) {
                botw::GuestLocal<sead::Vector3f> pos{};
                actor = detail::ptrOf(mActor);
                detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(actor, 0x1238));
                pos->y =
                    detail::readField<f32>(actor, 0x123c) - detail::readGlobal<f32>(0x101ce1c0u);
                detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(actor, 0x1240));
                botw::abi::call<void>(0x0344b8e4u, comp, pos.ptr());
            }
            botw::abi::call<void>(0x0344a830u, comp,
                                  detail::readField<u32>(detail::ptrOf(mActor), 0x1704));
        }
        botw::abi::call<void>(0x02d8f680u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101ce1c8u),
                              0u, blend_f);
        botw::abi::call<void>(0x02d4b72cu, detail::ptrOf(mActor), blend_f);
    } else {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101ce1d8u),
                              1u, blend_f);
        botw::abi::call<void>(0x02d4b72cu, detail::ptrOf(mActor), blend_f);
    }

    if (needs_jump) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u8>(actor, 0x12a8, 1u);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x844, detail::readField<u32>(actor, 0x844) | 0x00100000u);
        const u32 jump_speed_bits = detail::readField<u32>(detail::ptrOf(mJumpSpeedF_s), 0);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x1ae4, jump_speed_bits);
        detail::writeField<u32>(actor, 0x1ae8, jump_speed_bits);
        if (void* comp = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            comp != nullptr) {
            botw::abi::call<void>(0x0344a3e8u, comp, 1u);
            botw::abi::call<void>(0x0344e840u, comp, static_cast<f32>(*mJumpHeight_s));
        }
    } else {
        actor = detail::ptrOf(mActor);
        detail::writeField<u8>(actor, 0x12a8, 0u);
        const u32 zero_bits = detail::readGlobal<u32>(0x101ce1c4u);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x1ae8, zero_bits);
        detail::writeField<u32>(actor, 0x1ae4, zero_bits);
    }

    const u64 eff_handle =
        botw::abi::call<u64>(0x031abb78u, detail::ptrOf(mActor), detail::globalPtr(0x101ce1d0u));
    detail::writeField<u64>(detail::ptrOf(mActor), 0x1d6c, eff_handle);
    botw::abi::call<void>(0x02d8e9e0u, detail::ptrOf(mActor));

    void* obj = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
    const auto* sub_type =
        sead::RuntimeTypeInfo::TypeNode<0x10490214u, 0x10490518u, 0x101cdfa4u>::get();
    if (obj != nullptr && detail::vcallAt<u32>(obj, 0x1c, 0x0c, sub_type) != 0u) {
        reinterpret_cast<ElectricSubObjView*>(obj)->mFlag1a1 = 1u;
    }

    actor = detail::ptrOf(mActor);
    if ((detail::readField<u8>(actor, 0x1e7e) & 0x08u) != 0u &&
        (detail::readField<u32>(actor, 0x8e0) & 0x0100u) == 0u) {
        if (detail::vcallAt<u32>(actor, 0xe8, 0x63c) == 0u && !needs_jump)
            setFailed();
    }

    botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
}

bool PlayerElectric::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fef0u, 0x10490f94u, 0x101cdf94u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cdf84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cdf44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cdf34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cdf24u>>(type);
}

void PlayerElectric::loadParams_() {
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
}

void PlayerElectric::calc_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a8);
    if (val_1 == 0) {
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        u32 res_2 = botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor));
        if (res_2 == 0) {
            botw::abi::call<void>(0x02ddfcbcu, detail::ptrOf(mActor));
            return;
        }
        u16 val_3 = detail::readField<u16>(detail::ptrOf(mActor), 0x1e7c);
        if ((val_3 & 0x10u) != 0u) {
            return;
        }
        detail::setFinished(this);
        return;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
        if (res_4 == 0) {
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            u32 res_5 = botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor));
            if (res_5 == 0) {
                botw::abi::call<void>(0x02ddfcbcu, detail::ptrOf(mActor));
                return;
            }
            u16 val_6 = detail::readField<u16>(detail::ptrOf(mActor), 0x1e7c);
            if ((val_6 & 0x10u) != 0u) {
                return;
            }
            detail::setFinished(this);
            return;
        } else {
            detail::vcallAt<void>(detail::fieldPtr(detail::ptrOf(mActor), 0x1e7c), 0xc, 0x6c, 4u);
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            u32 res_7 = botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor));
            if (res_7 == 0) {
                botw::abi::call<void>(0x02ddfcbcu, detail::ptrOf(mActor));
                return;
            }
            u16 val_8 = detail::readField<u16>(detail::ptrOf(mActor), 0x1e7c);
            if ((val_8 & 0x10u) != 0u) {
                return;
            }
            detail::setFinished(this);
            return;
        }
    }
}

void PlayerElectric::leave_() {
    auto* player = reinterpret_cast<ElectricPlayerView*>(detail::ptrOf(mActor));
    player->mFlags844 = static_cast<u32>(player->mFlags844) & ~0x00100000u;

    if (botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor)) != 0u) {
        player = reinterpret_cast<ElectricPlayerView*>(detail::ptrOf(mActor));
        detail::vcallAt<void>(player->mSub1e7c, 0x0c, 0x6c, 4u);
    }

    if (botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor)) != 0u) {
        botw::abi::call<void>(0x02d8e920u, detail::ptrOf(mActor));
        player = reinterpret_cast<ElectricPlayerView*>(detail::ptrOf(mActor));
        auto* eff = reinterpret_cast<ElectricEffectNode*>(detail::ptrOf(player->mEffectHandle));
        if (eff != nullptr && static_cast<u32>(eff->mGen) == static_cast<u32>(player->mEffectGen)) {
            void* emitter = detail::ptrOf(eff->mEmitter);
            const void* fmt = detail::globalPtr(0x101cdfc0u);
            botw::abi::call<void>(0x03b9f470u, emitter, fmt,
                                  static_cast<u32>(*detail::ptrOf(eff->mIndexPtr)));
            auto* eff2 =
                reinterpret_cast<ElectricEffectNode*>(detail::ptrOf(player->mEffectHandle));
            botw::abi::call<void>(0x03ba12a8u, emitter, eff2, fmt,
                                  static_cast<u32>(*detail::ptrOf(eff2->mIndexPtr)));
            botw::abi::call<void>(0x03b95ad8u, detail::ptrOf(player->mEffectHandle), -1);
        }
    }

    void* obj = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
    if (detail::readGlobal<u32>(0x10490214u) == 0u) {
        detail::writeGlobal<u32>(0x10490214u, 1u);
        detail::writeGlobal<u32>(0x10490518u, 0x101cdfa4u);
    }
    if (obj != nullptr &&
        detail::vcallAt<u32>(obj, 0x1c, 0x0c, detail::globalPtr(0x10490518u)) != 0u) {
        reinterpret_cast<ElectricSubObjView*>(obj)->mFlag1a1 = 0;
    }

    const auto* src_pair = detail::globalPtr<const ElectricPair>(0x101cdf1cu);
    botw::GuestLocal<ElectricPair> pair{};
    pair->mWord0 = static_cast<u32>(src_pair->mWord0);
    pair->mWord4 = static_cast<u32>(src_pair->mWord4);
    player = reinterpret_cast<ElectricPlayerView*>(detail::ptrOf(mActor));
    if ((botw::abi::call<u32>(0x03712d8cu, detail::ptrOf(player->mSub394), 1u, 1u, pair.ptr()) &
         0xffu) == 1u) {
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
    }

    if (void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); body != nullptr) {
        player = reinterpret_cast<ElectricPlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0344a830u, body, static_cast<u32>(player->mField1700));
    }

    player = reinterpret_cast<ElectricPlayerView*>(detail::ptrOf(mActor));
    void* ret = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ret, 0x00, 0x54, 0u, 0u);
}

BOTW_EXPORT(0x02c89550, &PlayerElectric::enter_);
BOTW_EXPORT(0x02c89b68, &PlayerElectric::calc_);
BOTW_EXPORT(0x02c89c40, &PlayerElectric::leave_);
BOTW_EXPORT(0x02c89e48, &PlayerElectric::loadParams_);
BOTW_EXPORT(0x02c8a914, &PlayerElectric::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c8aa54, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c894e0, &constructActionWithPad<PlayerElectric, 0x101ce214u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
