// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAwarenessScaleByASEvent.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorAwarenessView {
    BOTW_PAD(0x00, 0x38c);
    gptr<void> mAwareness;
};
BOTW_CHECK_OFFSET(ActorAwarenessView, mAwareness, 0x38c);
#endif
} // namespace

void AwarenessScaleByASEvent::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorAwarenessView*>(static_cast<const void*>(mActor));
    if (auto* awareness = static_cast<void*>(actor->mAwareness))
        botw::abi::tail_call<void>(0x0317f94cu, awareness, 1.0f);
#endif
}

void AwarenessScaleByASEvent::calc() {
    static constexpr u32 kEventType = 4u;

    auto* actor = actorView(mActor);
    if (auto* model = detail::vcallAt<void*>(actor, ActorView::kVtableOffset, 0x424))
        detail::vcallAt<void>(model, 0xfc, 0x4c);

    actor = actorView(mActor);
    auto* awareness = detail::ptrOf(actor->mAwareness);
    if (awareness == nullptr)
        return;

    botw::GuestLocal<be<f32>> scale(1.0f);
    botw::GuestLocal<sead::SafeString> value(sead::SafeString::fromGuestAddr(0x10263a00u));
    const auto* as_list = detail::ptrOf(actor->mASList);
    if (detail::readField<s32>(as_list, 0x94) > 0) {
        const s32 count = detail::readField<s32>(detail::readPtr(as_list, 0x98), 0x18);
        for (s32 i = 0; i < count; ++i) {
            if (botw::abi::call<u32>(0x0370e3bcu, detail::ptrOf(actorView(mActor)->mASList), 0u,
                                     i) != 0u) {
                continue;
            }
            botw::GuestLocal<MemberFunction> filter(MemberFunction{0x03716640u});
            if (botw::abi::call<u32>(0x0370f324u, detail::ptrOf(actorView(mActor)->mASList),
                                     kEventType, value.ptr(), 0u, i, filter.ptr(), 1u) != 0u &&
                botw::abi::call<u32>(0x030b3e24u, scale.ptr(), value.ptr()) == 0u) {
                *scale = 1.0f;
            }
        }
    }
    botw::abi::call<void>(0x0317f94cu, awareness, static_cast<f32>(*scale));
}

BOTW_EXPORT(0x0329cc28, &AwarenessScaleByASEvent::calc);
BOTW_EXPORT(0x0329cd98, &AwarenessScaleByASEvent::leave);

} // namespace uking::behavior
