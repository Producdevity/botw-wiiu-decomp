#include "Game/Actor/AI/aiPriestBossFastWarpAttack.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1013de34u>;

struct ActorLinkLocal {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0c);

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

bool PriestBossFastWarpAttack::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028da54cu, this, heap);
}

void PriestBossFastWarpAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlagB8 = 0u;
    botw::GuestLocal<ActorLinkLocal> ref{};
    ref.ptr()->actor = 0u;
    ref.ptr()->flag = 0u;
    ref.ptr()->acquired = 0u;

    if (botw::abi::call<u32>(0x0294e3b8u, rawPtr(mActor)) != 0u) {
        auto* link = botw::abi::call<ActorLinkData*>(0x0294e3b8u, rawPtr(mActor));
        u32 acquired = 0u;
        if (static_cast<s32>(link->handleId) != -1) {
            void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
            void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr),
                                                  static_cast<s32>(link->handleId),
                                                  static_cast<u32>(link->handleFlag));
            if (target != nullptr) {
                target = dynamicCast<ActorTypeNode>(target, 0xe8u);
                acquired = botw::abi::call<u32>(0x031f9dc0u, ref.ptr(), target);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
            if (acquired != 0u && botw::abi::call<u32>(0x02af740cu, ref.ptr()) == 0u) {
                botw::abi::call<void>(0x02b50a38u, static_cast<u32>(*rawPtr(mFlagPtr30)),
                                      rawPtr(mActor));
            }
        } else {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        }
    }
    botw::abi::call<void>(0x028da554u, this, params);
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

bool PriestBossFastWarpAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d358u, 0x1048d35cu, 0x1013de24u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d350u, 0x1048d354u, 0x1013de14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013de04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013ddf4u>>(type);
}

void PriestBossFastWarpAttack::loadParams_() { botw::abi::call<void>(0x028dacacu, this); }

BOTW_EXPORT(0x0281abac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028da320u>);
BOTW_EXPORT(0x0281b164, &PriestBossFastWarpAttack::init_);
BOTW_EXPORT(0x0281b168, &PriestBossFastWarpAttack::enter_);
BOTW_EXPORT(0x0281b4f4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0281b530, &aiPostLeave);
BOTW_EXPORT(0x0281b564, &PriestBossFastWarpAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0281b330, &PriestBossFastWarpAttack::loadParams_);

} // namespace uking::ai
