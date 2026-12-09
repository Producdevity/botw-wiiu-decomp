// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemoteBomb.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using BombHolderTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1014a87cu>;

} // namespace

bool RemoteBomb::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7b0u, 0x1048d7b4u, 0x1014a86cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014a85cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014a84cu>>(type);
}

bool RemoteBomb::init_(sead::Heap* heap) {
    (void)heap;
    fieldAt<gptr<void>>(this, 0x100) = nullptr;
    return true;
}

void RemoteBomb::leave_() {
    if (void* obj = fieldAt<gptr<void>>(this, 0x100)) {
        void* actor = mActor;
        if (fieldAt<u8>(actor, 0x54) == 3u ||
            (static_cast<u32>(fieldAt<be<u32>>(actor, 0x64)) & 1u) != 0u) {
            botw::abi::call<void>(0x02a3a3e4u, obj, static_cast<void*>(mActor), 0u, 0u);
        }
    }
    if (auto* wind = virtualCall<void*>(static_cast<void*>(mActor), 0xE8u, 96))
        fieldAt<be<f32>>(wind, 0x114) = 1.0f;
}

void RemoteBomb::loadParams_() {
    getStaticParam(&mWindRatio_s, "WindRatio");
    getStaticParam(&mXLinkKey_s, "XLinkKey");
    getAITreeVariable(&mIsIgniteCarriedBomb_a, "IsIgniteCarriedBomb");
}

BOTW_EXPORT(0x02872b70, &RemoteBomb::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02871cec, &RemoteBomb::init_);
BOTW_EXPORT(0x02872564, &RemoteBomb::leave_);
BOTW_EXPORT(0x028725f0, &RemoteBomb::loadParams_);
} // namespace uking::ai
