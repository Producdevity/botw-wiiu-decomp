#include "Game/Actor/AI/aiWolfLinkRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using WolfActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10488100u, 0x10488104u, 0x101767b4u>;
using WolfAsCtrlTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486254u, 0x10486510u, 0x10176774u>;

} // namespace

void WolfLinkRoot::leave_() {
    auto* as_ctrl = virtualCall<void*>(static_cast<void*>(mActor), 0xE8u, 126);
    if (!as_ctrl) {
        aiSetFailed(this);
        return;
    }
    virtualCall<void>(as_ctrl, 0x1Cu, 11, &fieldAt<u8>(this, 0x5C));
    virtualCall<void>(as_ctrl, 0x1Cu, 11, &fieldAt<u8>(this, 0x70));
    virtualCall<void>(as_ctrl, 0x1Cu, 11, &fieldAt<u8>(this, 0x44));
}

bool WolfLinkRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e380u, 0x1048e384u, 0x1017670cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101766fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101766ecu>>(type);
}

BOTW_EXPORT(0x0299c034, &WolfLinkRoot::leave_);
BOTW_EXPORT(0x0299d084, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0299d0c0, &aiPostLeave);
BOTW_EXPORT(0x0299d0cc, &WolfLinkRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
