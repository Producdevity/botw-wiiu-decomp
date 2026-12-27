// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/messageHelpers.h"

namespace uking::action {

namespace {

using CameraActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101b6590u>;

struct CameraActorRef {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> val4{};
    u8 flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(CameraActorRef, 0x0c);

void acquireActorRefFromLink(void* link_ptr, void* ref_ptr) {
    const s32 idx = detail::readField<s32>(link_ptr, 0x04);
    if (idx == -1) {
        botw::abi::call<void*>(0x031f9dc0u, ref_ptr, static_cast<void*>(nullptr));
        return;
    }

    void* mgr = detail::readPtr(link_ptr, 0x00);
    void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
    const u8 flag = detail::readField<u8>(link_ptr, 0x08);
    mgr = detail::readPtr(link_ptr, 0x00);
    void* raw_target = botw::abi::call<void*>(0x0378d8dcu, mgr, idx, static_cast<u32>(flag));
    if (raw_target != nullptr) {
        const auto* type = CameraActorTypeNode::get();
        void* casted = detail::vcallAt<bool>(raw_target, 0xe8, 0x0c, type) ? raw_target : nullptr;
        botw::abi::call<void*>(0x031f9dc0u, ref_ptr, casted);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);
}

void copyMatrix34fIdent(void* base, s32 offset) {
    for (u32 i = 0; i < 12u; ++i) {
        detail::writeField<u32>(base, offset + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }
}

void initAngleVec3(void* base, s32 offset, f32 f_val) {
    detail::writeField<f32>(base, offset + 0x0, f_val);
    detail::writeField<f32>(base, offset + 0x4,
                            botw::abi::call<f32>(0x02e5527cu, static_cast<f64>(f_val)));
    detail::writeField<f32>(base, offset + 0x8,
                            botw::abi::call<f32>(0x02e5527cu, static_cast<f64>(f_val)));
}

} // namespace

CameraEventMove* CameraEventMove::construct(CameraEventMove* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<CameraEventMove*>(detail::allocObject(0x21cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02ba8bf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x101b672cu);
    detail::writeGuestPtr(self, 0x14, 0x101b671cu);

    botw::abi::call<void>(0x02e53680u, detail::fieldPtr(self, 0x28));
    botw::abi::call<void>(0x02e53680u, detail::fieldPtr(self, 0x60));
    botw::abi::call<void>(0x02e53680u, detail::fieldPtr(self, 0x98));
    botw::abi::call<void>(0x0378dca0u, detail::fieldPtr(self, 0xd0));
    botw::abi::call<void>(0x0378dca0u, detail::fieldPtr(self, 0xdc));

    copyMatrix34fIdent(self, 0xe8);
    copyMatrix34fIdent(self, 0x118);
    for (u32 i = 0; i < 3u; ++i) {
        detail::writeField<u32>(self, 0x148 + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549dd0u + i * 4u));
    }
    copyMatrix34fIdent(self, 0x154);

    const u32 u_val = detail::readGlobal<u32>(0x101b65d0u);
    const f32 f_val = detail::readGlobal<f32>(0x101b65d4u);
    detail::writeField<u32>(self, 0x184, 0u);
    detail::writeField<u32>(self, 0x188, u_val);
    initAngleVec3(self, 0x18c, f_val);
    initAngleVec3(self, 0x198, f_val);
    detail::writeField<f32>(self, 0x1a4, f_val);

    botw::abi::call<void>(0x02c11290u, detail::fieldPtr(self, 0x1a8));
    for (s32 off = 0x1c0; off <= 0x1dc; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x1e0, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1e4, 0x10263910u);
    for (s32 off = 0x1e8; off <= 0x210; off += 4)
        detail::writeField<u32>(self, off, 0u);

    detail::writeField<u8>(self, 0x214, 0u);
    detail::writeField<u8>(self, 0x215, 0u);
    detail::writeField<u8>(self, 0x216, 0u);
    detail::writeField<u8>(self, 0x217, 2u);
    detail::writeField<u8>(self, 0x218, 1u);
    detail::writeField<u8>(self, 0x219, 1u);
    return self;
}

bool CameraEventMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc30u, 0x10490594u, 0x101b65c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf8u, 0x10490558u, 0x101b65b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101b65a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b6580u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b6570u>>(type);
}

bool CameraEventMove::handleMessage_(const ksys::Message* message) {
    if (!message || uking::actor::getMessageType(message) != 0x08800006u)
        return false;

    botw::GuestLocal<CameraActorRef> actor_ref1{};
    actor_ref1->flag0 = 0u;
    actor_ref1->val4 = 0u;
    actor_ref1->flag8 = 0u;
    acquireActorRefFromLink(detail::fieldPtr(this, 0xd0), actor_ref1.ptr());
    void* mtx_a = botw::abi::call<void*>(0x030e3a9cu, actor_ref1.ptr());
    botw::abi::call<void>(0x03c6fe5cu, mtx_a, detail::fieldPtr(this, 0xe8));

    botw::GuestLocal<detail::LocalStorage<0x30u>> mtx_tmp;
    for (u32 i = 0u; i < 12u; ++i) {
        detail::writeField<u32>(mtx_tmp.ptr(), static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }

    u32 mode_184 = 2u;
    u32 val_188 = detail::readGlobal<u32>(0x101b65d0u);
    if (detail::readField<u8>(detail::readPtr(this, 0x1e0), 0) !=
            detail::readGlobal<u8>(0x10263a00u) &&
        botw::abi::call<u32>(0x030e5e08u, actor_ref1.ptr(), mtx_tmp.ptr(),
                             detail::fieldPtr(this, 0x1e0)) != 0u) {
        botw::abi::call<void>(0x03c6fe5cu, mtx_tmp.ptr(), detail::fieldPtr(this, 0x154));
        mode_184 = detail::readField<u32>(detail::readPtr(this, 0x1c4), 0);
        if (detail::readField<u8>(detail::readPtr(this, 0x1d8), 0) != 0u)
            val_188 = detail::readGlobal<u32>(0x101b65dcu);
    } else {
        botw::abi::call<void>(0x03c6fe5cu, detail::fieldPtr(this, 0xe8),
                              detail::fieldPtr(this, 0x154));
    }
    detail::writeField<u32>(this, 0x184, mode_184);
    detail::writeField<u32>(this, 0x188, val_188);

    if (botw::abi::call<u32>(0x03399700u, actor_ref1.ptr()) != 0u) {
        detail::writeField<u32>(this, 0x150, detail::readField<u32>(this, 0x114));
        detail::writeField<u32>(this, 0x14c, detail::readField<u32>(this, 0x104));
        detail::writeField<u32>(this, 0x148, detail::readField<u32>(this, 0x0f4));
    } else if (botw::abi::call<u32>(0x030e01e4u, actor_ref1.ptr()) != 0u) {
        botw::GuestLocal<CameraActorRef> actor_ref2{};
        actor_ref2->flag0 = 0u;
        actor_ref2->val4 = 0u;
        actor_ref2->flag8 = 0u;
        acquireActorRefFromLink(detail::fieldPtr(this, 0xd0), actor_ref2.ptr());
        const void* pos = botw::abi::call<const void*>(0x02d3c9d4u, actor_ref2.ptr());
        for (u32 i = 0u; i < 3u; ++i) {
            detail::writeField<u32>(this, static_cast<s32>(0x148u + i * 4u),
                                    detail::readField<u32>(pos, static_cast<s32>(i * 4u)));
        }
        botw::abi::call<void>(0x031f9d70u, actor_ref2.ptr(), 2u);
    } else {
        const void* pos = botw::abi::call<const void*>(0x030e3c50u, actor_ref1.ptr());
        for (u32 i = 0u; i < 3u; ++i) {
            detail::writeField<u32>(this, static_cast<s32>(0x148u + i * 4u),
                                    detail::readField<u32>(pos, static_cast<s32>(i * 4u)));
        }
    }

    botw::GuestLocal<CameraActorRef> actor_ref3{};
    actor_ref3->flag0 = 0u;
    actor_ref3->val4 = 0u;
    actor_ref3->flag8 = 0u;
    acquireActorRefFromLink(detail::fieldPtr(this, 0xdc), actor_ref3.ptr());
    void* mtx_b = botw::abi::call<void*>(0x030e3a9cu, actor_ref3.ptr());
    botw::abi::call<void>(0x03c6fe5cu, mtx_b, detail::fieldPtr(this, 0x118));

    detail::writeField<u8>(this, 0x214, static_cast<u8>(detail::readField<u8>(this, 0x214) | 1u));
    botw::abi::call<void>(0x031f9d70u, actor_ref3.ptr(), 2u);
    botw::abi::call<void>(0x031f9d70u, actor_ref1.ptr(), 2u);
    return true;
}

BOTW_EXPORT(0x02baf768, &CameraEventMove::construct);
BOTW_EXPORT(0x02bb2fdc, &CameraEventMove::handleMessage_);
BOTW_EXPORT(0x02bb3d6c, &CameraEventMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
