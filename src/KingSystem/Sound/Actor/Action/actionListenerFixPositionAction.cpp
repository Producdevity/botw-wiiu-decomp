// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class ListenerFixPositionAction : public act::ai::ActionBase {
  public:
    void loadParams_();

    sead::SafeString mFixType;
};
BOTW_CHECK_OFFSET(ListenerFixPositionAction, mFixType, 0x10);

void ListenerFixPositionAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d214cu));
    const auto* default_val = botw::abi::call<const sead::SafeString*>(kGetDefaultString);
    botw::GuestLocal<act::ai::GhsPmf> pmf;
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = act::ai::ParamPack::kGetString;
    getDynamicParamImpl<0x03503d74u, true>(&mFixType, key.ptr(), pmf.ptr(), default_val);
#endif
}

BOTW_EXPORT(0x03503aec, &ListenerFixPositionAction::loadParams_);

} // namespace ksys::snd
