// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKokkoRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

KokkoRoot* KokkoRoot::construct(KokkoRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<KokkoRoot*>(detail::allocObject(0x1d8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fac3cu, self, arg); // uking::ai::PreyRoot::PreyRoot
    detail::writeGuestPtr(self, 0x0c, 0x101179c8u);
    detail::writeField<u32>(self, 0x14c, 0u);
    detail::writeGuestPtr(self, 0x150, 0x10263a00u);
    detail::writeGuestPtr(self, 0x154, 0x10263910u);
    detail::writeField<u32>(self, 0x158, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x15c));

    const u32 f_val = detail::readGlobal<u32>(0x101178a4u);
    detail::writeField<u32>(self, 0x168, f_val);
    detail::writeField<u32>(self, 0x16c, f_val);
    detail::writeField<u32>(self, 0x170, f_val);

    detail::writeField<u32>(self, 0x174, 0u);
    detail::writeField<u32>(self, 0x178, 0u);
    detail::writeField<u32>(self, 0x17c, 0u);
    detail::writeField<u32>(self, 0x180, 0u);
    detail::writeGuestPtr(self, 0x184, 0x10117b48u);

    void* str188 = detail::addOffset(self, 0x188);
    detail::writeField<u32>(str188, 0x0, detail::guestAddrOf(detail::addOffset(str188, 0x0c)));
    detail::writeField<s32>(str188, 0x8, 64);
    detail::writeGuestPtr(str188, 0x4, 0x10263950u);
    botw::abi::call<void>(0x030b0fbcu, str188);
    detail::writeGuestPtr(str188, 0x4, 0x10117560u);
    detail::writeField<u8>(str188, 0x0c, detail::readGlobal<u8>(0x10263a00u));
    detail::writeGuestPtr(str188, 0x4, 0x10117590u);

    detail::writeField<u8>(self, 0x1d4, 0u);
    return self;
}

void KokkoRoot::loadParams_() {
    botw::abi::call<void>(0x027fc594u, this); // uking::ai::PreyRoot::loadParams_
    getStaticParam(&mStartSpecialAttackCount_s, "StartSpecialAttackCount");
    getStaticParam(&mAvoidCountActorName_s, "AvoidCountActorName");
}

bool KokkoRoot::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x027fb15cu, this, heap); }

bool KokkoRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c7d4u, 0x1048c7d8u, 0x10117620u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bb18u, 0x1048bb1cu, 0x101175d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101175c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10117550u>>(type);
}

void KokkoRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kPreyRootEnter = 0x027fb254u;
    constexpr u32 kResetLink = 0x0378da14u;
    constexpr u32 kGetHomePos = 0x0294f720u;
    botw::abi::call<void>(kPreyRootEnter, this, params);
    mAttackedCount = 0;
    botw::abi::call<void>(kResetLink, &mAttackerLink);
    mAttackedTimerStep = -1.0f;
    mAttackedTimer = -1.0f;
    mField170 = 0.0f;
    mAvoidActorName.assignCopy(mAvoidCountActorName_s);
    botw::abi::call<void>(kGetHomePos, detail::ptrOf(mActor), 0, &mHomePos);
}

BOTW_EXPORT(0x026e6ea4, &KokkoRoot::construct);
BOTW_EXPORT(0x026e797c, &KokkoRoot::loadParams_);

BOTW_EXPORT(0x026e711c, &KokkoRoot::init_);
BOTW_EXPORT(0x026e8ed8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e8f64, &KokkoRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026e7120, &KokkoRoot::enter_);

} // namespace uking::ai
