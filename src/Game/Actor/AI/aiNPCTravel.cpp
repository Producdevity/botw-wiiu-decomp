// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCTravel.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct NpcTravelActorView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ{};
    BOTW_PAD(0x228, 0x314);
    gptr<void> mTravelData53C{};
};
BOTW_CHECK_OFFSET(NpcTravelActorView, mPosX, 0x204);
BOTW_CHECK_OFFSET(NpcTravelActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(NpcTravelActorView, mPosZ, 0x224);
BOTW_CHECK_OFFSET(NpcTravelActorView, mTravelData53C, 0x53c);

f32 quietCopyF32(be<f32> src) { return static_cast<f32>(static_cast<f64>(static_cast<f32>(src))); }

void fillVec3(void* base, s32 offset, u32 val) {
    for (s32 i = 0; i < 3; ++i)
        detail::writeField<u32>(base, offset + i * 4, val);
}

void initParamPack(ksys::act::ai::InlineParamPack* pack) {
    botw::abi::call<void>(0x0420cbd8u, pack, 0x20u, 0x34u, 0x027d01e4u);
    detail::writeField<u32>(pack, 0x680, 0u);
}

void finalizeParamPack(ksys::act::ai::InlineParamPack* pack) {
    botw::abi::call<void>(0x0420cd64u, pack, 0x20u, 0x34u, 0x027d0280u, 0u, 0u);
}

bool isCurrentChild(const ksys::act::ai::Ai* self, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(name_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) != 0u;
}

void copyActorPosBits(const void* actor, void* out_vec3) {
    detail::writeField<u32>(out_vec3, 0x0, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(out_vec3, 0x4, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(out_vec3, 0x8, detail::readField<u32>(actor, 0x224));
}

void copyActorSubPosBits(const void* handle, void* out_vec3) {
    void* sub = botw::abi::call<void*>(0x030e3a9cu, handle);
    detail::writeField<u32>(out_vec3, 0x0, detail::readField<u32>(sub, 0x0c));
    detail::writeField<u32>(out_vec3, 0x4, detail::readField<u32>(sub, 0x1c));
    detail::writeField<u32>(out_vec3, 0x8, detail::readField<u32>(sub, 0x2c));
}

s32 calcLengthWithTerm(const char* str, u8 term) {
    s32 len = 0;
    while (static_cast<u8>(str[len]) != term) {
        ++len;
        if (len > sead::SafeString::kMaxLength)
            return 0;
    }
    return len;
}

bool safeStringContains(const sead::SafeString* haystack, u32 needle_addr, u8 term) {
    botw::GuestLocal<sead::SafeString> needle(sead::SafeString::fromGuestAddr(needle_addr));
    haystack->callAssureTermination();
    const s32 haystack_len = calcLengthWithTerm(haystack->cstr(), term);
    needle->callAssureTermination();
    const s32 needle_len = calcLengthWithTerm(needle->cstr(), term);
    const s32 max_offset = haystack_len - needle_len;
    if (max_offset < 0)
        return false;

    for (s32 offset = 0; offset <= max_offset; ++offset) {
        botw::GuestLocal<sead::SafeString> slice(haystack->cstr() + offset);
        slice->callAssureTermination();
        slice->callAssureTermination();
        needle->callAssureTermination();
        const char* lhs = slice->cstr();
        const char* rhs = needle->cstr();
        if (lhs == rhs || needle_len <= 0)
            return true;
        bool matched = true;
        for (s32 idx = 0; idx < needle_len; ++idx) {
            if (lhs[idx] != rhs[idx]) {
                matched = false;
                break;
            }
            if (static_cast<u8>(lhs[idx]) == term)
                return true;
        }
        if (matched)
            return true;
    }
    return false;
}

bool safeStringEqual(const sead::SafeString* lhs_str, u32 rhs_addr) {
    botw::GuestLocal<sead::SafeString> rhs_str(sead::SafeString::fromGuestAddr(rhs_addr));
    lhs_str->callAssureTermination();
    lhs_str->callAssureTermination();
    const char* lhs = lhs_str->cstr();
    rhs_str->callAssureTermination();
    const char* rhs = rhs_str->cstr();
    if (lhs == rhs)
        return true;
    const u8 term = detail::readGlobal<u8>(0x10263a00u);
    for (s32 idx = 0; idx <= sead::SafeString::kMaxLength; ++idx) {
        if (lhs[idx] != rhs[idx])
            return false;
        if (static_cast<u8>(lhs[idx]) == term)
            return true;
    }
    return false;
}

void resolveActorLink(const void* link, void* out_ref) {
    detail::writeField<u8>(out_ref, 0x0, 0u);
    detail::writeField<u32>(out_ref, 0x4, 0u);
    detail::writeField<u8>(out_ref, 0x8, 0u);
    const s32 handle_id = static_cast<s32>(detail::readField<u32>(link, 0x4));
    if (handle_id == -1) {
        botw::abi::call<void>(0x031f9dc0u, out_ref, 0u);
        return;
    }
    const u32 slot_id = detail::readField<u32>(link, 0x0);
    void* lock_handle = botw::abi::call<void*>(0x0378d87cu, slot_id);
    void* raw_actor = botw::abi::call<void*>(0x0378d8dcu, slot_id, static_cast<u32>(handle_id),
                                             detail::readField<u8>(link, 0x8));
    if (raw_actor) {
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x10132bd0u);
        }
        if (detail::vcallAt<u32>(raw_actor, 0xe8, 0x0c, detail::globalPtr<u8>(0x10485cdcu)) == 0u)
            raw_actor = nullptr;
        botw::abi::call<void>(0x031f9dc0u, out_ref, raw_actor);
    }
    if (lock_handle)
        botw::abi::call<void>(0x030bb69cu, lock_handle);
}

void clearMesTransceiverIfMatch(ksys::act::ai::Ai* self) {
    void* self_ref = detail::readPtr(self, 0xcc);
    if (!self_ref)
        return;
    void* target = detail::readPtr(self_ref, 0x0);
    if (!target || detail::readField<u32>(self, 0xc0) != detail::readField<u32>(target, 0x0) ||
        detail::readField<u32>(self, 0xc4) != detail::readField<u32>(target, 0x4)) {
        return;
    }
    botw::GuestLocal<be<u32>> msg(0x8000076u);
    botw::abi::call<void>(0x03799f3cu, rawPtr(self->mActor), detail::addOffset(self, 0xc0),
                          msg.ptr(), 0u, 1u);
    void* npc = detail::readPtr(self, 0x54);
    detail::writeField<u32>(npc, 0xb34, detail::readField<u32>(npc, 0xb34) & 0xfffbffffu);
}

void setDynamicVec3(ksys::act::ai::ActionBase* root, sead::Vector3f* value, u32 key_addr) {
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf;
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = 0x027d017cu;
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));

    ksys::act::ai::ActionBase* cur = root;
    while (cur) {
        if ((detail::readField<u8>(cur, 0x0b) & ksys::act::ai::ActionBase::Flag_80) != 0u) {
            const s32 count = cur->vcallGetNumChildren();
            for (s32 idx = 0; idx < count; ++idx) {
                ksys::act::ai::ActionBase* child = cur->vcallGetChild(idx);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(*pmf);
                botw::abi::call<bool>(0x027d0328u, child, value, key.ptr(), pmf_copy.ptr());
            }
            return;
        }
        botw::abi::call<bool>(0x027d017cu, detail::addOffset(cur, 0x04), value, key.ptr());
        if ((detail::readField<u8>(cur, 0x0b) &
             ksys::act::ai::ActionBase::Flag_DynamicParamChild) == 0u) {
            return;
        }
        cur = cur->vcallGetCurrentChild();
    }
}

