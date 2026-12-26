// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGerudoQueenBattle.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100fff70u>;
using NpcTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x100fffa0u>;

struct ActorAcquireHandle {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};

void copyMatrix34fIdent(void* base, s32 offset) {
    for (u32 i = 0; i < 12u; ++i) {
        detail::writeField<u32>(base, offset + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }
}

void fillVec3(void* base, s32 offset, u32 val) {
    for (s32 i = 0; i < 3; ++i)
        detail::writeField<u32>(base, offset + i * 4, val);
}

} // namespace

GerudoQueenBattle* GerudoQueenBattle::construct(GerudoQueenBattle* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<GerudoQueenBattle*>(detail::allocObject(0xe8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x101001e0u);

    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u32>(self, 0x28, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x2c));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x38));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x44));

    detail::writeField<u32>(self, 0x50, 0u);
    detail::writeField<u8>(self, 0x54, 0u);
    detail::writeField<u8>(self, 0x55, 0u);
    copyMatrix34fIdent(self, 0x58);
    copyMatrix34fIdent(self, 0x88);

    const u32 vec_xy = detail::readGlobal<u32>(0x1010001cu);
    const u32 vec_z = detail::readGlobal<u32>(0x10100030u);
    detail::writeField<u32>(self, 0xb8, vec_xy);
    detail::writeField<u32>(self, 0xbc, vec_xy);
    detail::writeField<u32>(self, 0xc0, vec_z);
    detail::writeField<u8>(self, 0xc4, 0u);
    detail::writeField<u32>(self, 0xc8, 0u);

    const u32 u_val = detail::readGlobal<u32>(0x10100020u);
    fillVec3(self, 0xcc, u_val);
    fillVec3(self, 0xd8, u_val);
    detail::writeField<u32>(self, 0xe4, 0u);
    return self;
}

bool GerudoQueenBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048903cu, 0x1048c1c0u, 0x100fff60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ffee8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ffed8u>>(type);
}

void GerudoQueenBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c244u>())) {
        botw::abi::call<void>(0x0264ed54u, this, mgr);
        botw::abi::call<void>(0x0264f170u, this, mgr);
    }

    auto* self_bytes = static_cast<u8*>(static_cast<void*>(this));
    auto* actor_bytes = static_cast<u8*>(static_cast<void*>(rawPtr(mActor)));
    botw::abi::call<void>(0x03c6fe5cu, actor_bytes + 0x1F8u, self_bytes + 0x58u);

    if (void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)))
        botw::abi::call<void>(0x0344e6a0u, phys, self_bytes + 0x88u);

    void* rider = botw::abi::call<void*>(0x0378af4cu, rawPtr(mActor));
    if (void* casted_rider = dynamicCast<ActorTypeNode>(rider, 0xE8u)) {
        if (!botw::abi::call<bool>(0x0378da58u, self_bytes + 0x2Cu, casted_rider)) {
            botw::abi::call<void>(0x0378b19cu, rawPtr(mActor), 0);
            botw::abi::call<void>(0x0378a374u, casted_rider, 0);
        }
    }

    botw::GuestLocal<ActorAcquireHandle> handle;
    if (fieldAt<be<s32>>(this, 0x30u) == -1) {
        botw::abi::call<void*>(0x031f9dc0u, handle.ptr(), nullptr);
    } else {
        void* mgr = rawPtr(fieldAt<gptr<void>>(this, 0x2Cu));
        void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
        void* target = botw::abi::call<void*>(0x0378d8dcu, mgr,
                                              static_cast<u32>(fieldAt<be<u32>>(this, 0x30u)),
                                              fieldAt<u8>(this, 0x34u));
        if (target) {
            void* casted = dynamicCast<ActorTypeNode>(target, 0xE8u);
            botw::abi::call<void*>(0x031f9dc0u, handle.ptr(), casted);
        }
        if (lock)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    botw::abi::call<void>(0x030e5958u, handle.ptr(), rawPtr(mActor), 0);
    botw::abi::call<void>(0x030e88a0u, handle.ptr(), rawPtr(mActor));

    void* sub80 = rawPtr(fieldAt<gptr<void>>(this, 0x50u));
    fieldAt<gptr<ksys::act::Actor>>(sub80, 0x04u) = mActor;

    botw::GuestCString safety_cs("SafetyZone");
    const u64 elink_handle = botw::abi::call<u64>(0x031abb78u, rawPtr(mActor), safety_cs.cstr());
    fieldAt<be<u32>>(this, 0x24u) = static_cast<u32>(elink_handle >> 32);
    fieldAt<be<u32>>(this, 0x28u) = static_cast<u32>(elink_handle & 0xFFFFFFFFu);

    if (void* sub944 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x3B0u)))
        fieldAt<be<u16>>(sub944, 0x26u) = fieldAt<be<u16>>(sub944, 0x26u) | 1u;

    fieldAt<be<f32>>(this, 0xB8u) = 1.0f;
    fieldAt<be<f32>>(this, 0xBCu) = 1.0f;
    fieldAt<be<f32>>(this, 0xC0u) = 0.2f;
    const f32 retire = *mRetireFrame_s;
    fieldAt<be<bool>>(this, 0x54u) = false;
    fieldAt<be<f32>>(this, 0xD8u) = retire;
    fieldAt<be<f32>>(this, 0xDCu) = retire;
    fieldAt<be<f32>>(this, 0xE0u) = -1.0f;
    fieldAt<be<bool>>(this, 0x55u) = false;

    botw::abi::call<void>(0x0339a0c4u, rawPtr(mActor));
    if (void* npc = dynamicCast<NpcTypeNode>(rawPtr(mActor), 0xE8u))
        fieldAt<be<u32>>(npc, 0xB94u) = 0u;

    botw::abi::call<void>(0x0264f278u, this);
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
}

void GerudoQueenBattle::loadParams_() { getStaticParam(&mRetireFrame_s, "RetireFrame"); }

BOTW_EXPORT(0x0264e2b0, &GerudoQueenBattle::construct);
BOTW_EXPORT(0x0264f288, &GerudoQueenBattle::enter_);
BOTW_EXPORT(0x0265012c, &GerudoQueenBattle::loadParams_);
BOTW_EXPORT(0x02650ad4, &GerudoQueenBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
