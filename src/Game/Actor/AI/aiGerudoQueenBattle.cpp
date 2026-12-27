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

struct GerudoSpawnPack {
    be<u32> header{};
    u8 inner[0xc4]{};
    gptr<const char> tail_str{};
};
BOTW_CHECK_SIZE(GerudoSpawnPack, 0xcc);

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

bool GerudoQueenBattle::init_(sead::Heap* heap) {
    const u32 global_obj = botw::global_at<be<u32>, 0x104809b8u>();
    const u32 alloc_res =
        botw::abi::call<u32>(0x0308e5b4u, ptrFromGuest<void>(global_obj + 0x15cu), heap, 4u);
    if (alloc_res == 0u) {
        fieldAt<be<u32>>(this, 0xe4u) = 0u;
        botw::abi::call<void>(0x02b2c200u, nullptr);
    } else {
        const u32 base = alloc_res + static_cast<u32>(botw::global_at<be<u32>, 0x104809b8u>());
        void* arr = botw::abi::call<void*>(0x0420cb94u, ptrFromGuest<void>(base), 3u, 0x74u,
                                           0x0312496cu, 0u);
        fieldAt<gptr<void>>(this, 0xe4u) = arr;
        botw::abi::call<void>(0x02b2c200u, arr);
    }

    for (u32 i = 0; i < 3u; ++i) {
        const u32 elem_addr = static_cast<u32>(fieldAt<be<u32>>(this, 0xe4u)) + i * 0x74u;
        botw::abi::call<void>(0x0379888cu, rawPtr(mActor), ptrFromGuest<void>(elem_addr), 0u);
    }

    botw::abi::call<void>(0x02b2c298u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x330u)),
                          rawPtr(fieldAt<gptr<void>>(this, 0xe4u)), 1u);
    auto& actor_flags = fieldAt<be<u32>>(rawPtr(mActor), 0x364u);
    actor_flags = static_cast<u32>(actor_flags) | 0x2000u;

    if (botw::abi::call<u32>(0x0294ba8cu) == 0u) {
        botw::GuestLocal<GerudoSpawnPack> pack;
        pack->header = 0u;
        pack->tail_str = rodataStr<0x100fff80u>("");
        botw::abi::call<void>(0x031f9818u, pack->inner);

        botw::GuestLocal<sead::Vector3f> scale;
        const u32 scale_xz = botw::global_at<be<u32>, 0x1010001cu>();
        const u32 scale_y = botw::global_at<be<u32>, 0x1010002cu>();
        fieldAt<be<u32>>(scale.ptr(), 0x0u) = scale_xz;
        fieldAt<be<u32>>(scale.ptr(), 0x4u) = scale_y;
        fieldAt<be<u32>>(scale.ptr(), 0x8u) = scale_xz;
        botw::GuestLocal<sead::SafeString> key_scale(sead::SafeString::fromGuestAddr(0x10100038u));
        botw::abi::call<void>(0x031f9870u, pack->inner, scale.ptr(), key_scale.ptr(), 12u, 4u);

        botw::GuestLocal<sead::Vector3f> pos;
        const void* actor = rawPtr(mActor);
        fieldAt<be<u32>>(pos.ptr(), 0x0u) = fieldAt<be<u32>>(actor, 0x204u);
        fieldAt<be<u32>>(pos.ptr(), 0x4u) = fieldAt<be<u32>>(actor, 0x214u);
        fieldAt<be<u32>>(pos.ptr(), 0x8u) = fieldAt<be<u32>>(actor, 0x224u);
        botw::GuestLocal<sead::SafeString> key_pos(sead::SafeString::fromGuestAddr(0x1010003bu));
        botw::abi::call<void>(0x031f9870u, pack->inner, pos.ptr(), key_pos.ptr(), 12u, 4u);

        botw::GuestLocal<sead::SafeString> key_name(sead::SafeString::fromGuestAddr(0x10100034u));
        botw::GuestLocal<sead::SafeString> actor_name(sead::SafeString::fromGuestAddr(0x10100050u));
        actor_name->callAssureTermination();
        const char* const name_str = actor_name->cstr();
        actor_name->callAssureTermination();
        const u8 term = botw::global_at<u8, 0x10263a00u>();
        s32 len = 0;
        const char* p = actor_name->cstr();
        while (static_cast<u8>(*p) != term) {
            ++len;
            ++p;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        }
        botw::abi::call<void>(0x031f9870u, pack->inner, name_str, key_name.ptr(),
                              static_cast<u32>(len + 1), 5u);

        void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
        void* ctx = rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>());
        void* sub_ctx = rawPtr(fieldAt<gptr<void>>(ctx, 0x10u));
        void* spawned = botw::abi::call<void*>(0x037b5cb8u, mgr, rodataStr<0x10100040u>(""),
                                               sub_ctx, pack.ptr(), 1u, 0u);
        botw::abi::call<void>(0x0378dce8u, &fieldAt<u8>(this, 0x2cu), spawned, 0u);
        if (botw::abi::call<u32>(0x0378da88u, &fieldAt<u8>(this, 0x2cu)) == 0u) {
            return false;
        }
    }

    void* cloth = botw::abi::call<void*>(0x03362fccu,
                                         rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x3a0u)), heap);
    fieldAt<gptr<void>>(this, 0x50u) = cloth;
    return cloth != nullptr;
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
BOTW_EXPORT(0x0264e6ac, &GerudoQueenBattle::init_);
BOTW_EXPORT(0x0264f288, &GerudoQueenBattle::enter_);
BOTW_EXPORT(0x0265012c, &GerudoQueenBattle::loadParams_);
BOTW_EXPORT(0x02650ad4, &GerudoQueenBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