void changeChildWithTravelPos(ksys::act::ai::Ai* self, u32 child_addr) {
    botw::GuestLocal<ksys::act::ai::InlineParamPack> param_pack;
    initParamPack(param_pack.ptr());
    botw::GuestLocal<sead::Vector3f> target_pos;
    botw::abi::call<void>(0x027ccb64u, target_pos.ptr(), self);
    botw::GuestLocal<sead::SafeString> pos_key(sead::SafeString::fromGuestAddr(0x10132da8u));
    param_pack->addVec3(*target_pos, *pos_key, -1);
    aiChangeChildRaw(self, detail::globalPtr<const char>(child_addr), param_pack.ptr());
    finalizeParamPack(param_pack.ptr());
}

void switchDayNightChild(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* param_pack) {
    botw::GuestLocal<sead::Vector3f> target_pos;
    botw::abi::call<void>(0x027ccb64u, target_pos.ptr(), self);
    botw::GuestLocal<sead::SafeString> pos_key(sead::SafeString::fromGuestAddr(0x10132da8u));
    param_pack->addVec3(*target_pos, *pos_key, -1);
    if (botw::abi::call<u32>(0x02b40030u, 0u) == 0u) {
        detail::writeField<u8>(self, 0x8d, 1u);
        aiChangeChildRaw(self, detail::globalPtr<const char>(0x10132d90u), param_pack);
    } else {
        detail::writeField<u8>(self, 0x8d, 0u);
        aiChangeChildRaw(self, detail::globalPtr<const char>(0x10132dc4u), param_pack);
    }
    finalizeParamPack(param_pack);
}

f32 invSqrtWithConsts(f32 value, f32 half_scale, f32 three_const) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 est_f = static_cast<f32>(est);
    const f32 est_sq = est_f * est_f;
    const f32 scaled_est = est_f * half_scale;
    return -std::fmaf(est_sq, value, -three_const) * scaled_est;
}

} // namespace

NPCTravel* NPCTravel::construct(NPCTravel* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<NPCTravel*>(detail::allocObject(0x7b4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027c4a70u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10132f48u);

    detail::writeField<u32>(self, 0x4c, 0u);
    detail::writeField<u32>(self, 0x50, 0u);
    detail::writeField<u32>(self, 0x54, 0u);

    const u32 u_val = detail::readGlobal<u32>(0x10132c10u);
    detail::writeField<u32>(self, 0x88, u_val);
    detail::writeField<u8>(self, 0x8c, 0u);
    detail::writeField<u8>(self, 0x8d, 1u);
    detail::writeField<u8>(self, 0x8e, 0u);
    detail::writeField<u8>(self, 0x8f, 0u);

    detail::writeField<u32>(self, 0xc0, 0xffffffffu);
    detail::writeField<u32>(self, 0xc4, 0xffffffffu);
    detail::writeField<u32>(self, 0xc8, 0u);
    detail::writeField<u32>(self, 0xcc, 0u);

    botw::abi::call<void>(0x030bb49cu, detail::addOffset(self, 0xd0));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x10c));
    detail::writeField<u32>(self, 0x118, u_val);
    botw::abi::call<void>(0x030bb49cu, detail::addOffset(self, 0x11c));

    fillVec3(self, 0x164, u_val);
    fillVec3(self, 0x170, u_val);
    detail::writeGuestPtr(self, 0x17c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x180, 0x10263910u);

    botw::abi::call<void>(0x033a7b98u, detail::addOffset(self, 0x19c));
    detail::writeField<u8>(self, 0x7b0, 0u);
    return self;
}

bool NPCTravel::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cef4u, 0x1048cef0u, 0x10132c00u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ceb4u, 0x1048ceb0u, 0x10132bc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10132bb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10132ba0u>>(type);
}

