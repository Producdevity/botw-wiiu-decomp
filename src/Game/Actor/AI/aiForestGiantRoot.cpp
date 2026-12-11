#include "Game/Actor/AI/aiForestGiantRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"

namespace uking::ai {

namespace {

using ForestGiantActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10486b78u, 0x10486b7cu, 0x100f9eb8u>;

struct SafeStringView {
    gptr<const char> cstr{};
    be<u32> vtable{};
};
BOTW_CHECK_SIZE(SafeStringView, 0x08);

struct ForestGiantActorView {
    BOTW_PAD(0x00, 0xee8);
    gptr<void> weakPointHandle{};
};
BOTW_CHECK_OFFSET(ForestGiantActorView, weakPointHandle, 0xee8);

} // namespace

bool ForestGiantRoot::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x025e7548u, this, heap) ||
        !botw::abi::call<bool>(0x02625514u, this, heap)) {
        return false;
    }

    botw::abi::call<void>(0x02625b7cu, this);
    botw::abi::call<void>(0x02b2e7a8u, mSubobject, heap, rawPtr(mActor));
    *rawPtr(mSubobjectSlot) = mSubobject;

    if (auto* giant = reinterpret_cast<ForestGiantActorView*>(
            dynamicCast<ForestGiantActorTypeNode>(rawPtr(mActor), 0xe8u))) {
        void* actor = rawPtr(mActor);
        auto* name = botw::abi::call<SafeStringView*>(0x02c19610u);
        virtualCall<void>(name, 0x04u, 2);
        giant->weakPointHandle = botw::abi::call<void*>(0x037a7f44u, actor, rawPtr(name->cstr),
                                                        rodataStr<0x100f9ef8u>("WeakPoint"));
    }
    return true;
}

bool ForestGiantRoot::handleAck_(const ksys::MessageAck& ack) {
    return callSubobject<0x15cu, 0x02b30730u, bool>(this, &ack);
}

bool ForestGiantRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c048u, 0x1048c044u, 0x100f9e68u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100f9e48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f9e38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f9d58u>>(type);
}

BOTW_EXPORT(0x02625bb8, &ForestGiantRoot::init_);
BOTW_EXPORT(0x0262766c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0262781c, &ForestGiantRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02626afc, &ForestGiantRoot::handleAck_);

} // namespace uking::ai
