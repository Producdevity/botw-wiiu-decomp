// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTumble.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct TumbleActorView {
    BOTW_PAD(0x00, 0x20c);
    be<f32> mUpY{};
};
BOTW_CHECK_OFFSET(TumbleActorView, mUpY, 0x20c);

void writeVec3Words(void* base, s32 offset, u32 x, u32 y, u32 z) {
    detail::writeField<u32>(base, offset, x);
    detail::writeField<u32>(base, offset + 4, y);
    detail::writeField<u32>(base, offset + 8, z);
}

} // namespace

Tumble* Tumble::construct(Tumble* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<Tumble*>(detail::allocObject(0xdcu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b3c88u);

    const u32 val_3c00 = detail::readGlobal<u32>(0x100b3c00u);
    const u32 val_3c04 = detail::readGlobal<u32>(0x100b3c04u);
    botw::GuestLocal<be<u32>> init_val(val_3c00);
    botw::abi::call<void>(0x03793f74u, detail::addOffset(self, 0x10), init_val.ptr());
    botw::abi::call<void>(0x0379393cu, detail::addOffset(self, 0x1c));

    writeVec3Words(self, 0x40, val_3c00, val_3c00, val_3c04);
    writeVec3Words(self, 0x4c, val_3c00, val_3c00, val_3c04);

    for (s32 off = 0x58; off < 0x68; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x68, 0x101b1cccu);

    writeVec3Words(self, 0x6c, val_3c00, val_3c00, val_3c00);

    const u32 ps0 = detail::readGlobal<u32>(0x100b3b80u);
    const u32 ps1 = detail::readGlobal<u32>(0x100b3b84u);
    for (s32 off = 0x78; off < 0x98; off += 8) {
        detail::writeField<u32>(self, off, ps0);
        detail::writeField<u32>(self, off + 4, ps1);
    }
    detail::writeField<u32>(self, 0x98, val_3c00);

    writeVec3Words(self, 0x9c, val_3c00, val_3c00, val_3c00);
    writeVec3Words(self, 0xa8, val_3c00, val_3c00, val_3c00);
    detail::writeField<u32>(self, 0xb4, val_3c00);

    for (s32 off = 0xb8; off < 0xcc; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeField<u32>(self, 0xcc, 0xffffffffu);
    writeVec3Words(self, 0xd0, val_3c00, val_3c00, val_3c00);
    return self;
}

bool Tumble::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad34u, 0x1048ad38u, 0x100b3be0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3b98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b3b88u>>(type);
}

void Tumble::calc_() {
    const u32 state = static_cast<u32>(mState);
    if (state == 0u) {
        botw::abi::call<void>(0x03793fccu, &mLinearSpeed);
        botw::abi::call<void>(0x03793ad8u, &mAngularVel);
        if (auto* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
            const f32 scale = detail::readGlobal<f32>(0x100b3c34u);
            botw::abi::call<void>(0x03448b44u, phys, static_cast<f32>(mLinearSpeed) * scale);
            botw::GuestLocal<sead::Vector3f> ang;
            ang->x = static_cast<f32>(mAngularVel.x) * scale;
            ang->y = static_cast<f32>(mAngularVel.y) * scale;
            ang->z = static_cast<f32>(mAngularVel.z) * scale;
            botw::abi::call<void>(0x0344afc8u, phys, ang.ptr());
        }
        const auto* actor = reinterpret_cast<const TumbleActorView*>(detail::ptrOf(mActor));
        const f32 angle = botw::abi::call<f32>(0x04211114u, static_cast<f32>(actor->mUpY));
        if (angle >= static_cast<f32>(*detail::ptrOf(mStopThreshold_s))) {
            mState = 1u;
            botw::abi::call<void>(0x024302c4u, this);
        }
    } else if (state == 1u) {
        botw::abi::call<void>(0x0243022cu, this, detail::globalPtr(0x104c6d50u));
        botw::abi::call<void>(0x02430380u, this);
        if (static_cast<f32>(mTimer4c) > detail::readGlobal<f32>(0x100b3c38u)) {
            botw::abi::call<void>(0x037924b4u, &mTimer4c);
        } else {
            detail::setFinished(this);
        }
    }
}

void Tumble::leave_() { botw::abi::tail_call<void>(0x0294f828u, detail::ptrOf(mActor), mSub58); }

BOTW_EXPORT(0x0242fd20, &Tumble::construct);
BOTW_EXPORT(0x024304c0, &Tumble::calc_);
BOTW_EXPORT(0x02430664, &Tumble::leave_);
BOTW_EXPORT(0x0243085c, &Tumble::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
