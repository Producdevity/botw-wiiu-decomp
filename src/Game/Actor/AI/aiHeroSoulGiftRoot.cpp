// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHeroSoulGiftRoot.h"

#include <cstring>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct SafeStringView {
    gptr<const char> cstr{};
    be<u32> vtable{};
};
BOTW_CHECK_SIZE(SafeStringView, 0x08);

template <u32 Addr> bool isCurrentChild(void* self, const char* fallback) {
    botw::GuestLocal<SafeStringView> name;
    name->vtable = 0x10263910u;
    name->cstr = rodataStr<Addr>(fallback);
    return botw::abi::call<u32>(0x037b82e8u, self, name.ptr()) != 0;
}

} // namespace

HeroSoulGiftRoot* HeroSoulGiftRoot::construct(HeroSoulGiftRoot* self, const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<HeroSoulGiftRoot*>(kOperatorNew,
                                                  static_cast<u32>(sizeof(HeroSoulGiftRoot)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1010dd84u);
#endif
    self->mUseInitMtxForBasePos_s = nullptr;
    self->mUseInitMtxForBaseRot_s = nullptr;
    self->mPosOffset_s = nullptr;
    self->mRotOffset_s = nullptr;
#if BOTW_GUEST_LAYOUT
    std::memcpy(self->mPad30, botw::guest_to_host<const void>(0x10549864u), sizeof(self->mPad30));
#else
    std::memset(self->mPad30, 0, sizeof(self->mPad30));
#endif
    self->mFlag60 = 0;
    return self;
}

void HeroSoulGiftRoot::loadParams_() {
    getStaticParam(&mUseInitMtxForBasePos_s, "UseInitMtxForBasePos");
    getStaticParam(&mUseInitMtxForBaseRot_s, "UseInitMtxForBaseRot");
    getStaticParam(&mPosOffset_s, "PosOffset");
    getStaticParam(&mRotOffset_s, "RotOffset");
}

bool HeroSoulGiftRoot::init_(sead::Heap* heap) { return true; }

void HeroSoulGiftRoot::calc_() {
    botw::abi::call<void>(0x026a7f98u, this);
    if (mFlag60 != 0) {
        vcallSelf<void, 0x124u>(this);
        return;
    }

    void* child = vcallSelf<void*, 0xd4u>(this);
    if (isCurrentChild<0x1010dd08u>(this, "Wait") && vcallSelf<u32, 0x12cu>(this) != 0) {
        botw::abi::call<void>(0x026a7ffcu, this);
        return;
    }

    if (virtualCall<u32>(child, 0x0cu, 4) == 0 && virtualCall<u32>(child, 0x0cu, 3) == 0)
        return;

    if (isCurrentChild<0x1010dd10u>(this, "Appear")) {
        botw::abi::call<void>(0x026a80bcu, this);
        return;
    }
    if (isCurrentChild<0x1010dd18u>(this, "End"))
        botw::abi::call<void>(0x030ea2ccu, this);
}

bool HeroSoulGiftRoot::handleMessage_(const ksys::Message& message) {
    if (msgType(message) == 0x08000036u) {
        mFlag60 = 1u;
        return true;
    }
    return false;
}

bool HeroSoulGiftRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c1b0u, 0x1048c1b4u, 0x1010dce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010dcd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010dcc0u>>(type);
}

BOTW_EXPORT(0x026a7e70, &HeroSoulGiftRoot::construct);
BOTW_EXPORT(0x026a82cc, &HeroSoulGiftRoot::loadParams_);

BOTW_EXPORT(0x026a7f3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026a7f90, &HeroSoulGiftRoot::init_);
BOTW_EXPORT(0x026a80e8, &HeroSoulGiftRoot::calc_);
BOTW_EXPORT(0x026a8898, &HeroSoulGiftRoot::handleMessage_);
BOTW_EXPORT(0x026a8be0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026a8c28, &HeroSoulGiftRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
