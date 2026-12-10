// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceAttCheck.h"

namespace ksys::res {

bool AttCheckEachOtherArea::parse(const CreateArg&) {
    mForceEditModelArea.init(false, "ForceEditModelArea", "", "", &mObj);
    mRadius.init(0.0f, "Radius", "", "Min=0.f,Max=100.f", &mObj);
    mTop.init(0.0f, "Top", "", "Min=-100.f,Max=100.f", &mObj);
    mBottom.init(0.0f, "Bottom", "", "Min=-100.f,Max=100.f", &mObj);
    mFixedRadius.init(-1.0f, "FixedRadius", "", "Min=-1.f,Max=100.f", &mObj);
    mFixedTop.init(-1.0f, "FixedTop", "", "Min=-1.f,Max=100.f", &mObj);
    mFixedBottom.init(-1.0f, "FixedBottom", "", "Min=-1.f,Max=100.f", &mObj);
    mForceEditMargin.init(false, "ForceEditMargin", "", "", &mObj);
    mMarginRadius.init(1.0f, "MarginRadius", "", "Min=0.f,Max=100.f", &mObj);
    mMarginTop.init(1.0f, "MarginTop", "", "Min=0.f,Max=100.f", &mObj);
    mMarginBottom.init(1.0f, "MarginBottom", "", "Min=0.f,Max=100.f", &mObj);
    mOffsetTop.init(0.0f, "OffsetTop", "", "Min=-100,Max=100", &mObj);
    mOffsetBottom.init(0.0f, "OffsetBottom", "", "Min=-100,Max=100", &mObj);
    return true;
}

void AttCheckEachOtherArea::calcMtx(const void* actor, void* out_mtx) const {
#if BOTW_GUEST_LAYOUT
    const auto* mtx = reinterpret_cast<const u8*>(actor) + 0x1f8;
    botw::abi::tail_call<void>(kCopyMatrix34, mtx, out_mtx);
#else
    (void)actor;
    (void)out_mtx;
#endif
}

BOTW_EXPORT(0x035da73c, &AttCheckEachOtherArea::parse);
BOTW_EXPORT(0x035dab54, &AttCheckEachOtherArea::calcMtx);

} // namespace ksys::res
