// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnchorSummon.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void initSafeStringEmpty(sead::SafeString& str) {
#if BOTW_GUEST_LAYOUT
    str.mStringTop = gptr<const char>::from_raw(0x10263a00u);
    str.mVtable = gptr<const void>::from_raw(0x10263910u);
#else
    str.mStringTop = "";
#endif
}

} // namespace

AnchorSummon* AnchorSummon::construct(AnchorSummon* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AnchorSummon*>(detail::allocObject(sizeof(AnchorSummon)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::setVtable(self, 0x0c, 0x10016b60u);
    initSafeStringEmpty(self->mASName_s);
    initSafeStringEmpty(self->mSummonActor_d);
    initSafeStringEmpty(self->mSummonActorEquip1_d);
    initSafeStringEmpty(self->mSummonActorEquip2_d);
    self->mEntries.mSize = 0;
    self->mEntries.mBuffer = nullptr;
    self->mLinks.mSize = 0;
    self->mLinks.mBuffer = nullptr;
    self->mFlag48 = 0u;
    return self;
}

void AnchorSummon::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mSummonActor_d, "SummonActor");
    getDynamicParam(&mSummonActorEquip1_d, "SummonActorEquip1");
    getDynamicParam(&mSummonActorEquip2_d, "SummonActorEquip2");
}

bool AnchorSummon::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487390u, 0x1048738cu, 0x10016aa4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10016a54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10016a44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10016a34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10016a24u>>(type);
}

void AnchorSummon::leave_() { botw::abi::tail_call<void>(0x023fec98u, this); }

BOTW_EXPORT(0x020bf90c, &AnchorSummon::construct);
BOTW_EXPORT(0x020c07b0, &AnchorSummon::leave_);
BOTW_EXPORT(0x020c07b4, &AnchorSummon::loadParams_);

BOTW_EXPORT(0x020c0eb0, &AnchorSummon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
