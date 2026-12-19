// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBossBattleRoomRoot.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void copyMatrix34fIdent(void* base, s32 offset) {
    for (u32 i = 0; i < 12u; ++i) {
        detail::writeField<u32>(base, offset + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }
}

void initSub20(void* base, s32 offset, u32 val) {
    void* obj = detail::addOffset(base, offset);
    detail::writeField<u32>(obj, 0x0, val);
    detail::writeField<u32>(obj, 0x4, val);
    detail::writeField<u32>(obj, 0x8, 0u);
    detail::writeField<u8>(obj, 0xc, 0u);
    detail::writeField<u32>(obj, 0x10, 0u);
}

} // namespace

BossBattleRoomRoot* BossBattleRoomRoot::construct(BossBattleRoomRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<BossBattleRoomRoot*>(detail::allocObject(0x194u));
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100d6250u);

    for (s32 off = 0x20; off < 0x44; off += 4) {
        detail::writeField<u32>(self, off, 0u);
    }
    copyMatrix34fIdent(self, 0x44);
    copyMatrix34fIdent(self, 0x74);
    copyMatrix34fIdent(self, 0xa4);

    const u32 f_094 = detail::readGlobal<u32>(0x100d6094u);
    const u32 actor_addr = detail::readField<u32>(self, 0x0);

    detail::writeField<u32>(self, 0xd4, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0xd8, 0x080000d7u);
    detail::writeField<u8>(self, 0xdc, 0u);
    detail::writeGuestPtr(self, 0xe0, 0x100d6120u);
    initSub20(self, 0xe4, f_094);

    void* sub_f8 = detail::addOffset(self, 0xf8);
    botw::abi::call<void>(0x0378dca0u, sub_f8);
    detail::writeField<u32>(sub_f8, 0x0c, 0xffffffffu);
    detail::writeField<u32>(sub_f8, 0x10, 0xffffffffu);
    detail::writeField<u32>(sub_f8, 0x14, 0u);
    detail::writeField<u32>(sub_f8, 0x18, 0u);
    detail::writeField<u8>(sub_f8, 0x1c, 0u);
    detail::writeGuestPtr(sub_f8, 0x20, 0x101ad5b8u);
    initSub20(self, 0x11c, f_094);

    detail::writeField<u32>(self, 0x130, f_094);
    detail::writeField<u32>(self, 0x134, f_094);
    detail::writeField<u32>(self, 0x138, f_094);
    detail::writeField<u32>(self, 0x13c, f_094);
    detail::writeField<u32>(self, 0x140, f_094);

    const u32 f_150 = detail::readGlobal<u32>(0x100d6150u);
    detail::writeField<u32>(self, 0x144, f_094);
    detail::writeField<u32>(self, 0x148, f_094);
    detail::writeField<u32>(self, 0x14c, f_150);
    detail::writeField<u32>(self, 0x150, f_094);
    detail::writeField<u32>(self, 0x154, f_094);
    detail::writeField<u32>(self, 0x158, f_150);

    detail::writeField<u32>(self, 0x15c, 0u);
    detail::writeField<u32>(self, 0x160, 0xffffffffu);
    detail::writeField<u32>(self, 0x164, 0xffffffffu);
    detail::writeField<u32>(self, 0x168, 0u);
    detail::writeField<u32>(self, 0x16c, 0u);

    detail::writeField<u32>(self, 0x170, f_094);
    for (s32 off = 0x174; off < 0x190; off += 4) {
        detail::writeField<u32>(self, off, 0u);
    }
    detail::writeField<u8>(self, 0x190, 1u);
    return self;
}

bool BossBattleRoomRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b690u, 0x1048b68cu, 0x100d60d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d60c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d60b8u>>(type);
}

void BossBattleRoomRoot::loadParams_() {
    getStaticParam(&mFramesRollKeepSecond_s, "FramesRollKeepSecond");
    getStaticParam(&mNumTimesRoll_s, "NumTimesRoll");
    getStaticParam(&mTitleAngle_s, "TitleAngle");
    getStaticParam(&mRollAngle_s, "RollAngle");
    getStaticParam(&mFramesRotate_s, "FramesRotate");
    getStaticParam(&mFramesReset_s, "FramesReset");
    getStaticParam(&mFramesRoll_s, "FramesRoll");
    getStaticParam(&mFramesDelayRoll_s, "FramesDelayRoll");
    getStaticParam(&mFramesRollKeepFirst_s, "FramesRollKeepFirst");
}

BOTW_EXPORT(0x025207c0, &BossBattleRoomRoot::construct);
BOTW_EXPORT(0x0252366c, &BossBattleRoomRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025232e8, &BossBattleRoomRoot::loadParams_);

} // namespace uking::ai
