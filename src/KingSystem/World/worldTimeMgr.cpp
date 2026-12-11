// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace ksys::world {

class TimeMgr {
  public:
    static constexpr u32 kEventMgrInstance = 0x1046d3acu;
    static constexpr u32 kEventOrderParamCtor = 0x031cf5fcu;
    static constexpr u32 kEventOrderParamDtor = 0x031cf8d0u;
    static constexpr u32 kCallEvent = 0x031c85e8u;

    void callBloodMoonDemo();
};

void TimeMgr::callBloodMoonDemo() {
#if BOTW_GUEST_LAYOUT
    void* evt_mgr = botw::guest_to_host<gptr<void>>(kEventMgrInstance)->get();
    if (!evt_mgr)
        return;
    struct OrderParamBuf {
        u8 data[0x110];
    };
    botw::GuestLocal<OrderParamBuf> param;
    const char* name = botw::guest_to_host<const char>(0x10301868u);
    const char* entry = botw::guest_to_host<const char>(0x10301864u);
    botw::abi::call<void>(kEventOrderParamCtor, param.ptr(), name, name, entry);
    botw::abi::call<void>(kCallEvent, evt_mgr, param.ptr(), 0u, 0u);
    botw::abi::call<void>(kEventOrderParamDtor, param.ptr(), 2);
#endif
}

BOTW_EXPORT(0x0365f194, &TimeMgr::callBloodMoonDemo);

} // namespace ksys::world
