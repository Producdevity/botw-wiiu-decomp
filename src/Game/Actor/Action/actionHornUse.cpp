// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHornUse.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void copyVec3Global(void* base, s32 offset, u32 global_addr) {
    detail::writeField<u32>(base, offset + 0x0, detail::readGlobal<u32>(global_addr + 0x0u));
    detail::writeField<u32>(base, offset + 0x4, detail::readGlobal<u32>(global_addr + 0x4u));
    detail::writeField<u32>(base, offset + 0x8, detail::readGlobal<u32>(global_addr + 0x8u));
}

} // namespace

HornUse* HornUse::construct(HornUse* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<HornUse*>(detail::allocObject(0x124u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02195564u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006b9e8u);

    for (s32 off = 0x44; off < 0x54; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0x54, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0x58, 0x08000006u);
    detail::writeField<u8>(self, 0x5c, 0u);
    detail::writeGuestPtr(self, 0x60, 0x1006b8e0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x64));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x70));
    detail::writeField<u32>(self, 0x7c, 0x7fffffffu);
    detail::writeField<u32>(self, 0x80, 0u);
    copyVec3Global(self, 0x84, 0x10549dd0u);
    detail::writeField<u8>(self, 0x90, 0u);
    detail::writeField<u32>(self, 0x94, 0u);

    detail::writeField<u32>(self, 0x98, 0u);
    detail::writeGuestPtr(self, 0x9c, 0x1006b938u);
    detail::writeField<u32>(self, 0xa0, actor_addr);
    detail::writeField<u8>(self, 0xa4, 0u);
    botw::abi::call<void>(0x031764d8u, detail::addOffset(self, 0xa8),
                          detail::globalPtr(actor_addr));

    detail::writeField<u32>(self, 0xf4, 0u);
    copyVec3Global(self, 0xf8, 0x10549dd0u);
    copyVec3Global(self, 0x104, 0x10549dd0u);
    detail::writeField<u32>(self, 0x110, 0u);
    detail::writeField<u32>(self, 0x114, 0u);
    detail::writeField<u8>(self, 0x118, 0u);
    detail::writeGuestPtr(self, 0x11c, 0x1006b8b8u);
    detail::writeField<u32>(self, 0x120, detail::readGlobal<u32>(0x1006b990u));
    return self;
}

void HornUse::loadParams_() {
    botw::abi::call<void>(0x021958e4u, this); // uking::action::EquipHornUseBase::loadParams_
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mSpreadTime_s, "SpreadTime");
    getStaticParam(&mTerrorLevel_s, "TerrorLevel");
    getStaticParam(&mNoticeMaskState_s, "NoticeMaskState");
}

bool HornUse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489418u, 0x1048941cu, 0x1006b8f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488284u, 0x10488288u, 0x1006b888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487af8u, 0x10487afcu, 0x1006b878u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x1006b868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1006b858u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006b848u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006b838u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006b828u>>(type);
}

bool HornUse::init_(sead::Heap* heap) {
    constexpr u32 kEquipHornUseBaseInit = 0x02195640u;
    constexpr u32 kInitSphere = 0x03177824u;
    if (botw::abi::call<u32>(kEquipHornUseBaseInit, this, heap) == 0u)
        return false;
    botw::abi::call<void>(kInitSphere, mNoticeSphere, heap);
    return true;
}

BOTW_EXPORT(0x0227ddac, &HornUse::construct);
BOTW_EXPORT(0x0227e5f0, &HornUse::loadParams_);

BOTW_EXPORT(0x0227ea70, &HornUse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0227e0c4, &HornUse::init_);

} // namespace uking::action
