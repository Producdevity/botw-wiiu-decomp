// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppearMagneForce.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void initVec3Fill(void* base, s32 offset, u32 fill_val) {
    detail::writeField<u32>(base, offset + 0x0, fill_val);
    detail::writeField<u32>(base, offset + 0x4, fill_val);
    detail::writeField<u32>(base, offset + 0x8, fill_val);
}

struct MagneProcLink {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    be<u32> mWord4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(MagneProcLink, 0x0c);

[[maybe_unused]] bool checkMagneDynamicCast(const void* obj, u32 guard_addr, u32 type_addr,
                                            u32 parent_addr) {
    if (detail::readGlobal<u32>(guard_addr) == 0u) {
        detail::writeGlobal<u32>(guard_addr, 1u);
        detail::writeGlobal<u32>(type_addr, parent_addr);
    }
    if (obj == nullptr)
        return false;
    return detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(type_addr)) != 0u;
}

[[maybe_unused]] void releaseMagneEffect(void* self, s32 handle_off, s32 gen_off) {
    void* eff = detail::readPtr(self, handle_off);
    if (eff == nullptr)
        return;
    const u32 gen = detail::readField<u32>(self, gen_off);
    if (detail::readField<u32>(eff, 0x0c) != gen)
        return;
    void* emitter = detail::readPtr(eff, 0x10);
    const void* fmt = detail::globalPtr(0x1001a938u);
    botw::abi::call<void>(0x03b9f470u, emitter, fmt,
                          detail::readField<u32>(detail::readPtr(eff, 0x14), 0));
    void* eff2 = detail::readPtr(self, handle_off);
    botw::abi::call<void>(0x03ba12a8u, emitter, eff2, fmt,
                          detail::readField<u32>(detail::readPtr(eff2, 0x14), 0));
    botw::abi::call<void>(0x03b95ad8u, detail::readPtr(self, handle_off), -1);
}

} // namespace

AppearMagneForce* AppearMagneForce::construct(AppearMagneForce* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AppearMagneForce*>(detail::allocObject(0x1d8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1001acecu);

    for (s32 off = 0x10; off < 0x68; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x1001ab24u);
    initVec3Fill(self, 0x68, f_val);
    initVec3Fill(self, 0x74, f_val);
    detail::writeField<u32>(self, 0x80, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x84, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x88, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x8c, detail::readGlobal<u32>(0x1001ab28u));
    detail::writeField<u32>(self, 0x90, f_val);
    detail::writeField<u32>(self, 0x94, 0u);
    detail::writeField<u32>(self, 0x98, f_val);
    detail::writeField<u8>(self, 0x9c, 0u);
    detail::writeField<u8>(self, 0x9d, 0u);
    detail::writeField<u32>(self, 0xa0, f_val);
    detail::writeField<u32>(self, 0xa4, f_val);
    detail::writeField<u32>(self, 0xa8, f_val);

    void* sub = detail::addOffset(self, 0xac);
    detail::writeField<u32>(sub, 0x00, 0u);
    detail::writeField<u32>(sub, 0x04, 0u);
    detail::writeField<u32>(sub, 0x08, 0u);
    detail::writeGuestPtr(sub, 0x0c, 0x1001acc4u);
    detail::writeField<u32>(sub, 0x10, 0u);
    detail::writeField<u8>(sub, 0x14, 0u);

    initVec3Fill(self, 0xc4, f_val);
    detail::writeField<u32>(self, 0xd0, f_val);
    detail::writeField<u8>(self, 0xec, 0u);
    botw::abi::call<void>(0x02dbc3c0u, detail::addOffset(self, 0xf0));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x1cc));
    return self;
}

bool AppearMagneForce::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875e0u, 0x104875dcu, 0x1001a8e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001a898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001a888u>>(type);
}

