#include "Game/Actor/AI/aiAnimalCommon.h"
#include "Game/Actor/AI/aiForestGiantRecognizeTarget.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct ForestGiantLink {
    u8 mFlags0{};
    BOTW_PAD(0x1, 0x3);
    be<u32> mLink4{};
    u8 mFlags8{};
    BOTW_PAD(0x9, 0x3);
};
BOTW_CHECK_SIZE(ForestGiantLink, 0x0c);

} // namespace

void ForestGiantRecognizeTarget::calc_() {
    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x100f9a10u>("気づき"))) {
            botw::abi::call<void>(0x02623778u, this);
            return;
        }
        if (!aiIsChildFinished(child))
            aiSetFailed(this);
        else
            aiSetFinished(this);
        return;
    }

    if (aiIsChildChangeable(child)) {
        void* target_link = botw::abi::call<void*>(0x0294bf4cu, rawPtr(mActor));
        if (botw::abi::call<u32>(0x0378da88u, target_link) != 0u) {
            botw::GuestLocal<ForestGiantLink> link;
            fieldAt<u8>(link.ptr(), 0x0u) = 0u;
            fieldAt<be<u32>>(link.ptr(), 0x4u) = 0u;
            fieldAt<u8>(link.ptr(), 0x8u) = 0u;

            if (fieldAt<be<s32>>(target_link, 0x4u) != -1) {
                const u32 key = static_cast<u32>(fieldAt<be<u32>>(target_link, 0x0u));
                void* lock = botw::abi::call<void*>(0x0378d87cu, key);
                const u32 id = static_cast<u32>(fieldAt<be<u32>>(target_link, 0x4u));
                const u8 flag = fieldAt<u8>(target_link, 0x8u);
                void* actor = botw::abi::call<void*>(0x0378d8dcu, key, id, flag);
                if (actor != nullptr) {
                    using TargetType =
                        sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100f99d4u>;
                    void* cast = dynamicCast<TargetType>(actor, 0xe8u);
                    botw::abi::call<void>(0x031f9dc0u, link.ptr(), cast);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
            } else {
                botw::abi::call<void>(0x031f9dc0u, link.ptr(), 0u);
            }

            if (botw::abi::call<u32>(0x030e44e4u, link.ptr(), 26u) != 0u) {
                aiSetFinished(this);
                botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
                return;
            }
            botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
        }
    }

    const auto* target_pos = botw::abi::call<const sead::Vector3f*>(0x0294e940u, rawPtr(mActor));
    animal::propagateVec3Param<0x100f9a1cu, 0x02623d18u, 0x02623ed8u>(child, target_pos);
    if (aiIsCurrentChildRaw(this, rodataStr<0x100f9a10u>("気づき"))) {
        const auto* pos = botw::abi::call<const sead::Vector3f*>(0x0294e940u, rawPtr(mActor));
        botw::abi::call<void>(0x02950718u, rawPtr(mActor), pos);
    }
}

void ForestGiantRecognizeTarget::leave_() { botw::abi::call<void>(0x02950880u, rawPtr(mActor)); }

bool ForestGiantRecognizeTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c034u, 0x1048c038u, 0x100f99c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f99b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f99a4u>>(type);
}

BOTW_EXPORT(0x026236b8, (&constructAiZero<ForestGiantRecognizeTarget, kAiCtor, 0x100f9a30u>));
BOTW_EXPORT(0x0262371c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02623948, &ForestGiantRecognizeTarget::calc_);
BOTW_EXPORT(0x02623cb8, &ForestGiantRecognizeTarget::leave_);
BOTW_EXPORT(0x02624024, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02624060, &aiPostLeave);
BOTW_EXPORT(0x0262406c, &ForestGiantRecognizeTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
