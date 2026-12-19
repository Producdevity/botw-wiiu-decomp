#include "Game/Actor/AI/aiKeeseHangOnCeil.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initPosLink(void* base, s32 offset) {
    void* obj = detail::addOffset(base, offset);
    botw::abi::call<void>(0x0378dca0u, obj);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(obj, 0x0c));
    detail::writeField<u32>(obj, 0x18, 0x7fffffffu);
    detail::writeField<u32>(obj, 0x1c, 0u);
    detail::writeField<u32>(obj, 0x20, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(obj, 0x24, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(obj, 0x28, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u8>(obj, 0x2c, 0u);
    detail::writeField<u32>(obj, 0x30, 0u);
}

} // namespace

KeeseHangOnCeil* KeeseHangOnCeil::construct(KeeseHangOnCeil* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<KeeseHangOnCeil*>(detail::allocObject(0xc0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    detail::writeGuestPtr(self, 0x0c, 0x10116194u);

    void* sub1 = detail::addOffset(self, 0x20);
    detail::writeField<u32>(sub1, 0x0, actor_addr + 0x3d4u);
    detail::writeField<u32>(sub1, 0x4, 0x08000006u);
    detail::writeField<u8>(sub1, 0x8, 0u);
    detail::writeGuestPtr(sub1, 0x0c, 0x101160c8u);
    initPosLink(sub1, 0x10);

    void* sub2 = detail::addOffset(self, 0x64);
    botw::abi::call<void>(0x0378dca0u, sub2);
    detail::writeField<u32>(sub2, 0x0c, 0xffffffffu);
    detail::writeField<u32>(sub2, 0x10, 0xffffffffu);
    detail::writeField<u32>(sub2, 0x14, 0u);
    detail::writeField<u32>(sub2, 0x18, 0u);
    detail::writeField<u8>(sub2, 0x1c, 0u);
    detail::writeGuestPtr(sub2, 0x20, 0x101acf10u);
    initPosLink(sub2, 0x24);

    detail::writeField<u32>(self, 0xbc, detail::readGlobal<u32>(0x101160e0u));
    return self;
}

bool KeeseHangOnCeil::handleMessage_(const ksys::Message& message) {
    if (mFlag80 != 0u)
        return false;
    if (!botw::abi::call<bool>(0x02b33a1cu, mReceiver64, &message))
        return false;
    mTimerBc = randomF32(globalRandom()) * 8.0f;
    return true;
}

bool KeeseHangOnCeil::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c770u, 0x1048c774u, 0x10116070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10116060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10116050u>>(type);
}

BOTW_EXPORT(0x026df578, &KeeseHangOnCeil::construct);
BOTW_EXPORT(0x026e0914, &KeeseHangOnCeil::handleMessage_);
BOTW_EXPORT(0x026e0d04, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e0d40, &aiPostLeave);
BOTW_EXPORT(0x026e0d58, &KeeseHangOnCeil::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
