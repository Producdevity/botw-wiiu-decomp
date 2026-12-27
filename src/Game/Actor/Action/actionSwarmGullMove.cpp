// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmGullMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

bool checkSwarmActorType(const void* obj, u32 guard_addr, u32 type_addr, u32 type_val,
                         s32 vptr_offset) {
    if (detail::readGlobal<u32>(guard_addr) == 0u) {
        detail::writeGlobal<u32>(guard_addr, 1u);
        detail::writeGlobal<u32>(type_addr, type_val);
    }
    if (obj == nullptr)
        return false;
    return detail::vcallAt<s32>(obj, vptr_offset, 0x0c, detail::globalPtr(type_addr)) != 0;
}

void readSwarmDeltaAndScale(f32& out_dt, f32& out_scale) {
    void* world_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core = botw::abi::call<u32>(0x0434c300u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core * 4u);
    const s32 offset = 0x3c + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    void* dt_ptr = detail::readPtr(world_mgr, offset);
    out_dt = detail::readField<f32>(dt_ptr, 0);
    out_scale = detail::readField<f32>(world_mgr, 0xec);
}

} // namespace

void SwarmGullMove::destroy(SwarmGullMove* self, u32 flags) {
    if (!self)
        return;
    detail::writeField<u32>(self, 0x0c, 0x100ac37cu);
    if (void* pool = detail::readPtr(self, 0xe8)) {
        const u32 list_head = detail::guestAddrOf(detail::fieldPtr(self, 0xd8));
        u32 node = detail::readField<u32>(self, 0xdc);
        while (node != list_head) {
            const u32 next = detail::readField<u32>(detail::globalPtr(node), 0x04);
            botw::abi::call<void>(0x0308e808u, detail::globalPtr(node));
            detail::writeField<s32>(self, 0xe0, detail::readField<s32>(self, 0xe0) - 1);
            const u32 free_node = node - 0x10u;
            detail::writeField<u32>(detail::globalPtr(free_node), 0x00,
                                    detail::readField<u32>(self, 0xe4));
            detail::writeField<u32>(self, 0xe4, free_node);
            node = next;
        }
        botw::abi::call<void>(0x0308e6d4u, pool);
        detail::writeField<u32>(self, 0xec, 0u);
        detail::writeField<u32>(self, 0xe8, 0u);
        detail::writeField<u32>(self, 0xe4, 0u);
    }
    botw::abi::call<void>(0x0420cd64u, detail::fieldPtr(self, 0x38), 10u, 0x10u, 0x0240c6c8u, 0u,
                          0u);
    botw::abi::call<void>(kParamPackDtor, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
}

bool SwarmGullMove::init_(sead::Heap* heap) {
    auto* nodes =
        botw::abi::call<GullNode*>(0x0308e60cu, 72u, heap, 4u, detail::globalPtr(0x100ac184u));
    if (!nodes)
        return false;
    mPoolBuffer = nodes;
    for (s32 i = 0; i < 2; ++i)
        nodes[i].mNext = &nodes[i + 1];
    nodes[2].mNext = nullptr;
    mFreeHead = nodes;
    mPoolCapacity = 3;
    return true;
}

bool SwarmGullMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa64u, 0x1048aa68u, 0x100ac1a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ac198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ac188u>>(type);
}

void SwarmGullMove::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
    getMapUnitParam(&mSubUnitNum_m, "SubUnitNum");
    getMapUnitParam(&mCreateMaxRadius_m, "CreateMaxRadius");
    getMapUnitParam(&mCreateMinRadius_m, "CreateMinRadius");
    getMapUnitParam(&mCreateHeightRange_m, "CreateHeightRange");
    getMapUnitParam(&mRoundMaxRadius_m, "RoundMaxRadius");
    getMapUnitParam(&mRoundMinRadius_m, "RoundMinRadius");
    getMapUnitParam(&mCrySoundIntervalMin_m, "CrySoundIntervalMin");
    getMapUnitParam(&mCrySoundIntervalMax_m, "CrySoundIntervalMax");
}

void SwarmGullMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    if (!checkSwarmActorType(actor, 0x104879bcu, 0x104879c8u, 0x100ac218u, 0xe8)) {
        setFailed();
        return;
    }

    botw::abi::call<void>(0x02b5f3d0u, actor, &mASName_s, 0u, 0u, 0u, 0u);

    for (s32 i = 0; i < detail::readField<s32>(actor, 0xe8c); ++i) {
        const u32 cur_count = detail::readField<u32>(actor, 0xe8c);
        void* buf = detail::readPtr(actor, 0xe90);
        if (static_cast<u32>(i) < cur_count)
            buf = detail::fieldPtr(buf, i * 4);
        void* gull = detail::readPtr(buf, 0);
        if (checkSwarmActorType(gull, 0x1048aa58u, 0x1048aa5cu, 0x100ac228u, 0xa4)) {
            botw::abi::call<void>(0x024966c8u, gull);
            const f32 timer = botw::abi::call<f32>(0x0240a8b4u, this);
            detail::writeField<f32>(gull, 0xa0, timer);
        }
    }

    botw::abi::call<void>(0x02c1b560u, detail::ptrOf(mActor), 1u);
    detail::writeField<u32>(this, 0xf0, detail::readGlobal<u32>(0x100ac178u));
}

void SwarmGullMove::calc_() {
    void* actor = detail::ptrOf(mActor);
    if (!checkSwarmActorType(actor, 0x104879bcu, 0x104879c8u, 0x100ac218u, 0xe8))
        return;

    botw::abi::call<void>(0x0240ab54u, this);
    botw::abi::call<void>(0x0240b09cu, this, actor);

    const f32 c_zero = detail::readGlobal<f32>(0x100ac178u);
    f32 best_dist = detail::readGlobal<f32>(0x100ac2b4u);
    botw::GuestLocal<sead::Vector3f> best_pos{};
    detail::writeField<u32>(best_pos.ptr(), 0x0, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(best_pos.ptr(), 0x4, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(best_pos.ptr(), 0x8, detail::readGlobal<u32>(0x10549dd8u));
    void* best_gull = nullptr;

    for (s32 i = 0; i < detail::readField<s32>(actor, 0xe8c); ++i) {
        const u32 cur_count = detail::readField<u32>(actor, 0xe8c);
        void* buf = detail::readPtr(actor, 0xe90);
        if (static_cast<u32>(i) < cur_count)
            buf = detail::fieldPtr(buf, i * 4);
        void* gull = detail::readPtr(buf, 0);
        if (!checkSwarmActorType(gull, 0x1048aa58u, 0x1048aa5cu, 0x100ac228u, 0xa4))
            continue;
        if ((detail::readField<u16>(gull, 0x90) & 1u) != 0u)
            continue;

        if (detail::readPtr(gull, 0xc8) == nullptr)
            botw::abi::call<void>(0x02496a34u, gull);
        botw::abi::call<void>(0x02496e80u, gull);

        const f32 prev_timer = detail::readField<f32>(gull, 0xa0);
        f32 dt = 0.0f;
        f32 scale = 0.0f;
        readSwarmDeltaAndScale(dt, scale);
        const f32 next_timer = detail::nmsub(dt, scale, prev_timer);
        if (next_timer > c_zero) {
            detail::writeField<f32>(gull, 0xa0, next_timer);
        } else {
            botw::GuestLocal<sead::Vector3f> pos{};
            detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(gull, 0x0c));
            detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(gull, 0x1c));
            detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(gull, 0x2c));
            const f32 dist = botw::abi::call<f32>(0x0240aaecu, this, pos.ptr());
            if (!(dist > detail::readGlobal<f32>(0x10463160u)) && dist < best_dist) {
                detail::writeField<u32>(best_pos.ptr(), 0x0,
                                        detail::readField<u32>(pos.ptr(), 0x0));
                detail::writeField<u32>(best_pos.ptr(), 0x4,
                                        detail::readField<u32>(pos.ptr(), 0x4));
                detail::writeField<u32>(best_pos.ptr(), 0x8,
                                        detail::readField<u32>(pos.ptr(), 0x8));
                best_dist = dist;
                best_gull = gull;
            }
            const f32 new_timer = botw::abi::call<f32>(0x0240a8b4u, this);
            detail::writeField<f32>(gull, 0xa0, new_timer);
        }
    }

    for (s32 ch = 0; ch < 4; ++ch) {
        void* target = detail::readPtr(actor, 0xe94 + ch * 4);
        if (target == nullptr)
            continue;
        botw::GuestLocal<sead::SafeString> msg{};
        detail::writeField<u32>(msg.ptr(), 0x0, detail::readGlobal<u32>(0x100ac17cu));
        detail::writeField<u32>(msg.ptr(), 0x4, detail::readGlobal<u32>(0x100ac180u));
        if (botw::abi::call<s32>(0x0370f4fcu, target, 0x40u, 0u, msg.ptr(), 1u) == 0)
            continue;

        const s32 count = detail::readField<s32>(actor, 0xe8c);
        s32 idx = ch;
        for (s32 j = 0; j < count; ++j) {
            const s32 cur_count = detail::readField<s32>(actor, 0xe8c);
            if (idx >= cur_count || idx < 0)
                break;
            void* gull = detail::readPtr(detail::readPtr(actor, 0xe90), idx * 4);
            if (gull != nullptr && (detail::readField<u16>(gull, 0x90) & 1u) == 0u) {
                botw::GuestLocal<sead::Vector3f> pos{};
                detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(gull, 0x0c));
                detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(gull, 0x1c));
                detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(gull, 0x2c));
                botw::abi::call<void>(0x0240b634u, this, pos.ptr());
            }
            idx += 4;
        }
    }

    botw::abi::call<void>(0x0240b870u, this);

    f32 cry_timer = detail::readField<f32>(this, 0xf0);
    if (best_gull != nullptr) {
        if (!(cry_timer > c_zero)) {
            botw::abi::call<void>(0x0359bb54u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x100ac2c0u),
                                  detail::fieldPtr(best_gull, 0x98));
            void* info = detail::readPtr(best_gull, 0x98);
            const u32 id = detail::readField<u32>(best_gull, 0x9c);
            if (info != nullptr && detail::readField<u32>(info, 0x0c) == id &&
                detail::readField<u32>(info, 0x0c) == id) {
                detail::writeField<u32>(info, 0x7c, detail::readField<u32>(best_pos.ptr(), 0x0));
                detail::writeField<u32>(info, 0x80, detail::readField<u32>(best_pos.ptr(), 0x4));
                detail::writeField<u16>(
                    info, 0x54, static_cast<u16>(detail::readField<u16>(info, 0x54) | 0x0100u));
                detail::writeField<u32>(info, 0x84, detail::readField<u32>(best_pos.ptr(), 0x8));
                detail::writeField<u16>(
                    info, 0x56, static_cast<u16>(detail::readField<u16>(info, 0x56) | 0x0100u));
            }
        }
        cry_timer = detail::readGlobal<f32>(0x10463164u);
        detail::writeField<u32>(this, 0xf0, detail::readGlobal<u32>(0x10463164u));
    }

    if (cry_timer > c_zero) {
        f32 dt = 0.0f;
        f32 scale = 0.0f;
        readSwarmDeltaAndScale(dt, scale);
        const f32 next_cry = detail::nmsub(dt, scale, detail::readField<f32>(this, 0xf0));
        if (next_cry > c_zero)
            detail::writeField<f32>(this, 0xf0, next_cry);
        else
            detail::writeField<u32>(this, 0xf0, detail::readGlobal<u32>(0x100ac178u));
    }
}

void SwarmGullMove::leave_() {
    botw::abi::call<void>(0x0240ab54u, this);
    botw::abi::call<void>(0x0240c03cu, this);
}

BOTW_EXPORT(0x0240a74c, &SwarmGullMove::destroy);
BOTW_EXPORT(0x0240a82c, &SwarmGullMove::init_);
BOTW_EXPORT(0x0240a968, &SwarmGullMove::enter_);
BOTW_EXPORT(0x0240b9cc, &SwarmGullMove::calc_);
BOTW_EXPORT(0x0240c164, &SwarmGullMove::leave_);
BOTW_EXPORT(0x0240c5b4, &SwarmGullMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0240c198, &SwarmGullMove::loadParams_);

} // namespace uking::action