void AppearMagneForce::loadParams_() {
    getStaticParam(&mMaxMagneForceRange_s, "MaxMagneForceRange");
    getStaticParam(&mMinMagneForceRange_s, "MinMagneForceRange");
    getStaticParam(&mMagneControlSpeed_s, "MagneControlSpeed");
    getStaticParam(&mMagneForceRadius_s, "MagneForceRadius");
    getStaticParam(&mMagneForceDamp_s, "MagneForceDamp");
    getStaticParam(&mMagneForceVelRate_s, "MagneForceVelRate");
    getStaticParam(&mObjectTerror_s, "ObjectTerror");
    getStaticParam(&mMagneShootSpeed_s, "MagneShootSpeed");
    getStaticParam(&mMagneControlRotateSpeed_s, "MagneControlRotateSpeed");
    getStaticParam(&mMagneControlUpDownSpeed_s, "MagneControlUpDownSpeed");
    getStaticParam(&mResistanceSpeedScale_s, "ResistanceSpeedScale");
    getStaticParam(&mMaxMagneHeight_s, "MaxMagneHeight");
    getStaticParam(&mCancelAngle_s, "CancelAngle");
    getStaticParam(&mCancelHeight_s, "CancelHeight");
    getStaticParam(&mCancelAngleFixed_s, "CancelAngleFixed");
    getStaticParam(&mCancelHeightFixed_s, "CancelHeightFixed");
    getStaticParam(&mGyroUpDownSpeed_s, "GyroUpDownSpeed");
    getStaticParam(&mGyroRotateSpeed_s, "GyroRotateSpeed");
}

bool AppearMagneForce::init_(sead::Heap* heap) {
    (void)heap;
    detail::writePtr(this, 0xbc, detail::fieldPtr(this, 0x68));
    return true;
}

