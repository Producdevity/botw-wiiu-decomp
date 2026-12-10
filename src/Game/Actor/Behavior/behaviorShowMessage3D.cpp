// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorShowMessage3D.h"

namespace uking::behavior {

void ShowMessage3D::calc() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x02b5698cu, &mMessageCtrl);
#endif
}

BOTW_EXPORT(0x029dac94, &ShowMessage3D::calc);

} // namespace uking::behavior
