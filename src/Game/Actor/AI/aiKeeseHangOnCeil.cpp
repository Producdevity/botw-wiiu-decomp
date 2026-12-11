#include "Game/Actor/AI/aiKeeseHangOnCeil.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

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

BOTW_EXPORT(0x026e0914, &KeeseHangOnCeil::handleMessage_);
BOTW_EXPORT(0x026e0d04, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e0d40, &aiPostLeave);
BOTW_EXPORT(0x026e0d58, &KeeseHangOnCeil::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