void AppearMagneForce::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0xc0, 0u);
    void* mgr = detail::readGlobalPtr(0x10467be0u);
    const f32 f31 = detail::readGlobal<f32>(0x1001ab24u);
    if (mgr != nullptr) {
        detail::writeField<u32>(mgr, 0x2b4, 0u);
        botw::abi::call<void>(0x02e2a000u, mgr);
        botw::abi::call<void>(0x02e2a240u, mgr,
                              static_cast<f32>(*detail::ptrOf(mMaxMagneForceRange_s)));
        botw::abi::call<void>(0x02e2a314u, mgr, detail::ptrOf(mActor));
        botw::abi::call<void>(0x02e2a428u, mgr, f31);
        botw::GuestLocal<sead::Vector3f> pos{};
        botw::abi::call<void>(0x02e2a5a4u, pos.ptr(), mgr);
        detail::writeField<f32>(this, 0xe0, static_cast<f32>(pos->x));
        detail::writeField<f32>(this, 0xe4, static_cast<f32>(pos->y));
        detail::writeField<f32>(this, 0xe8, static_cast<f32>(pos->z));
        detail::writeField<u8>(this, 0x9d, detail::readField<u8>(mgr, 0x2c1));
    }

    const u64 eff =
        botw::abi::call<u64>(0x031abb78u, detail::ptrOf(mActor), detail::globalPtr(0x1001ab2cu));
    detail::writeField<f32>(this, 0x78, f31);
    detail::writeField<f32>(this, 0x98, f31);
    detail::writeField<u8>(this, 0x9c, 0u);
    detail::writeField<f32>(this, 0x7c, f31);
    detail::writeField<f32>(this, 0xcc, f31);
    detail::writeField<f32>(this, 0xd0, f31);
    detail::writeField<f32>(this, 0xa0, f31);
    detail::writeField<f32>(this, 0xc8, f31);
    detail::writeField<f32>(this, 0x74, f31);
    detail::writeField<f32>(this, 0xa4, f31);
    detail::writeField<f32>(this, 0xc4, f31);
    detail::writeField<u32>(this, 0x5c, static_cast<u32>(eff));
    detail::writeField<u32>(this, 0x58, static_cast<u32>(eff >> 32));
    detail::writeField<f32>(this, 0xa8, f31);
    botw::abi::call<void>(0x02e2a5c8u, detail::readGlobalPtr(0x10467be0u));

    void* actor = detail::ptrOf(mActor);
    if (checkMagneDynamicCast(actor, 0x1048678cu, 0x10486790u, 0x1001a900u)) {
        if (void* sub7d0 = detail::readPtr(actor, 0x7d0); sub7d0 != nullptr) {
            botw::abi::call<void>(0x02ae05e4u, sub7d0, detail::fieldPtr(this, 0xac));
        }
    }

    botw::GuestLocal<MagneProcLink> cam{};
    cam->mFlag8 = 0u;
    cam->mFlag0 = 0u;
    cam->mWord4 = 0u;
    botw::abi::call<void>(0x02d41c94u, cam.ptr());
    if (mgr != nullptr && botw::abi::call<u32>(0x02e2a59cu, mgr) != 0u) {
        botw::GuestLocal<sead::Vector3f> pos2{};
        botw::abi::call<void>(0x02e2a5a4u, pos2.ptr(), mgr);
        detail::writeField<f32>(this, 0xd4, static_cast<f32>(pos2->x));
        detail::writeField<f32>(this, 0xdc, static_cast<f32>(pos2->z));
        detail::writeField<f32>(this, 0xd8, static_cast<f32>(pos2->y));
        botw::abi::call<void>(0x0378dc60u, detail::fieldPtr(this, 0x1cc),
                              detail::fieldPtr(mgr, 0xa0));
        void* cam_pos = botw::abi::call<void*>(0x02d39084u, cam.ptr());
        detail::writeField<f32>(this, 0x80, detail::readField<f32>(cam_pos, 0));
        detail::writeField<f32>(this, 0x84, detail::readField<f32>(cam_pos, 4));
        detail::writeField<f32>(this, 0x88, detail::readField<f32>(cam_pos, 8));
    } else {
        void* dir = botw::abi::call<void*>(0x02d3918cu, cam.ptr());
        const f32 range = static_cast<f32>(*detail::ptrOf(mMaxMagneForceRange_s));
        const f32 sx = detail::readField<f32>(dir, 0) * range;
        const f32 sy = detail::readField<f32>(dir, 4) * range;
        const f32 sz = detail::readField<f32>(dir, 8) * range;
        void* cam_pos = botw::abi::call<void*>(0x02d39084u, cam.ptr());
        detail::writeField<f32>(this, 0xd4, detail::readField<f32>(cam_pos, 0) + sx);
        detail::writeField<f32>(this, 0xd8, detail::readField<f32>(cam_pos, 4) + sy);
        detail::writeField<f32>(this, 0xdc, detail::readField<f32>(cam_pos, 8) + sz);
        botw::abi::call<void>(0x0378da14u, detail::fieldPtr(this, 0x1cc));
        void* cam_pos2 = botw::abi::call<void*>(0x02d39084u, cam.ptr());
        detail::writeField<f32>(this, 0x80, detail::readField<f32>(cam_pos2, 0));
        detail::writeField<f32>(this, 0x84, detail::readField<f32>(cam_pos2, 4));
        detail::writeField<f32>(this, 0x88, detail::readField<f32>(cam_pos2, 8));
    }
    mFlags.setDirect(static_cast<u8>(mFlags.getDirect() | 4u));
    botw::abi::call<void>(0x031f9d70u, cam.ptr(), 2u);
}

void AppearMagneForce::leave_() {
    if (void* mgr = detail::readGlobalPtr(0x10467be0u); mgr != nullptr) {
        botw::GuestLocal<MagneProcLink> link{};
        link->mFlag0 = 0u;
        link->mWord4 = 0u;
        link->mFlag8 = 0u;
        botw::abi::call<void>(0x02e2985cu, mgr, link.ptr());
        botw::GuestLocal<be<u32>> msg_type(0x080000b4u);
        void* handle = botw::abi::call<void*>(0x030e0414u, link.ptr());
        botw::abi::call<void>(0x03799f3cu, detail::ptrOf(mActor), handle, msg_type.ptr(), 0u, 1u);
        botw::abi::call<void>(0x02e2a00cu, mgr);
        botw::abi::call<void>(0x02e2a320u, mgr);
        botw::abi::call<void>(0x02e2a77cu, mgr);
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
    }

    releaseMagneEffect(this, 0x58, 0x5c);
    releaseMagneEffect(this, 0x60, 0x64);
    detail::writeField<u8>(this, 0xc0, 0u);

    void* actor = detail::ptrOf(mActor);
    if (checkMagneDynamicCast(actor, 0x1048678cu, 0x10486790u, 0x1001a900u)) {
        if (void* sub7d0 = detail::readPtr(actor, 0x7d0); sub7d0 != nullptr) {
            botw::abi::call<void>(0x02ae04a4u, sub7d0, detail::fieldPtr(this, 0xac));
        }
    }
    mFlags.setDirect(static_cast<u8>(mFlags.getDirect() & ~4u));
}

