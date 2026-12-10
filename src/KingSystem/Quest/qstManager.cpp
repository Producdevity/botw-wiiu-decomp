// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys::qst {

class Manager {
  public:
    static constexpr u32 kGetHeapAlign = 0x037d36acu;
    static constexpr u32 kCreateExpHeap = 0x03624facu;
    static constexpr u32 kLoadQuestData = 0x034e0fa0u;

    void init(sead::Heap* heap);

    BOTW_PAD(0x00, 0x14);
    be<u32> mField14;
    be<u32> mField18;
    be<u32> mField1c;
    BOTW_PAD(0x20, 0x70);
    gptr<sead::Heap> mHeap;
    be<u16> mField94;
    BOTW_PAD(0x96, 0x02);
    be<s32> mField98;
};
BOTW_CHECK_OFFSET(Manager, mField14, 0x14);
BOTW_CHECK_OFFSET(Manager, mHeap, 0x90);
BOTW_CHECK_OFFSET(Manager, mField94, 0x94);
BOTW_CHECK_OFFSET(Manager, mField98, 0x98);

void Manager::init(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    if (botw::global_at<u8, 0x1046ff40u>() != 0)
        return;

    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x102ce990u));
    const u32 align = botw::abi::call<u32>(kGetHeapAlign);
    mHeap = botw::abi::call<sead::Heap*>(kCreateExpHeap, 0x0004ccccu, name.ptr(), heap, align, 4u,
                                         1u, 1u);
    botw::abi::call<void>(kLoadQuestData, this);

    const u32 prev18 = mField18;
    mField18 = 0u;
    mField14 = prev18;
    mField1c = 0u;
    mField98 = -81;
    mField94 = 0u;
#else
    (void)heap;
#endif
}

BOTW_EXPORT(0x034e10e4, &Manager::init);

} // namespace ksys::qst
