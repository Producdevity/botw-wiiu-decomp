// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAssassinBossIronBallAttack.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct FixedString32 {
    be<u32> string_top;
    be<u32> vtable;
    be<s32> buffer_size;
    u8 buffer[32];
};

bool isAssassinBossActor(void* actor) {
    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x1001e148u);
    }
    if (actor == nullptr)
        return false;
    return detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) != 0u;
}

void initFixedString32(FixedString32* str) {
    detail::writePtr(str, 0x0, detail::fieldPtr(str, 0x0c));
    str->vtable = 0x10263950u;
    str->buffer_size = 32;
    botw::abi::call<void>(0x030b0fbcu, str);
    detail::writeField<u8>(detail::readPtr(str, 0x0), 0x0, detail::readGlobal<u8>(0x10263a00u));
    str->vtable = 0x1001e0a0u;
}

} // namespace

AssassinBossIronBallAttack* AssassinBossIronBallAttack::construct(AssassinBossIronBallAttack* self,
                                                                  const InitArg* arg) {
    if (!self) {
        self = static_cast<AssassinBossIronBallAttack*>(detail::allocObject(0x34u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1001e1b0u);
    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeField<u32>(self, 0x14, 0u);
    detail::writeField<u32>(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x1c, 0x10263910u);
    for (s32 off = 0x20; off < 0x34; off += 4)
        detail::writeField<u32>(self, off, 0u);
    return self;
}

void AssassinBossIronBallAttack::destroy(AssassinBossIronBallAttack* self, u32 flags) {
    if (self == nullptr)
        return;

    detail::writeField<u32>(self, 0x0c, 0x1001e1b0u);

    void* actor = detail::ptrOf(self->mActor);
    if (isAssassinBossActor(actor)) {
        botw::GuestLocal<FixedString32> name;
        initFixedString32(&*name);
        for (s32 i = 0; i < detail::readField<s32>(detail::ptrOf(self->mIronBallNum_s), 0x0); ++i) {
            detail::vcallAt<void>(detail::fieldPtr(self, 0x18), 0x4, 0x1c);
            botw::abi::call<void>(0x030b0e10u, &*name, detail::globalPtr(0x1001e158u),
                                  detail::readPtr(self, 0x18), i);
            botw::abi::call<void>(0x03126cb0u, detail::fieldPtr(actor, 0xbf0), &*name);
        }
    }

    void* elem_buf = detail::readPtr(self, 0x24);
    if (elem_buf != nullptr) {
        s32 count = detail::readField<s32>(self, 0x20);
        for (s32 i = 0; i < count; ++i) {
            void* elem = detail::fieldPtr(elem_buf, i * 92);
            detail::vcallAt<void>(elem, 0x0c, 0x0c, 2u);
            count = detail::readField<s32>(self, 0x20);
            elem_buf = detail::readPtr(self, 0x24);
        }
        void* heap = botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u),
                                            detail::readPtr(self, 0x24));
        detail::vcallAt<void>(heap, 0x0c, 0x3c, detail::readPtr(self, 0x24));
        detail::writeField<u32>(self, 0x20, 0u);
        detail::writePtr(self, 0x24, nullptr);
    }

    if (detail::readPtr(self, 0x2c) != nullptr) {
        void* heap = botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u),
                                            detail::readPtr(self, 0x2c));
        detail::vcallAt<void>(heap, 0x0c, 0x3c, detail::readPtr(self, 0x2c));
        detail::writeField<u32>(self, 0x28, 0u);
        detail::writePtr(self, 0x2c, nullptr);
    }

    botw::abi::call<void>(0x030eb73cu, detail::fieldPtr(self, 0x4), 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void AssassinBossIronBallAttack::loadParams_() {
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mIronBallPartsName_s, "IronBallPartsName");
}

bool AssassinBossIronBallAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487708u, 0x1048770cu, 0x1001e118u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001e060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001e050u>>(type);
}

void AssassinBossIronBallAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    u32 res_1 = botw::abi::call<u32>(0x024f1a28u, this);
    if (res_1 == 0) {
        botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x100ce76cu), params);
        return;
    }
    botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x100ce764u), params);
}

BOTW_EXPORT(0x020ef940, &AssassinBossIronBallAttack::construct);
BOTW_EXPORT(0x020efa3c, &AssassinBossIronBallAttack::destroy);
BOTW_EXPORT(0x024f1cb0, &AssassinBossIronBallAttack::enter_);
BOTW_EXPORT(0x020f0540, &AssassinBossIronBallAttack::loadParams_);
BOTW_EXPORT(0x020f0ad8, &AssassinBossIronBallAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024f19cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::action
