// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorHorseSetCollarBehavior.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

namespace {

constexpr u32 kGetLastFrameFunction = 0x03715f50u;
constexpr u32 kSetFrameFunction = 0x03716258u;

struct ASListView {
    BOTW_PAD(0x00, 0x94);
    be<s32> mSequenceNum;
    gptr<const void> mSlots;

    s32 getSlotNum() const { return detail::readField<s32>(detail::ptrOf(mSlots), 0x18); }
};
BOTW_CHECK_OFFSET(ASListView, mSequenceNum, 0x94);
BOTW_CHECK_OFFSET(ASListView, mSlots, 0x98);

void startAnimation(ASListView* as_list, const sead::SafeString* name, s32 slot) {
    botw::abi::call<void>(0x0370dcf8u, as_list, name, 0u, slot, 1u, -1.0f, -1.0f);
}

void setAnimationFrame(ASListView* as_list, s32 slot, f32 frame) {
    botw::GuestLocal<MemberFunction> set_frame(MemberFunction{kSetFrameFunction});
    botw::abi::call<void>(0x0370e720u, as_list, 0u, slot, set_frame.ptr(), frame);
}

} // namespace

void HorseSetCollarBehavior::enter() {
    auto* actor = actorView(mActor);
    const bool has_harness = detail::vcallAt<u32>(actor, ActorView::kVtableOffset, 0x41c) != 0u;
    const s32 horseshoe_slot = has_harness ? 3 : 1;
    const s32 collar_slot = has_harness ? 4 : 2;
    const s32 horseshoe_frame = *mHorseShoeFrame_s;
    auto* as_list = static_cast<ASListView*>(detail::ptrOf(actorView(mActor)->mASList));

    if (horseshoe_frame >= 0) {
        if (static_cast<s32>(as_list->mSequenceNum) <= 0)
            return;
        if (as_list->getSlotNum() > horseshoe_slot) {
            botw::GuestCString horseshoe("Horseshoe");
            botw::GuestLocal<sead::SafeString> name(horseshoe.cstr());
            startAnimation(as_list, name.ptr(), horseshoe_slot);
            setAnimationFrame(as_list, horseshoe_slot, static_cast<f32>(horseshoe_frame));
        }
    }

    if (static_cast<s32>(as_list->mSequenceNum) <= 0 || as_list->getSlotNum() <= collar_slot)
        return;
    startAnimation(as_list, detail::globalPtr<const sead::SafeString>(0x1054d768u), collar_slot);
    botw::GuestLocal<MemberFunction> get_last_frame(MemberFunction{kGetLastFrameFunction});
    const f32 last_frame = botw::abi::call<f32>(0x03712cfcu, as_list, 0u, collar_slot,
                                                get_last_frame.ptr(), get_last_frame.ptr());
    const u32 frame_num = static_cast<u32>(static_cast<s32>(last_frame) + 1);
    const s32 frame = static_cast<s32>(globalRandom()->getU32(frame_num));
    setAnimationFrame(as_list, collar_slot, static_cast<f32>(frame));
}

BOTW_EXPORT(0x032deaec, &HorseSetCollarBehavior::enter);

} // namespace uking::behavior
