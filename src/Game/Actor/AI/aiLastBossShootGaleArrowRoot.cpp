#include "Game/Actor/AI/aiLastBossShootGaleArrowRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1011daa0u>;
using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1011da60u>;

struct ActorAcquireHandle {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(ActorAcquireHandle, 0x0c);

struct FixedString48 {
    u8 data[48]{};
};
BOTW_CHECK_SIZE(FixedString48, 0x30);

struct EnemyLinkView {
    BOTW_PAD(0x0, 0xbf0);
    be<u32> subBf0;
};
BOTW_CHECK_OFFSET(EnemyLinkView, subBf0, 0xbf0);

struct ActorLinkData {
    gptr<void> mgr;
    be<s32> handleId;
    be<u8> handleFlag;
    u8 pad9[3];
};
BOTW_CHECK_OFFSET(ActorLinkData, mgr, 0x0);
BOTW_CHECK_OFFSET(ActorLinkData, handleId, 0x4);
BOTW_CHECK_OFFSET(ActorLinkData, handleFlag, 0x8);

} // namespace

void LastBossShootGaleArrowRoot::leave_() {
    botw::abi::call<void>(0x02724a1cu, this);
    if (static_cast<s32>(mArrowIdx) != 0)
        return;

    auto* enemy =
        reinterpret_cast<EnemyLinkView*>(dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xe8u));
    if (enemy != nullptr) {
        virtualCall<void>(&mArrowName, 0x4u, 2);
        botw::GuestLocal<FixedString48> fmt_buf{};
        botw::abi::call<void>(0x02722898u, fmt_buf.ptr(), rodataStr<0x1011dafcu>("%s_%d"),
                              mArrowName.cstr(), static_cast<u32>(mArrowIdx));
        const u32 link_res = botw::abi::call<u32>(0x031271f0u, &enemy->subBf0, fmt_buf.ptr());
        if (botw::abi::call<u32>(0x0378db34u, link_res) != 0u) {
            botw::GuestLocal<ActorAcquireHandle> ref{};
            ref.ptr()->flag0 = 0u;
            ref.ptr()->ptr4 = 0u;
            ref.ptr()->flag8 = 0u;

            auto* link =
                botw::abi::call<ActorLinkData*>(0x031271f0u, &enemy->subBf0, fmt_buf.ptr());
            if (static_cast<s32>(link->handleId) != -1) {
                void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
                void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr),
                                                      static_cast<s32>(link->handleId),
                                                      static_cast<u32>(link->handleFlag));
                if (target != nullptr) {
                    target = dynamicCast<ActorTypeNode>(target, 0xe8u);
                    botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
            } else {
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
            }
            botw::abi::call<void>(0x030e0bd0u, ref.ptr(), 0u);
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        }
    }

    if (botw::abi::call<u32>(0x0378af4cu, rawPtr(mActor)) != 0u) {
        botw::abi::call<void>(0x0378b19cu, rawPtr(mActor), 0u);
    }
}

bool LastBossShootGaleArrowRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027231fcu, this, heap);
}

void LastBossShootGaleArrowRoot::calc_() { botw::abi::call<void>(0x0272470cu, this); }

bool LastBossShootGaleArrowRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8ecu, 0x1048c8f0u, 0x1011da70u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c0d0u, 0x1048c0ccu, 0x1011da50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011d9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011d9c8u>>(type);
}

void LastBossShootGaleArrowRoot::loadParams_() { botw::abi::call<void>(0x02724aa4u, this); }

BOTW_EXPORT(0x02721f4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02722ee0u>);
BOTW_EXPORT(0x02721fa0, &LastBossShootGaleArrowRoot::init_);
BOTW_EXPORT(0x02722438, &LastBossShootGaleArrowRoot::calc_);
BOTW_EXPORT(0x0272243c, &LastBossShootGaleArrowRoot::leave_);
BOTW_EXPORT(0x02722c2c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02722c68, &aiPostLeave);
BOTW_EXPORT(0x02722c74, &LastBossShootGaleArrowRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0272263c, &LastBossShootGaleArrowRoot::loadParams_);

} // namespace uking::ai
