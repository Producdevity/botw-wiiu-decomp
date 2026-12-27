// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossClonesSpawnForDemo.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct CloneActorLink {
    u8 flag0{};
    BOTW_PAD(0x01, 0x03);
    be<u32> field04{};
    u8 flag08{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(CloneActorLink, 0x0c);

} // namespace

void PriestBossClonesSpawnForDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (detail::ptrOf(mActor) == nullptr) {
        setFailed();
        return;
    }

    if (botw::abi::call<void*>(0x0208c174u, this) == nullptr) {
        setFailed();
    } else {
        void* actor = detail::ptrOf(mActor);
        botw::abi::call<void>(0x02c1a924u, actor);
        actor = detail::ptrOf(mActor);
        bool force_type2 = detail::readField<u32>(actor, 0xfc) != 0u;
        if (!force_type2) {
            if (const void* f_4fc = detail::readPtr(actor, 0x4fc);
                f_4fc != nullptr && ((detail::readField<u32>(f_4fc, 0) >> 17u) & 1u) != 0u) {
                force_type2 = true;
            }
        }
        bool should_spawn = false;
        if (force_type2) {
            detail::writeField<s32>(this, 0x28, 2);
            should_spawn = true;
        } else {
            void* meta = botw::abi::call<void*>(0x0208c174u, this);
            const u32 kind = detail::readField<u32>(meta, 0x28);
            if (kind == 1u) {
                detail::writeField<s32>(this, 0x28, 2);
                should_spawn = true;
            } else if (kind == 3u) {
                detail::writeField<s32>(this, 0x28, 1);
                should_spawn = true;
            } else if (detail::readField<s32>(this, 0x28) != -1) {
                should_spawn = true;
            }
        }
        if (should_spawn) {
            botw::GuestLocal<CloneActorLink> link;
            link->flag0 = 0;
            link->field04 = 0;
            link->flag08 = 0;
            void* meta = botw::abi::call<void*>(0x0208c174u, this);
            if (botw::abi::call<u32>(0x02b481a0u, meta, detail::readField<s32>(this, 0x28),
                                     link.ptr()) != 0u &&
                detail::readPtr(detail::ptrOf(mActor), 0x3a0) != nullptr &&
                botw::abi::call<void*>(0x030e2cb4u, link.ptr(), 0u) != nullptr) {
                void* spawn_actor = detail::ptrOf(mActor);
                void* target = botw::abi::call<void*>(0x030e2cb4u, link.ptr(), 0u);
                botw::abi::call<void>(0x034c44a4u, detail::readPtr(spawn_actor, 0x3a0), target);
            }
            botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
        }
    }

    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) & 0xffffffdfu);
    const f32 zero_f = detail::readGlobal<f32>(0x10011158u);
    detail::writeField<f32>(this, 0x30, zero_f);
    detail::writeField<f32>(this, 0x34, zero_f);
    detail::writeField<u32>(this, 0x2c, 0u);

    const sead::Vector3f* off = detail::ptrOf(mOffset_d);
    const u32 ox_bits = detail::readField<u32>(off, 0x0);
    detail::writeField<u32>(this, 0x38, ox_bits);
    const u32 oy_bits = detail::readField<u32>(off, 0x4);
    detail::writeField<u32>(this, 0x3c, oy_bits);
    const u32 oz_bits = detail::readField<u32>(off, 0x8);
    detail::writeField<u32>(this, 0x40, oz_bits);
    f32 ox = std::bit_cast<f32>(ox_bits);
    f32 oy = std::bit_cast<f32>(oy_bits);
    f32 oz = std::bit_cast<f32>(oz_bits);
    f32 dist = std::fmaf(oz, oz, std::fmaf(ox, ox, oy * oy));
    if (dist > zero_f) {
        const f32 inv = detail::invSqrt(dist);
        ox = detail::readField<f32>(this, 0x38) * inv;
        oy = detail::readField<f32>(this, 0x3c) * inv;
        oz = detail::readField<f32>(this, 0x40) * inv;
        detail::writeField<f32>(this, 0x38, ox);
        detail::writeField<f32>(this, 0x3c, oy);
        detail::writeField<f32>(this, 0x40, oz);
        dist *= inv;
    }

    const s32 dur = detail::readField<s32>(detail::ptrOf(mDurationFrame_d), 0);
    detail::writeField<f32>(this, 0x44, dist / static_cast<f32>(static_cast<f64>(dur)));
    const f32 decel_spd = botw::abi::call<f32>(0x0208c1f8u, this);
    detail::writeField<f32>(this, 0x48, decel_spd);
    detail::writeField<u8>(this, 0x5c, 1u);
    detail::writeField<f32>(this, 0x4c, zero_f);
}

