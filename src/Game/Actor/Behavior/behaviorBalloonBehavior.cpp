// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorBalloonBehavior.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

void BalloonBehavior::calc() {
    static constexpr u32 kFlag4 = 1u << 2;
    static constexpr f32 kPriority = 30.0f;

    auto* actor = actorView(mActor);
    if ((actor->mFlags & kFlag4) == 0u)
        return;

    auto* talk_mgr = detail::readGlobalPtr(0x1047b054u);
    botw::GuestLocal<gptr<const char>> message_name;
    if (botw::abi::call<u32>(0x031ca28cu, detail::readGlobalPtr(0x1046d3acu),
                             botw::guest_rodata_cstr("Demo_TalkASync"), actor, message_name.ptr(),
                             0u) == 0u) {
        return;
    }

    // The name consists of a file and a label.
    botw::GuestLocal<sead::SafeString> name(sead::SafeString(detail::ptrOf(*message_name)));
    s32 separator = 0;
    {
        botw::GuestLocal<sead::SafeString> colon(sead::SafeString::fromGuestAddr(0x102b1a30u));
        separator = name->rfindIndex(*colon);
    }
    if (separator <= 0)
        return;

    botw::GuestLocal<sead::FixedSafeString<64>> file(0x102b1808u);
    name->callAssureTermination();
    {
        botw::GuestLocal<sead::SafeString> file_part(sead::SafeString(name->cstr()));
        file->copy(*file_part, separator);
    }

    name->callAssureTermination();
    botw::GuestLocal<sead::SafeString> label(sead::SafeString(name->cstr() + separator + 1));
    botw::abi::call<void>(0x035fe518u, talk_mgr, file.ptr(), label.ptr(), actorView(mActor), 0u,
                          kPriority);
}

BOTW_EXPORT(0x0332bd30, &BalloonBehavior::calc);

} // namespace uking::behavior
