#include "Game/Actor/AI/aiSimpleLineBeam.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool SimpleLineBeam::handleMessage_(const ksys::Message& message) {
    if (msgType(message) == 0x08000039u) {
        mLinkB.mFlag1C = 1u;
        const auto* sender = static_cast<const be<u32>*>(msgSender(message));
        mLinkB.mSenderId[0] = sender[0];
        mLinkB.mSenderId[1] = sender[1];
        mLinkB.mSenderId[2] = sender[2];
        mLinkB.mSenderId[3] = sender[3];
        mLinkB.mFlag1C = 0u;
        botw::abi::call<void>(0x0378da14u, &mLinkB);
        virtualCall<void>(&mLinkB, 0x20u, 2u);
        mFlags68 = static_cast<u16>((static_cast<u16>(mFlags68) | 4u) & 0xfffdu);
        return true;
    }
    if (msgType(message) == 0x08000038u) {
        mLinkA.mFlag1C = 1u;
        const auto* sender = static_cast<const be<u32>*>(msgSender(message));
        mLinkA.mSenderId[0] = sender[0];
        mLinkA.mSenderId[1] = sender[1];
        mLinkA.mSenderId[2] = sender[2];
        mLinkA.mSenderId[3] = sender[3];
        mLinkA.mFlag1C = 0u;
        botw::abi::call<void>(0x0378da14u, &mLinkA);
        virtualCall<void>(&mLinkA, 0x20u, 2u);
        mFlags68 = static_cast<u16>((static_cast<u16>(mFlags68) & 0xfffbu) | 2u);
        return true;
    }
    return false;
}

bool SimpleLineBeam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da88u, 0x1048da8cu, 0x10153f34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10153f24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10153f14u>>(type);
}

BOTW_EXPORT(0x028a6464, &SimpleLineBeam::handleMessage_);
BOTW_EXPORT(0x028a6690, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a66cc, &aiPostLeave);
BOTW_EXPORT(0x028a66dc, &SimpleLineBeam::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