void PriestBossClonesSpawnForDemo::calc_() {
    if (botw::abi::call<void*>(0x0208c174u, this) == nullptr)
        return;

    const f32 dt = detail::readGlobal<f32>(0x10011114u);
    const s32 counter = detail::readField<s32>(this, 0x2c);
    if (counter > 0) {
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x30), dt);
        const f32 counter_f = static_cast<f32>(counter);
        if (!(detail::readField<f32>(this, 0x30) > counter_f)) {
            botw::GuestLocal<CloneActorLink> link;
            link->flag0 = 0;
            link->field04 = 0;
            link->flag08 = 0;
            void* meta = botw::abi::call<void*>(0x0208c174u, this);
            if (botw::abi::call<u32>(0x02b481a0u, meta, detail::readField<s32>(this, 0x28),
                                     link.ptr()) != 0u) {
                void* sub = botw::abi::call<void*>(0x030e3a9cu, link.ptr());
                botw::GuestLocal<std::array<be<u32>, 3>> pos;
                (*pos)[0] = detail::readField<u32>(sub, 0x0c);
                (*pos)[1] = detail::readField<u32>(sub, 0x1c);
                (*pos)[2] = detail::readField<u32>(sub, 0x2c);
                botw::abi::call<void>(0x0339ded4u, detail::ptrOf(mActor), pos.ptr());
            }
            botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
            return;
        }
        void* actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) & 0xffffffdfu);
        detail::writeField<s32>(this, 0x2c, 0);
    }

    if (detail::readField<u8>(this, 0x5c) != 0u) {
        if (detail::readField<u8>(detail::ptrOf(mASName_d.mStringTop), 0) !=
            detail::readGlobal<u8>(0x10263a00u)) {
            mASName_d.callAssureTermination();
            botw::abi::call<void>(0x037946f0u, this, detail::ptrOf(mASName_d.mStringTop), 0u, 0u,
                                  0u, detail::readGlobal<f32>(0x10011174u));
            detail::writeField<u8>(this, 0x5c, 0u);
        }
    }

    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x34), dt);
    const s32 dur = detail::readField<s32>(detail::ptrOf(mDurationFrame_d), 0);
    const f32 dur_f = static_cast<f32>(static_cast<f64>(dur));
    if (botw::abi::call<u32>(0x0208c600u, this) != 0u) {
        const f32 total_dist = botw::abi::call<f32>(0x03c6fcf0u, detail::ptrOf(mOffset_d));
        if (detail::vcallAt<u32>(this, 0x0c, 0x104) != 0u)
            setFinished();
        botw::abi::call<void>(0x0208c64cu, this, total_dist);
        return;
    }

    const s32 decel = detail::readField<s32>(detail::ptrOf(mDecelerationFrame_d), 0);
    const f32 cur_t = detail::readField<f32>(this, 0x34);
    const s32 accel_frames = static_cast<s32>(static_cast<u32>(dur) - static_cast<u32>(decel));
    const f32 accel_dur = static_cast<f32>(static_cast<f64>(accel_frames));
    const f32 clamped_t = (cur_t > accel_dur) ? accel_dur : cur_t;
    const f32 decel_f = static_cast<f32>(static_cast<f64>(decel));
    f32 decel_elapsed = cur_t - accel_dur;
    const f32 zero_f = detail::readGlobal<f32>(0x10011158u);
    if (decel_elapsed < zero_f) {
        decel_elapsed = zero_f;
    } else if (decel_elapsed > decel_f) {
        decel_elapsed = decel_f;
    }
    const f32 spd_base = detail::readField<f32>(this, 0x44);
    const f32 spd_decel = detail::readField<f32>(this, 0x48);
    f32 dist_out = clamped_t * (spd_base + spd_decel);
    if (!(cur_t > dur_f) && decel_elapsed > zero_f) {
        const f32 delta = detail::vcallAt<f32>(this, 0x0c, 0x10c, decel_elapsed / decel_f);
        const f32 prog = detail::readField<f32>(this, 0x4c) + delta;
        const f32 spd_base_after = detail::readField<f32>(this, 0x44);
        dist_out = std::fmaf(prog, spd_base_after, dist_out);
        const f32 spd_decel_after = detail::readField<f32>(this, 0x48);
        dist_out = std::fmaf(spd_decel_after, decel_elapsed, dist_out);
        detail::writeField<f32>(this, 0x4c, prog);
    } else {
        const f32 prog = detail::readField<f32>(this, 0x4c);
        dist_out = std::fmaf(spd_decel, decel_elapsed, std::fmaf(prog, spd_base, dist_out));
    }
    botw::abi::call<void>(0x0208c64cu, this, dist_out);
}

void PriestBossClonesSpawnForDemo::loadParams_() {
    getDynamicParam(&mDurationFrame_d, "DurationFrame");
    getDynamicParam(&mDecelerationFrame_d, "DecelerationFrame");
    getDynamicParam(&mASName_d, "ASName");
    getDynamicParam(&mOffset_d, "Offset");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossClonesSpawnForDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487128u, 0x10487124u, 0x10011138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10011128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10011118u>>(type);
}

void PriestBossClonesSpawnForDemo::leave_() {
    void* ptr_1 = detail::readPtr(detail::ptrOf(mActor), 0x3a0);
    u32 val_2 = detail::readField<u32>(ptr_1, 0xd0);
    botw::abi::call<void>(0x034c44a4u, ptr_1, val_2);
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x364, static_cast<u32>((val_3 & 0xffffffdfu)));
    botw::abi::call<void>(0x02c1a75cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x0208c390, &PriestBossClonesSpawnForDemo::enter_);
BOTW_EXPORT(0x0208ccc8, &PriestBossClonesSpawnForDemo::calc_);
BOTW_EXPORT(0x0208d024, &PriestBossClonesSpawnForDemo::leave_);
BOTW_EXPORT(0x0208c118, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0208d074, &PriestBossClonesSpawnForDemo::loadParams_);
BOTW_EXPORT(0x0208dbf0, &PriestBossClonesSpawnForDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