void AppearMagneForce::calc_() {
    void* mgr = detail::readGlobalPtr(0x10467be0u);
    if (detail::readField<u8>(this, 0x9d) != 0u) {
        botw::abi::call<void>(0x02e2a178u, mgr);
        return;
    }

    detail::writeField<u8>(this, 0xc0, 0u);
    if (botw::abi::call<u32>(0x02e29840u, mgr) != 0u) {
        botw::abi::call<void>(0x020d72d0u, this);
    } else if (detail::readField<u8>(this, 0x9c) == 0u) {
        botw::abi::call<void>(0x020d7a2cu, this);
    } else {
        botw::abi::call<void>(0x02e2a178u, mgr);
    }

    botw::abi::call<void>(0x02e2a240u, mgr,
                          static_cast<f32>(*detail::ptrOf(mMaxMagneForceRange_s)));
    botw::abi::call<void>(0x02e2a1b8u, mgr, static_cast<f32>(*detail::ptrOf(mMagneForceRadius_s)),
                          detail::fieldPtr(this, 0x68));
    botw::GuestLocal<std::array<be<u32>, 2>> damp_vel{};
    (*damp_vel)[0] = detail::readField<u32>(detail::ptrOf(mMagneForceDamp_s), 0);
    (*damp_vel)[1] = detail::readField<u32>(detail::ptrOf(mMagneForceVelRate_s), 0);
    botw::abi::call<void>(0x02e2a224u, mgr, damp_vel.ptr());
    botw::abi::call<void>(0x02e2a258u, mgr, static_cast<f32>(*detail::ptrOf(mObjectTerror_s)));

    if (botw::abi::call<u32>(0x02ddf560u) != 0u) {
        botw::abi::call<void>(0x02e2a178u, mgr);
        releaseMagneEffect(this, 0x58, 0x5c);
    }

    botw::GuestLocal<MagneProcLink> link{};
    link->mFlag0 = 0u;
    link->mFlag8 = 0u;
    link->mWord4 = 0u;
    botw::abi::call<void>(0x02d41c94u, link.ptr());
    if (static_cast<u32>(link->mWord4) != 0u) {
        if (botw::abi::call<u32>(0x02d3e93cu, link.ptr()) != 0u) {
            botw::abi::call<void>(0x02e2a77cu, mgr);
            detail::writeField<u8>(this, 0xc0, 0u);
        }
        void* cam_pos = botw::abi::call<void*>(0x02d39084u, link.ptr());
        detail::writeField<u32>(this, 0x80, detail::readField<u32>(cam_pos, 0));
        detail::writeField<u32>(this, 0x84, detail::readField<u32>(cam_pos, 4));
        detail::writeField<u32>(this, 0x88, detail::readField<u32>(cam_pos, 8));
    }
    botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
}

BOTW_EXPORT(0x020d5f58, &AppearMagneForce::construct);
BOTW_EXPORT(0x020d6214, &AppearMagneForce::init_);
BOTW_EXPORT(0x020d6224, &AppearMagneForce::enter_);
BOTW_EXPORT(0x020d8530, &AppearMagneForce::calc_);
BOTW_EXPORT(0x020d87d4, &AppearMagneForce::leave_);
BOTW_EXPORT(0x020d99b0, &AppearMagneForce::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020d89ec, &AppearMagneForce::loadParams_);

} // namespace uking::action
