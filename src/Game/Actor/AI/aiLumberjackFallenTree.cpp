// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLumberjackFallenTree.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initTimerHelper(void* self, s32 offset, u32 vtable) {
    void* helper = detail::addOffset(self, offset);
    for (s32 off = 0; off < 0x10; off += 4)
        detail::writeField<u32>(helper, off, 0u);
    detail::writeGuestPtr(helper, 0x10, vtable);
    detail::writeField<u32>(helper, 0x14, detail::guestAddrOf(self));
}

void initFallenTreeSub(void* self, s32 offset, u32 actor_addr) {
    void* sub = detail::addOffset(self, offset);
    detail::writeField<u32>(sub, 0x0, 0u);
    detail::writeGuestPtr(sub, 0x4, 0x10120368u);
    detail::writeField<u32>(sub, 0x8, actor_addr);
    detail::writeField<u8>(sub, 0xc, 0u);
    botw::abi::call<void>(0x031764d8u, detail::addOffset(sub, 0x10), actor_addr);
    detail::writeField<u32>(sub, 0x5c, 0u);
    for (s32 base : {0x60, 0x6c}) {
        detail::writeField<u32>(sub, base + 0x0, detail::readGlobal<u32>(0x10549dd0u));
        detail::writeField<u32>(sub, base + 0x4, detail::readGlobal<u32>(0x10549dd4u));
        detail::writeField<u32>(sub, base + 0x8, detail::readGlobal<u32>(0x10549dd8u));
    }
    detail::writeField<u32>(sub, 0x78, 0u);
    detail::writeField<u32>(sub, 0x7c, 0u);
    detail::writeField<u8>(sub, 0x80, 0u);
    detail::writeGuestPtr(sub, 0x84, 0x10120310u);
}

} // namespace

LumberjackFallenTree* LumberjackFallenTree::construct(LumberjackFallenTree* self,
                                                      const InitArg* arg) {
    if (!self) {
        self = static_cast<LumberjackFallenTree*>(detail::allocObject(0x1c8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10120544u);

    initTimerHelper(self, 0x20, 0x101204f4u);
    initTimerHelper(self, 0x38, 0x1012051cu);
    for (s32 off = 0x50; off < 0x84; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    initFallenTreeSub(self, 0x84, actor_addr);
    initFallenTreeSub(self, 0x10c, actor_addr);

    const u32 val_3c0 = detail::readGlobal<u32>(0x101203c0u);
    detail::writeField<u32>(self, 0x194, val_3c0);
    detail::writeField<u32>(self, 0x198, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x19c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x1a0, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x1a4, detail::readGlobal<u32>(0x10549de8u));
    detail::writeField<u32>(self, 0x1a8, detail::readGlobal<u32>(0x10549decu));
    detail::writeField<u32>(self, 0x1ac, detail::readGlobal<u32>(0x10549df0u));
    detail::writeField<u32>(self, 0x1b0, val_3c0);
    detail::writeField<u32>(self, 0x1b4, val_3c0);
    detail::writeField<u8>(self, 0x1b8, 0u);
    detail::writeField<u8>(self, 0x1b9, 0u);
    detail::writeField<u8>(self, 0x1ba, 0u);
    detail::writeField<u32>(self, 0x1bc, 0u);
    detail::writeField<u32>(self, 0x1c0, 0u);
    detail::writeField<u32>(self, 0x1c4, 0u);
    return self;
}

bool LumberjackFallenTree::init_(sead::Heap* heap) {
    u32 ok = 1u;
    if (static_cast<s32>(*rawPtr(mLumberjackType_a)) == 1) {
        void* mem = botw::abi::call<void*>(0x0308e5a0u, 0x14u, heap, 4u);
        void* helper = mem ? botw::abi::call<void*>(0x02afbd18u, mem) : nullptr;
#if BOTW_GUEST_LAYOUT
        fieldAt<gptr<void>>(this, 0x80u) = helper;
#endif
        if (helper != nullptr) {
            ok = virtualCall<u32>(helper, 0x10u, 1u, heap, rawPtr(mActor)) & 1u;
        }
    }
    const u32 base_ok = botw::abi::call<u32>(0x027327b8u, this, heap);
    return (ok & base_ok) != 0u;
}

bool LumberjackFallenTree::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca7cu, 0x1048ca78u, 0x101202f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101202a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10120298u>>(type);
}

void LumberjackFallenTree::loadParams_() {
    getStaticParam(&mToLogAngVel_s, "ToLogAngVel");
    getStaticParam(&mMaxCheckAng_s, "MaxCheckAng");
    getStaticParam(&mCheckDis_s, "CheckDis");
    getStaticParam(&mCheckHeightRate_s, "CheckHeightRate");
    getStaticParam(&mTerrorRegistAng_s, "TerrorRegistAng");
    getStaticParam(&mTerrorUnregistTimelimit_s, "TerrorUnregistTimelimit");
    getStaticParam(&mNoiseLevel_s, "NoiseLevel");
    getStaticParam(&mIsCheckHeight_s, "IsCheckHeight");
    getStaticParam(&mTerrorOffsetPos4Falling_s, "TerrorOffsetPos4Falling");
    getAITreeVariable(&mLumberjackType_a, "LumberjackType");
    getAITreeVariable(&mForceSetDropPos_a, "ForceSetDropPos");
    getAITreeVariable(&mMoveDirection_a, "MoveDirection");
}

bool LumberjackFallenTree::hasUpdateForPreDeleteCb() { return true; }

BOTW_EXPORT(0x027322d4, &LumberjackFallenTree::construct);
BOTW_EXPORT(0x02732810, &LumberjackFallenTree::init_);
BOTW_EXPORT(0x0273457c, &LumberjackFallenTree::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02733ae4, &LumberjackFallenTree::loadParams_);

BOTW_EXPORT(0x02734638, &LumberjackFallenTree::hasUpdateForPreDeleteCb);

} // namespace uking::ai
