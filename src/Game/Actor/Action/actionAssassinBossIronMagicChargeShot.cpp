// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAssassinBossIronMagicChargeShot.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct FixedString32 {
    be<u32> string_top;
    be<u32> vtable;
    be<s32> buffer_size;
    u8 buffer[32];
};

} // namespace

void AssassinBossIronMagicChargeShot::destroy(AssassinBossIronMagicChargeShot* self, u32 flags) {
    if (self == nullptr)
        return;

    detail::writeField<u32>(self, 0x0c, 0x1001e448u);

    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x1001e3c0u);
    }

    void* actor = detail::ptrOf(self->mActor);
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) != 0u) {
        botw::GuestLocal<FixedString32> name;
        detail::writePtr(&*name, 0x0, detail::fieldPtr(&*name, 0x0c));
        name->vtable = 0x10263950u;
        name->buffer_size = 32;
        botw::abi::call<void>(0x030b0fbcu, &*name);
        detail::writeField<u8>(detail::readPtr(&*name, 0x0), 0x0,
                               detail::readGlobal<u8>(0x10263a00u));
        name->vtable = 0x1001e318u;

        for (s32 i = 0; i < detail::readField<s32>(detail::ptrOf(self->mIronBallNum_s), 0x0); ++i) {
            detail::vcallAt<void>(detail::fieldPtr(self, 0x1c), 0x4, 0x1c);
            botw::abi::call<void>(0x030b0e10u, &*name, detail::globalPtr(0x1001e3d0u),
                                  detail::readPtr(self, 0x1c), i);
            botw::abi::call<void>(0x03126cb0u, detail::fieldPtr(actor, 0xbf0), &*name);
        }
    }

    void* elem_buf = detail::readPtr(self, 0x28);
    if (elem_buf != nullptr) {
        s32 count = detail::readField<s32>(self, 0x24);
        for (s32 i = 0; i < count; ++i) {
            void* elem = detail::fieldPtr(elem_buf, i * 92);
            detail::vcallAt<void>(elem, 0x0c, 0x0c, 2u);
            count = detail::readField<s32>(self, 0x24);
            elem_buf = detail::readPtr(self, 0x28);
        }
        void* heap = botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u),
                                            detail::readPtr(self, 0x28));
        detail::vcallAt<void>(heap, 0x0c, 0x3c, detail::readPtr(self, 0x28));
        detail::writeField<u32>(self, 0x24, 0u);
        detail::writePtr(self, 0x28, nullptr);
    }

    if (detail::readPtr(self, 0x30) != nullptr) {
        void* heap = botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u),
                                            detail::readPtr(self, 0x30));
        detail::vcallAt<void>(heap, 0x0c, 0x3c, detail::readPtr(self, 0x30));
        detail::writeField<u32>(self, 0x2c, 0u);
        detail::writePtr(self, 0x30, nullptr);
    }

    botw::abi::call<void>(0x030eb73cu, detail::fieldPtr(self, 0x4), 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void AssassinBossIronMagicChargeShot::loadParams_() {
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mIronBallPartsName_s, "IronBallPartsName");
    getStaticParam(&mLevel2AttackLifeRatio_s, "Level2AttackLifeRatio");
}

void AssassinBossIronMagicChargeShot::leave_() {}

bool AssassinBossIronMagicChargeShot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487734u, 0x10487738u, 0x1001e390u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001e2d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001e2c8u>>(type);
}

BOTW_EXPORT(0x020f0cd4, &AssassinBossIronMagicChargeShot::destroy);
BOTW_EXPORT(0x020f1950, &AssassinBossIronMagicChargeShot::loadParams_);

BOTW_EXPORT(0x020f194c, &AssassinBossIronMagicChargeShot::leave_);
BOTW_EXPORT(0x020f1f08, &AssassinBossIronMagicChargeShot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
