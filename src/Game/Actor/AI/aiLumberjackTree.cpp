// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLumberjackTree.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initFixedSafeString64(void* base, s32 offset) {
    void* str = detail::addOffset(base, offset);
    detail::writeField<u32>(str, 0x0, detail::guestAddrOf(detail::addOffset(str, 0x0c)));
    detail::writeGuestPtr(str, 0x4, 0x10263950u);
    detail::writeField<u32>(str, 0x8, 0x40u);
    botw::abi::call<void>(0x030b0fbcu, str);
    detail::writeField<u8>(detail::addOffset(str, 0x0c), 0x0, detail::readGlobal<u8>(0x10263a00u));
    detail::writeGuestPtr(str, 0x4, 0x1012069cu);
}

} // namespace

LumberjackTree* LumberjackTree::construct(LumberjackTree* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<LumberjackTree*>(detail::allocObject(0x204u));
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10120a28u);
    detail::writeField<u32>(self, 0x20, 0u);

    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u32>(self, 0x28, 0u);
    detail::writeField<u32>(self, 0x2c, 0u);
    detail::writeField<u32>(self, 0x30, 0u);
    detail::writeGuestPtr(self, 0x34, 0x101209f0u);
    detail::writeField<u32>(self, 0x38, detail::guestAddrOf(self));

    const u32 f_884 = detail::readGlobal<u32>(0x10120884u);
    const u32 f_888 = detail::readGlobal<u32>(0x10120888u);
    detail::writeField<u32>(self, 0x3c, 0u);
    detail::writeField<u32>(self, 0x40, 0u);
    detail::writeField<u32>(self, 0x44, detail::guestAddrOf(detail::addOffset(self, 0x3c)));
    detail::writeField<u32>(self, 0x48, 0u);
    detail::writeGuestPtr(self, 0x4c, 0x10120a18u);
    detail::writeField<u32>(self, 0x50, f_888);
    detail::writeField<u32>(self, 0x54, f_888);
    detail::writeField<u32>(self, 0x58, f_884);

    void* link_slot = detail::addOffset(self, 0x5c);
    botw::abi::call<void>(0x0378dca0u, link_slot);
    detail::writeField<u32>(link_slot, 0x0c, 0xffffffffu);
    detail::writeField<u32>(link_slot, 0x10, 0xffffffffu);
    detail::writeField<u32>(link_slot, 0x14, 0u);
    detail::writeField<u32>(link_slot, 0x18, 0u);
    detail::writeField<u8>(link_slot, 0x1c, 0u);
    detail::writeGuestPtr(link_slot, 0x20, 0x1012084cu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(link_slot, 0x24));
    detail::writeField<u32>(link_slot, 0x30, 0u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0x90, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0x94, 0x0800001au);
    detail::writeField<u8>(self, 0x98, 0u);
    detail::writeGuestPtr(self, 0x9c, 0x1012086cu);

    botw::abi::call<void>(0x02b37314u, detail::addOffset(self, 0xa0));
    botw::abi::call<void>(0x02b38fa4u, detail::addOffset(self, 0xd4),
                          detail::globalPtr(detail::readField<u32>(self, 0x0)));

    initFixedSafeString64(self, 0xf4);
    initFixedSafeString64(self, 0x140);

    detail::writeField<u8>(self, 0x18c, 0xffu);
    detail::writeField<u32>(self, 0x190, detail::readGlobal<u32>(0x1012088cu));
    for (s32 off = 0x194; off <= 0x198; ++off) {
        detail::writeField<u8>(self, off, 0u);
    }
    for (s32 off = 0x19c; off < 0x1c0; off += 4) {
        detail::writeField<u32>(self, off, 0u);
    }
    detail::writeGuestPtr(self, 0x1c0, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c4, 0x10263910u);
    detail::writeField<u32>(self, 0x1c8, 0u);
    detail::writeField<u32>(self, 0x1cc, 0u);
    detail::writeField<u32>(self, 0x1d0, 0u);

    detail::writeField<u32>(self, 0x1ec, 0u);
    detail::writeField<u8>(self, 0x1f0, 0u);
    detail::writeField<u8>(self, 0x1f1, 0u);
    detail::writeField<u32>(self, 0x1f4, 0u);
    detail::writeField<u32>(self, 0x1f8, 0u);
    detail::writeField<u32>(self, 0x1fc, f_884);
    detail::writeField<u8>(self, 0x200, 0u);
    detail::writeField<u8>(self, 0x201, 0u);
    detail::writeField<u8>(self, 0x202, 0u);
    return self;
}

bool LumberjackTree::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca84u, 0x1048ca80u, 0x1012074cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012073cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012065cu>>(type);
}

void LumberjackTree::loadParams_() {
    getStaticParam(&mFallInterval_s, "FallInterval");
    getStaticParam(&mFellImpRate_s, "FellImpRate");
    getStaticParam(&mFellRotRate_s, "FellRotRate");
    getStaticParam(&mCutOffsetLower_s, "CutOffsetLower");
    getStaticParam(&mCutOffsetUpper_s, "CutOffsetUpper");
    getStaticParam(&mAlphaLower_s, "AlphaLower");
    getStaticParam(&mAlphaSpeed_s, "AlphaSpeed");
    getMapUnitParam(&mCutRate_m, "CutRate");
    getMapUnitParam(&mAngleY_m, "AngleY");
    getMapUnitParam(&mDropTable_m, "DropTable");
    getAITreeVariable(&mLumberjackType_a, "LumberjackType");
    getAITreeVariable(&mForceSetDropPos_a, "ForceSetDropPos");
    getAITreeVariable(&mMoveDirection_a, "MoveDirection");
}

bool LumberjackTree::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x02734640, &LumberjackTree::construct);
BOTW_EXPORT(0x02738ae8, &LumberjackTree::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02737df8, &LumberjackTree::loadParams_);

BOTW_EXPORT(0x02738ba4, &LumberjackTree::hasPreDeleteCb);

} // namespace uking::ai