bool NPCTravel::init_(sead::Heap* heap) {
    (void)heap;
    using NpcType = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x10132bf0u>;
    auto* npc = reinterpret_cast<NpcTravelActorView*>(dynamicCast<NpcType>(rawPtr(mActor), 0xe8u));
    mNpcActor = npc;
    if (npc && rawPtr(npc->mTravelData53C) == nullptr) {
        mIsTravelInit = 1u;
        auto* actor = reinterpret_cast<const NpcTravelActorView*>(rawPtr(mActor));
        botw::GuestLocal<sead::Vector3f> pos;
        pos->x = quietCopyF32(actor->mPosX);
        pos->y = quietCopyF32(actor->mPosY);
        pos->z = quietCopyF32(actor->mPosZ);
        if (botw::abi::call<bool>(0x033aa188u, mTravelObj, pos.ptr())) {
            auto* npc_reloaded = reinterpret_cast<NpcTravelActorView*>(rawPtr(mNpcActor));
            npc_reloaded->mTravelData53C = mTravelObj;
        }
    }
    return true;
}

void NPCTravel::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const u32 f_c5c = detail::readGlobal<u32>(0x10132c5cu);
    const u32 f_c60 = detail::readGlobal<u32>(0x10132c60u);
    detail::writeField<u32>(this, 0x170, f_c5c);
    detail::writeField<u32>(this, 0x174, f_c5c);
    detail::writeField<u32>(this, 0x178, f_c60);

    auto* npc = reinterpret_cast<NpcTravelActorView*>(rawPtr(mNpcActor));
    if (!npc || rawPtr(npc->mTravelData53C) == nullptr) {
        aiChangeChildRaw(this, detail::globalPtr<const char>(0x10132c70u), nullptr);
        return;
    }

    botw::abi::call<void>(0x027c4c98u, this);
    botw::abi::call<void>(0x027ccc80u, this);
    botw::abi::call<void>(0x027c4d04u, this, 1, 0);
    botw::abi::call<void>(0x027c4eb0u, this, 1, 0);
    const u8 flag = botw::abi::call<u8>(0x02b40030u, 0u);
    detail::writeField<u8>(this, 0x8d, static_cast<u8>(flag ^ 1u));

    botw::GuestLocal<ksys::act::ai::InlineParamPack> param_pack;
    initParamPack(param_pack.ptr());

    u32 travel_state = 0u;
    if (detail::readField<u8>(this, 0x8d) != 0) {
        if (detail::readField<u8>(this, 0x8e) != 0) {
            detail::writeField<u8>(this, 0x8e, 0u);
            detail::writeField<u8>(this, 0x8f, 0u);
            void* ref_ptr = detail::readPtr(this, 0xcc);
            if (ref_ptr) {
                void* target = detail::readPtr(ref_ptr, 0x0);
                if (target &&
                    detail::readField<u32>(this, 0xc0) == detail::readField<u32>(target, 0x0) &&
                    detail::readField<u32>(this, 0xc4) == detail::readField<u32>(target, 0x4)) {
                    botw::GuestLocal<be<u32>> msg(0x8000076u);
                    botw::abi::call<void>(0x03799f3cu, rawPtr(mActor),
                                          detail::addOffset(this, 0xc0), msg.ptr(), 0u, 1u);
                    void* npc_after = detail::readPtr(this, 0x54);
                    detail::writeField<u32>(npc_after, 0xb34,
                                            detail::readField<u32>(npc_after, 0xb34) & 0xfffbffffu);
                }
            }
        }
        botw::GuestLocal<sead::Vector3f> pos;
        botw::abi::call<void>(0x027ccb64u, pos.ptr(), this);
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10132c80u));
        param_pack->addVec3(*pos, *key, -1);
        aiChangeChildRaw(this, detail::globalPtr<const char>(0x10132c8cu), param_pack.ptr());
        travel_state = botw::abi::call<u32>(0x0378da88u,
                                            detail::addOffset(detail::readPtr(this, 0x54), 0xaecu));
    } else if (detail::readField<u8>(this, 0x8e) == 0) {
        botw::GuestLocal<sead::Vector3f> pos;
        botw::abi::call<void>(0x027ccb64u, pos.ptr(), this);
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10132c80u));
        param_pack->addVec3(*pos, *key, -1);
        aiChangeChildRaw(this, detail::globalPtr<const char>(0x10132cdcu), param_pack.ptr());
        travel_state = botw::abi::call<u32>(0x0378da88u,
                                            detail::addOffset(detail::readPtr(this, 0x54), 0xaecu));
    } else {
        botw::GuestLocal<sead::Vector3f> target_pos;
        botw::abi::call<void>(0x027ccb64u, target_pos.ptr(), this);
        const auto* actor = reinterpret_cast<const NpcTravelActorView*>(rawPtr(mActor));
        botw::GuestLocal<sead::Vector3f> actor_pos;
        actor_pos->x = quietCopyF32(actor->mPosX);
        actor_pos->y = quietCopyF32(actor->mPosY);
        actor_pos->z = quietCopyF32(actor->mPosZ);
        const f32 dist = botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), target_pos.ptr());
        if (dist < detail::readGlobal<f32>(0x10132c64u)) {
            botw::abi::call<void>(0x027ccf88u, this);
            travel_state = botw::abi::call<u32>(
                0x0378da88u, detail::addOffset(detail::readPtr(this, 0x54), 0xaecu));
        } else {
            botw::GuestLocal<sead::SafeString> child_param(
                sead::SafeString::fromGuestAddr(0x10132ca4u));
            if (detail::readField<u8>(this, 0x8f) != 0 &&
                botw::abi::call<u32>(0x02b40030u, 0u) == 0u) {
                botw::GuestLocal<sead::SafeString> alt(
                    sead::SafeString::fromGuestAddr(0x10132c68u));
                botw::abi::call<void>(0x030b0cb8u, child_param.ptr(), alt.ptr());
            }
            botw::GuestLocal<ksys::act::ai::InlineParamPack> inner_pack;
            initParamPack(inner_pack.ptr());
            botw::GuestLocal<sead::SafeString> pos_key(
                sead::SafeString::fromGuestAddr(0x10132c80u));
            inner_pack->addVec3(*target_pos, *pos_key, -1);
            botw::GuestLocal<sead::SafeString> str_key(
                sead::SafeString::fromGuestAddr(0x10132cb0u));
            child_param->callAssureTermination();
            inner_pack->addPointer(const_cast<char*>(child_param->cstr()), *str_key,
                                   ksys::act::ai::AIDefParamType::String, -1);
            aiChangeChildRaw(this, detail::globalPtr<const char>(0x10132cc0u), inner_pack.ptr());
            finalizeParamPack(inner_pack.ptr());
            travel_state = botw::abi::call<u32>(
                0x0378da88u, detail::addOffset(detail::readPtr(this, 0x54), 0xaecu));
        }
    }

    if (travel_state != 0u) {
        void* actor_sub = detail::readPtr(rawPtr(mActor), 0x39c);
        void* data_78 = detail::readPtr(actor_sub, 0x78);
        const u32 count = detail::readField<u32>(data_78, 0x240);
        void* buf = detail::readPtr(data_78, 0x244);
        if (count > 41u) {
            buf = detail::addOffset(buf, 41 * 4);
        }
        void* entry = detail::readPtr(buf, 0x0);
        if (detail::readField<u8>(entry, 0x7c) != 0) {
            botw::abi::call<void>(0x027cd114u, this, 0u, detail::readGlobal<f32>(0x10132c10u));
        }
    }

    finalizeParamPack(param_pack.ptr());
}

