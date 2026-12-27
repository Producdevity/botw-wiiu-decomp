// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCTravel.h"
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

bool NPCTravel::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x027cc7b4, &NPCTravel::construct);
BOTW_EXPORT(0x027cca64, &NPCTravel::init_);
BOTW_EXPORT(0x027cd2d0, &NPCTravel::enter_);
BOTW_EXPORT(0x027d04bc, &NPCTravel::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027d05b8, &NPCTravel::leave_);
BOTW_EXPORT(0x027cfd24, &NPCTravel::loadParams_);

BOTW_EXPORT(0x027d05bc, &NPCTravel::hasPreDeleteCb);

} // namespace uking::ai
