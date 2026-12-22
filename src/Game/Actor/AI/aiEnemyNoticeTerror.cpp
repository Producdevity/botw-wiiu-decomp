// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyNoticeTerror.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

EnemyNoticeTerror* EnemyNoticeTerror::construct(EnemyNoticeTerror* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<EnemyNoticeTerror*>(detail::allocObject(0x78u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100ef050u);

    for (s32 off = 0x20; off <= 0x30; off += 4)
        detail::writeField<u32>(self, off, 0u);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x34));
    detail::writeField<u8>(self, 0x4c, 0u);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x50));
    detail::writeField<u8>(self, 0x68, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x100eef70u);
    detail::writeField<u32>(self, 0x70, 0u);
    detail::writeField<u32>(self, 0x6c, f_val);
    detail::writeField<u32>(self, 0x74, 0u);
    return self;
}

void EnemyNoticeTerror::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mNoWarnDist_s, "NoWarnDist");
    getStaticParam(&mNoWarnHeightMin_s, "NoWarnHeightMin");
    getStaticParam(&mNoWarnHeightMax_s, "NoWarnHeightMax");
    getStaticParam(&mNoTerrorDist_s, "NoTerrorDist");
}

bool EnemyNoticeTerror::init_(sead::Heap* heap) { return true; }

void EnemyNoticeTerror::leave_() {}

bool EnemyNoticeTerror::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd84u, 0x1048bd88u, 0x100eef50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100eef40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100eef30u>>(type);
}

BOTW_EXPORT(0x025d15e4, &EnemyNoticeTerror::construct);
BOTW_EXPORT(0x025d2818, &EnemyNoticeTerror::loadParams_);

BOTW_EXPORT(0x025d18dc, &EnemyNoticeTerror::init_);
BOTW_EXPORT(0x025d2814, &EnemyNoticeTerror::leave_);
BOTW_EXPORT(0x025d342c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025d3474, &EnemyNoticeTerror::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