void NPCTravel::leave_() {}

void NPCTravel::loadParams_() {
    botw::abi::call<void>(0x027c4c94u, this); // base::loadParams_
    getStaticParam(&mWaitHorseReturnDist_s, "WaitHorseReturnDist");
    getStaticParam(&mGiveUpWaitHorseTime_s, "GiveUpWaitHorseTime");
}

void NPCTravel::calc_() {
    if (!rawPtr(mNpcActor)) {
        setFailed();
        return;
    }

    if (isCurrentChild(this, 0x10132d90u) || isCurrentChild(this, 0x10132dc4u) ||
        isCurrentChild(this, 0x10132de4u)) {
        botw::abi::call<void>(0x027c5134u, this);
    } else {
        botw::abi::call<void>(0x0379c1b4u, rawPtr(mActor), 0x34u, 0u);
    }

    const f32 default_zero = detail::readGlobal<f32>(0x10132c10u);
    const u32 reset_bits = detail::readGlobal<u32>(0x10132c60u);

    if (isCurrentChild(this, 0x10132d90u) || isCurrentChild(this, 0x10132dc4u)) {
        if (isCurrentChild(this, 0x10132d90u)) {
            void* travel_data = detail::readPtr(rawPtr(mNpcActor), 0x53c);
            void* sub_16c = detail::vcallAt<void*>(rawPtr(mActor), 0xe8, 0x16c);
            if (travel_data && sub_16c) {
                void* actor_name_ptr = botw::abi::call<void*>(
                    0x0370e458u, detail::readPtr(rawPtr(mActor), 0x394), 0u, 0u);
                botw::GuestLocal<sead::SafeString> actor_name(
                    sead::SafeString::fromGuestAddr(detail::readField<u32>(actor_name_ptr, 0x0)));
                const char* travel_name =
                    botw::abi::call<const char*>(0x033aacc0u, travel_data, rawPtr(mActor));
                const u8 term = detail::readGlobal<u8>(0x10263a00u);
                const char* selected_name = static_cast<u8>(travel_name[0]) != term
                                                ? travel_name
                                                : detail::globalPtr<const char>(0x10132d48u);
                botw::GuestLocal<sead::SafeString> target_name(selected_name);
                if (safeStringContains(actor_name.ptr(), 0x10132d48u, term) ||
                    safeStringContains(actor_name.ptr(), 0x10132d44u, term)) {
                    target_name->callAssureTermination();
                    botw::abi::call<void>(0x037b8798u, this, target_name->cstr(), 1u, 0u, 0u);
                }
            }
        }

        u32 horse_ready = 0u;
        void* npc = rawPtr(mNpcActor);
        if (((detail::readField<u32>(npc, 0xb34) >> 17) & 1u) == 0u) {
            horse_ready = botw::abi::call<u32>(0x027cd858u, this);
        } else {
            void* horse_link = detail::addOffset(npc, 0xaec);
            if (botw::abi::call<u32>(0x0378da88u, horse_link) == 0u) {
                detail::writeField<u8>(this, 0x8c, 1u);
                horse_ready = botw::abi::call<u32>(0x027cd858u, this);
            } else {
                botw::GuestLocal<detail::LocalStorage<0xc>> horse_ref;
                resolveActorLink(horse_link, horse_ref.ptr());
                botw::GuestLocal<sead::Vector3f> horse_pos;
                copyActorSubPosBits(horse_ref.ptr(), horse_pos.ptr());
                botw::GuestLocal<sead::Vector3f> actor_pos;
                copyActorPosBits(rawPtr(mActor), actor_pos.ptr());
                const f32 dist =
                    botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), horse_pos.ptr());
                const f32 height_limit = detail::readGlobal<f32>(0x10132d34u);

                if (detail::readField<u8>(this, 0x8c) != 0u) {
                    const f32 wait_dist = detail::readField<f32>(rawPtr(mWaitHorseReturnDist_s), 0);
                    if (dist < wait_dist) {
                        detail::writeField<u8>(this, 0x8c, 0u);
                    } else {
                        botw::GuestLocal<sead::Vector3f> check_pos;
                        copyActorPosBits(rawPtr(mActor), check_pos.ptr());
                        if (botw::abi::call<u32>(0x03191d34u, check_pos.ptr(), height_limit) ==
                                0u &&
                            botw::abi::call<u32>(0x03191d34u, horse_pos.ptr(), height_limit) ==
                                0u) {
                            botw::GuestLocal<sead::Vector3f> player_check_pos;
                            copyActorPosBits(rawPtr(mActor), player_check_pos.ptr());
                            void* ref_pos = botw::abi::call<void*>(0x02b62a40u);
                            const f32 player_dist =
                                botw::abi::call<f32>(0x03c6fd44u, player_check_pos.ptr(), ref_pos);
                            if (player_dist > detail::readGlobal<f32>(0x10132d38u)) {
                                botw::abi::call<void>(0x027cd6f4u, this,
                                                      detail::addOffset(rawPtr(mActor), 0x1f8));
                            }
                        }
                    }
                } else {
                    const u32 is_doubled = botw::abi::call<u32>(0x02b4114cu, rawPtr(mActor));
                    f32 wait_dist = detail::readField<f32>(rawPtr(mWaitHorseReturnDist_s), 0);
                    if (is_doubled != 0u)
                        wait_dist = wait_dist + wait_dist;
                    if (dist > wait_dist) {
                        const u32 give_up_bits =
                            detail::readField<u32>(rawPtr(mGiveUpWaitHorseTime_s), 0);
                        detail::writeField<u32>(this, 0x164, give_up_bits);
                        detail::writeField<u32>(this, 0x168, give_up_bits);
                        detail::writeField<u32>(this, 0x16c, reset_bits);

                        botw::GuestLocal<ksys::act::ai::InlineParamPack> param_pack;
                        initParamPack(param_pack.ptr());
                        botw::GuestLocal<sead::SafeString> bool_key(
                            sead::SafeString::fromGuestAddr(0x10132d70u));
                        param_pack->addBool(false, *bool_key, -1);
                        botw::GuestLocal<sead::SafeString> pos_key(
                            sead::SafeString::fromGuestAddr(0x10132da8u));
                        param_pack->addVec3(*horse_pos, *pos_key, -1);
                        aiChangeChildRaw(this, detail::globalPtr<const char>(0x10132e00u),
                                         param_pack.ptr());
                        finalizeParamPack(param_pack.ptr());
                    }
                }
                botw::abi::call<void>(0x031f9d70u, horse_ref.ptr(), 2u);
                horse_ready = botw::abi::call<u32>(0x027cd858u, this);
            }
        }

        if (horse_ready != 0u) {
            const u32 arrived = botw::abi::call<u32>(0x027cd9e0u, this);
            botw::GuestLocal<sead::Vector3f> dest_pos;
            botw::abi::call<void>(0x027ccb64u, dest_pos.ptr(), this);
            void* sub_16c = detail::vcallAt<void*>(rawPtr(mActor), 0xe8, 0x16c);
            if (sub_16c)
                botw::abi::call<void>(0x034676b4u, sub_16c, dest_pos.ptr());

            botw::GuestLocal<ksys::act::ai::InlineParamPack> param_pack;
            initParamPack(param_pack.ptr());
            setDynamicVec3(vcallGetCurrentChild(), dest_pos.ptr(), 0x10132da8u);
            finalizeParamPack(param_pack.ptr());

            if (arrived != 0u) {
                botw::GuestLocal<sead::SafeString> area_name(
                    sead::SafeString::fromGuestAddr(detail::readGlobal<u32>(0x10549fecu)));
                void* npc_for_area = rawPtr(mNpcActor);
                if (npc_for_area) {
                    void* travel_area = detail::readPtr(npc_for_area, 0x53c);
                    if (travel_area) {
                        void* nav = botw::abi::call<void*>(0x033a6bccu,
                                                           detail::addOffset(travel_area, 0x20));
                        if (nav) {
                            botw::GuestLocal<sead::Vector3f> actor_pos;
                            copyActorPosBits(rawPtr(mActor), actor_pos.ptr());
                            botw::abi::call<void>(0x033ab3ccu, nav, actor_pos.ptr());
                            const char* next_name = botw::abi::call<const char*>(
                                0x033aade8u, travel_area, rawPtr(mActor));
                            botw::GuestLocal<sead::SafeString> next_ss(next_name);
                            botw::abi::call<void>(0x030b0cb8u, area_name.ptr(), next_ss.ptr());
                        }
                    }
                }

                const u8 term = detail::readGlobal<u8>(0x10263a00u);
                if (static_cast<u8>(area_name->cstr()[0]) != term) {
                    void* travel_point = detail::readPtr(rawPtr(mNpcActor), 0x53c);
                    if (travel_point) {
                        botw::GuestLocal<detail::LocalStorage<0xc>> point_pos;
                        botw::GuestLocal<detail::LocalStorage<0xc>> point_dir;
                        botw::abi::call<void>(0x033aa28cu, travel_point, point_pos.ptr(),
                                              point_dir.ptr());
                        botw::GuestLocal<be<f32>> ground_y;
                        detail::writeField<u32>(ground_y.ptr(), 0x0,
                                                detail::readGlobal<u32>(0x10132d3cu));
                        void* world_mgr = detail::readGlobalPtr(0x1046f428u);
                        bool blocked = false;
                        if (world_mgr) {
                            void* terrain = detail::readPtr(world_mgr, 0x858);
                            if (terrain) {
                                botw::GuestLocal<detail::LocalStorage<0x8>> xz;
                                detail::writeField<u32>(
                                    xz.ptr(), 0x0, detail::readField<u32>(point_pos.ptr(), 0x0));
                                detail::writeField<u32>(
                                    xz.ptr(), 0x4, detail::readField<u32>(point_pos.ptr(), 0x8));
                                botw::abi::call<void>(0x033f9ba8u, terrain, ground_y.ptr(),
                                                      xz.ptr());
                                if (botw::abi::call<u32>(0x02b40030u, 0u) != 0u &&
                                    detail::readField<f32>(point_pos.ptr(), 0x4) >
                                        detail::readField<f32>(ground_y.ptr(), 0x0)) {
                                    blocked = true;
                                }
                            }
                        }

                        if (!blocked) {
                            void* actor_sub404 = detail::readPtr(rawPtr(mActor), 0x404);
                            if (actor_sub404) {
                                botw::abi::call<void>(0x030b0cb8u,
                                                      detail::addOffset(actor_sub404, 0x78),
                                                      area_name.ptr());
                            }
                            f32 speed =
                                botw::abi::call<f32>(0x033aac90u, travel_point, rawPtr(mActor));
                            if (speed > default_zero) {
                                detail::writeField<f32>(this, 0x88, speed);
                            } else {
                                detail::writeField<u32>(this, 0x88,
                                                        detail::readGlobal<u32>(0x10132d40u));
                            }
                            for (s32 idx = 0; idx < 3; ++idx) {
                                detail::writeField<u32>(
                                    this, 0x184 + idx * 4,
                                    detail::readField<u32>(point_pos.ptr(), idx * 4));
                                detail::writeField<u32>(
                                    this, 0x190 + idx * 4,
                                    detail::readField<u32>(point_dir.ptr(), idx * 4));
                            }
                            detail::writePtr(rawPtr(mNpcActor), 0xaf8,
                                             detail::addOffset(this, 0x184));
                            botw::GuestLocal<be<u32>> msg(0x8000077u);
                            botw::abi::call<void>(0x030e9a28u, this,
                                                  detail::readPtr(rawPtr(mActor), 0x3d8), msg.ptr(),
                                                  detail::addOffset(this, 0x88));
                        }
                    }
                }
            }
        }

        if (botw::abi::call<u32>(0x02b40030u, 0u) == 0u) {
            if (detail::readField<u8>(this, 0x8d) == 0u)
                changeChildWithTravelPos(this, 0x10132d90u);
            detail::writeField<u8>(this, 0x8d, 1u);
        } else {
            if (detail::readField<u8>(this, 0x8d) != 0u)
                changeChildWithTravelPos(this, 0x10132dc4u);
            detail::writeField<u8>(this, 0x8d, 0u);
        }
        if (aiIsChildFailed(vcallGetCurrentChild()))
            botw::abi::call<void>(0x027cdb60u, this);
    } else if (isCurrentChild(this, 0x10132d50u) || isCurrentChild(this, 0x10132e10u)) {
        if (aiIsChildFinished(vcallGetCurrentChild())) {
            botw::abi::call<void>(0x030b0cb8u, detail::addOffset(this, 0x17c),
                                  botw::global_ptr_at<u8, 0x10549fecu>());
            botw::abi::call<void>(0x027cd9e0u, this);
            botw::GuestLocal<ksys::act::ai::InlineParamPack> param_pack;
            initParamPack(param_pack.ptr());
            switchDayNightChild(this, param_pack.ptr());
        }
    } else if (isCurrentChild(this, 0x10132de4u)) {
        if (aiIsChildFinished(vcallGetCurrentChild())) {
            void* actor_name_ptr =
                botw::abi::call<void*>(0x0370e458u, detail::readPtr(rawPtr(mActor), 0x394), 0u, 0u);
            const char* actor_cstr = detail::readPtr<const char>(actor_name_ptr, 0x0);
            botw::GuestLocal<detail::LocalStorage<0x8>> tag;
            detail::writeField<u32>(tag.ptr(), 0x0, detail::readGlobal<u32>(0x10132b88u));
            detail::writeField<u32>(tag.ptr(), 0x4, detail::readGlobal<u32>(0x10132b8cu));
            const u32 matched =
                botw::abi::call<u32>(0x0370f324u, detail::readPtr(rawPtr(mActor), 0x394), 0x16u, 0u,
                                     0u, 0u, tag.ptr(), 1u);
            const char* chosen =
                matched != 0u ? actor_cstr : detail::globalPtr<const char>(0x10132e2cu);
            botw::GuestLocal<sead::SafeString> str_val(chosen);
            botw::GuestLocal<ksys::act::ai::InlineParamPack> param_pack;
            initParamPack(param_pack.ptr());
            botw::GuestLocal<sead::Vector3f> dest_pos;
            botw::abi::call<void>(0x027ccb64u, dest_pos.ptr(), this);
            botw::GuestLocal<sead::SafeString> pos_key(
                sead::SafeString::fromGuestAddr(0x10132da8u));
            param_pack->addVec3(*dest_pos, *pos_key, -1);
            botw::GuestLocal<sead::SafeString> str_key(
                sead::SafeString::fromGuestAddr(0x10132e38u));
            str_val->callAssureTermination();
            param_pack->addPointer(const_cast<char*>(str_val->cstr()), *str_key,
                                   ksys::act::ai::AIDefParamType::String, -1);
            aiChangeChildRaw(this, detail::globalPtr<const char>(0x10132d58u), param_pack.ptr());
            finalizeParamPack(param_pack.ptr());
        } else if (aiIsChildFailed(vcallGetCurrentChild())) {
            botw::abi::call<void>(0x027cdb60u, this);
        }
    } else if (isCurrentChild(this, 0x10132d58u)) {
        auto* actor_name = static_cast<sead::SafeString*>(
            botw::abi::call<void*>(0x0370e458u, detail::readPtr(rawPtr(mActor), 0x394), 0u, 0u));
        bool should_finish = false;
        if (safeStringEqual(actor_name, 0x10132e2cu) &&
            botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(rawPtr(mActor), 0x394), 0u, 0u) !=
                0u) {
            should_finish = true;
        } else {
            should_finish =
                botw::abi::call<u32>(0x0370e3f4u, detail::readPtr(rawPtr(mActor), 0x394), 0u, 0u,
                                     default_zero) != 0u;
        }
        if (should_finish)
            botw::abi::call<void>(0x027ccf88u, this);
    } else if (isCurrentChild(this, 0x10132e48u)) {
        if (aiIsChildFinished(vcallGetCurrentChild())) {
            detail::writeField<u8>(this, 0x8f, 1u);
            botw::GuestLocal<ksys::act::ai::InlineParamPack> param_pack;
            initParamPack(param_pack.ptr());
            botw::GuestLocal<sead::SafeString> str_val(
                sead::SafeString::fromGuestAddr(0x10132d60u));
            botw::GuestLocal<sead::SafeString> str_key(
                sead::SafeString::fromGuestAddr(0x10132d68u));
            str_val->callAssureTermination();
            param_pack->addPointer(const_cast<char*>(str_val->cstr()), *str_key,
                                   ksys::act::ai::AIDefParamType::String, -1);
            botw::GuestLocal<sead::SafeString> key_true(
                sead::SafeString::fromGuestAddr(0x10132e58u));
            param_pack->addBool(true, *key_true, -1);
            botw::GuestLocal<sead::SafeString> key_false(
                sead::SafeString::fromGuestAddr(0x10132db4u));
            param_pack->addBool(false, *key_false, -1);
            aiChangeChildRaw(this, detail::globalPtr<const char>(0x10132e68u), param_pack.ptr());
            finalizeParamPack(param_pack.ptr());
        }
    } else if (isCurrentChild(this, 0x10132e78u)) {
        if (aiIsChildFinished(vcallGetCurrentChild())) {
            botw::GuestLocal<ksys::act::ai::InlineParamPack> param_pack;
            initParamPack(param_pack.ptr());
            if (botw::abi::call<u32>(0x02b40030u, 1u) == 0u) {
                if (detail::readField<u8>(this, 0x8e) != 0u) {
                    detail::writeField<u8>(this, 0x8e, 0u);
                    detail::writeField<u8>(this, 0x8f, 0u);
                    clearMesTransceiverIfMatch(this);
                }
                botw::GuestLocal<sead::Vector3f> dest_pos;
                botw::abi::call<void>(0x027ccb64u, dest_pos.ptr(), this);
                botw::GuestLocal<sead::SafeString> pos_key(
                    sead::SafeString::fromGuestAddr(0x10132da8u));
                param_pack->addVec3(*dest_pos, *pos_key, -1);
                aiChangeChildRaw(this, detail::globalPtr<const char>(0x10132d90u),
                                 param_pack.ptr());
                finalizeParamPack(param_pack.ptr());
            } else if (detail::readField<u8>(this, 0x8e) != 0u) {
                botw::GuestLocal<sead::SafeString> str_val(
                    sead::SafeString::fromGuestAddr(0x10132e88u));
                if (detail::readField<u8>(this, 0x8f) != 0u ||
                    botw::abi::call<u32>(0x02b40030u, 0u) == 0u) {
                    botw::GuestLocal<sead::SafeString> fallback(
                        sead::SafeString::fromGuestAddr(0x10132d48u));
                    botw::abi::call<void>(0x030b0cb8u, str_val.ptr(), fallback.ptr());
                }
                botw::GuestLocal<ksys::act::ai::InlineParamPack> inner_pack;
                initParamPack(inner_pack.ptr());
                botw::GuestLocal<sead::Vector3f> dest_pos;
                botw::abi::call<void>(0x027ccb64u, dest_pos.ptr(), this);
                botw::GuestLocal<sead::SafeString> pos_key(
                    sead::SafeString::fromGuestAddr(0x10132da8u));
                inner_pack->addVec3(*dest_pos, *pos_key, -1);
                botw::GuestLocal<sead::SafeString> str_key(
                    sead::SafeString::fromGuestAddr(0x10132e38u));
                str_val->callAssureTermination();
                inner_pack->addPointer(const_cast<char*>(str_val->cstr()), *str_key,
                                       ksys::act::ai::AIDefParamType::String, -1);
                aiChangeChildRaw(this, detail::globalPtr<const char>(0x10132de4u),
                                 inner_pack.ptr());
                finalizeParamPack(inner_pack.ptr());
                finalizeParamPack(param_pack.ptr());
            } else {
                botw::GuestLocal<sead::Vector3f> dest_pos;
                botw::abi::call<void>(0x027ccb64u, dest_pos.ptr(), this);
                botw::GuestLocal<sead::SafeString> pos_key(
                    sead::SafeString::fromGuestAddr(0x10132da8u));
                param_pack->addVec3(*dest_pos, *pos_key, -1);
                aiChangeChildRaw(this, detail::globalPtr<const char>(0x10132dc4u),
                                 param_pack.ptr());
                finalizeParamPack(param_pack.ptr());
            }
        } else if (aiIsChildFailed(vcallGetCurrentChild())) {
            aiChangeChildRaw(this, detail::globalPtr<const char>(0x10132d80u), nullptr);
        }
    } else if (isCurrentChild(this, 0x10132e00u)) {
        botw::abi::call<void>(0x037924b4u, detail::addOffset(this, 0x164));
        if (!(detail::readField<f32>(this, 0x164) > detail::readGlobal<f32>(0x10132d08u))) {
            detail::writeField<u8>(this, 0x8c, 1u);
            botw::GuestLocal<ksys::act::ai::InlineParamPack> param_pack;
            initParamPack(param_pack.ptr());
            switchDayNightChild(this, param_pack.ptr());
        } else {
            void* horse_link = detail::addOffset(rawPtr(mNpcActor), 0xaec);
            if (botw::abi::call<u32>(0x0378da88u, horse_link) != 0u) {
                botw::GuestLocal<detail::LocalStorage<0xc>> horse_ref;
                resolveActorLink(horse_link, horse_ref.ptr());
                botw::GuestLocal<sead::Vector3f> horse_pos;
                copyActorSubPosBits(horse_ref.ptr(), horse_pos.ptr());
                botw::GuestLocal<sead::Vector3f> actor_pos;
                copyActorPosBits(rawPtr(mActor), actor_pos.ptr());
                const f32 dz = static_cast<f32>(actor_pos->z) - static_cast<f32>(horse_pos->z);
                const f32 dx = static_cast<f32>(actor_pos->x) - static_cast<f32>(horse_pos->x);
                const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
                const f32 half_scale = detail::readGlobal<f32>(0x10132cfcu);
                const f32 inv_len = dist_sq > default_zero
                                        ? invSqrtWithConsts(dist_sq, half_scale,
                                                            detail::readGlobal<f32>(0x10132d00u))
                                        : default_zero;
                const f32 dist = inv_len * dist_sq;
                const f32 threshold =
                    detail::readField<f32>(rawPtr(mWaitHorseReturnDist_s), 0) * half_scale;
                if (dist < threshold) {
                    botw::GuestLocal<ksys::act::ai::InlineParamPack> param_pack;
                    initParamPack(param_pack.ptr());
                    switchDayNightChild(this, param_pack.ptr());
                } else {
                    setDynamicVec3(vcallGetCurrentChild(), horse_pos.ptr(), 0x10132da8u);
                }
                botw::abi::call<void>(0x031f9d70u, horse_ref.ptr(), 2u);
            }
        }
    }

    if (isCurrentChild(this, 0x10132e68u)) {
        botw::abi::call<void>(0x027cdc2cu, this);
    } else {
        botw::abi::call<void>(0x037924b4u, detail::addOffset(this, 0x170));
        if (!(detail::readField<f32>(this, 0x170) > detail::readGlobal<f32>(0x10132d08u))) {
            botw::abi::call<void>(0x027cd114u, this, 0u, default_zero);
            const u32 period_bits = detail::readGlobal<u32>(0x10132c5cu);
            detail::writeField<u32>(this, 0x170, period_bits);
            detail::writeField<u32>(this, 0x174, period_bits);
            detail::writeField<u32>(this, 0x178, reset_bits);
        }
    }

    if ((isCurrentChild(this, 0x10132de4u) || isCurrentChild(this, 0x10132e48u) ||
         isCurrentChild(this, 0x10132e68u)) &&
        botw::abi::call<u32>(0x02b40030u, 1u) == 0u) {
        detail::writeField<u8>(this, 0x8f, 0u);
        detail::writeField<u8>(this, 0x8e, 0u);
        void* travel_data = detail::readPtr(rawPtr(mNpcActor), 0x53c);
        if (travel_data) {
            botw::GuestLocal<sead::Vector3f> actor_pos;
            copyActorPosBits(rawPtr(mActor), actor_pos.ptr());
            const s32 mode = static_cast<s32>(detail::readField<s8>(travel_data, 0x52));
            botw::abi::call<void>(0x033aa248u, travel_data, actor_pos.ptr(), mode);
            detail::vcallAt<void>(travel_data, 0x44, 0x24, 0u, 0u,
                                  detail::readGlobal<f32>(0x10132d04u));
        }
        clearMesTransceiverIfMatch(this);
        changeChildWithTravelPos(this, 0x10132d90u);
    }

    void* travel_tail = detail::readPtr(rawPtr(mNpcActor), 0x53c);
    if (travel_tail) {
        const char* dest_name =
            botw::abi::call<const char*>(0x033aad54u, travel_tail, rawPtr(mActor));
        void* npc_tail = rawPtr(mNpcActor);
        botw::GuestLocal<sead::SafeString> dest_ss(dest_name);
        char* dst_buf = detail::readPtr<char>(npc_tail, 0x688);
        dest_ss->callAssureTermination();
        const char* src_cstr = dest_ss->cstr();
        if (dst_buf != src_cstr) {
            dest_ss->callAssureTermination();
            const u8 term = detail::readGlobal<u8>(0x10263a00u);
            s32 len = calcLengthWithTerm(dest_ss->cstr(), term);
            const s32 buf_size = static_cast<s32>(detail::readField<u32>(npc_tail, 0x690));
            if (len >= buf_size)
                len = buf_size - 1;
            botw::abi::call<void>(0x04004fd0u, dst_buf, src_cstr, static_cast<u32>(len), 0u);
            dst_buf[len] = static_cast<char>(term);
        }
    }
}

bool NPCTravel::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x027cddf4, &NPCTravel::calc_);
BOTW_EXPORT(0x027cc7b4, &NPCTravel::construct);
BOTW_EXPORT(0x027cca64, &NPCTravel::init_);
BOTW_EXPORT(0x027cd2d0, &NPCTravel::enter_);
BOTW_EXPORT(0x027d04bc, &NPCTravel::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027d05b8, &NPCTravel::leave_);
BOTW_EXPORT(0x027cfd24, &NPCTravel::loadParams_);

BOTW_EXPORT(0x027d05bc, &NPCTravel::hasPreDeleteCb);

} // namespace uking::ai
