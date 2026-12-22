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

void ForestGiantRoot::calc_() {
    botw::abi::call<void>(0x02b2fd24u, mSubobject);
    botw::abi::call<void>(0x02626508u, this);

    if (botw::abi::call<u32>(0x029534d8u, rawPtr(mActor), 19u, 0u, 0u, 0u) == 0u) {
        if (void* dbg = rawPtr(botw::global_at<gptr<u8>, 0x1047bf14u>())) {
            botw::GuestLocal<be<f32>> radius(
                static_cast<f32>(botw::global_at<be<f32>, 0x100f9eecu>()));
            if (void* mgr = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
                botw::abi::call<void>(0x0344ec58u, mgr, radius.ptr(), 0u);
            }
            const auto* actor_bytes = reinterpret_cast<const u8*>(rawPtr(mActor));
            botw::GuestLocal<sead::Vector3f> pos;
            pos->x = fieldAt<be<f32>>(actor_bytes, 0x204u);
            pos->y = fieldAt<be<f32>>(actor_bytes, 0x214u);
            pos->z = fieldAt<be<f32>>(actor_bytes, 0x224u);
            void* drawer = botw::abi::call<void*>(0x036f3c04u, dbg);
            botw::abi::call<void>(0x037009d8u, drawer, pos.ptr(), static_cast<f32>(*radius));
        }
    }

    s32 count = botw::abi::call<s32>(0x0294ca64u, rawPtr(mActor));
    for (s32 i = 0; i < count; ++i) {
        const u8 bit = static_cast<u8>(1u << (static_cast<u32>(i) & 0x3fu));
        u8& flags = fieldAt<u8>(this, 0x328u);
        if ((flags & bit) != 0u && botw::abi::call<u32>(0x0294d734u, rawPtr(mActor), i) == 0u) {
            flags &= static_cast<u8>(~bit);
            if (void* giant = dynamicCast<ForestGiantActorTypeNode>(rawPtr(mActor), 0xe8u)) {
                botw::abi::call<void>(0x02037840u, giant, i);
            }
        }
        count = botw::abi::call<s32>(0x0294ca64u, rawPtr(mActor));
    }

    botw::abi::call<void>(0x025e7950u, this);
    botw::abi::call<void>(0x0295975cu, rawPtr(mActor));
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
BOTW_EXPORT(0x02626714, &ForestGiantRoot::calc_);
BOTW_EXPORT(0x0262766c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0262781c, &ForestGiantRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02626afc, &ForestGiantRoot::handleAck_);

} // namespace uking::ai
