#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022215fc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02221650(void* p) { return true; }

typedef int s32;

namespace {
struct OwnerCountState {
    void* owner;
    char unknown_4[0x2C];
    s32 count;
};
} // namespace

extern "C" void fn_02b5bb34(void*);

extern "C" void fn_02b5dab8(void);

extern "C" void fn_02b74ac8(void*);

extern "C" void fn_02221e44(void* object) {
    void* owner = static_cast<OwnerCountState*>(object)->owner;
    if (static_cast<OwnerCountState*>(object)->count > 0) {
        static_cast<OwnerCountState*>(object)->count = 0;
        fn_02b5bb34(owner);
        fn_02b5dab8();
    }
    fn_02b74ac8(owner);
}

extern "C" bool fn_02222000(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0222200c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02222018(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02222024(void* p) { return false; }

extern "C" bool fn_0222202c(void* p) { return false; }

extern "C" bool fn_02222034(void* p) { return true; }

extern "C" bool fn_0222203c(void* p) { return false; }

extern "C" bool fn_02222044(void* p) { return false; }

extern "C" bool fn_0222204c(void* p) { return true; }

extern "C" void* fn_02222058(void*, void*) { return 0; }

extern "C" int fn_02222060(const void*) { return 0; }

extern "C" bool fn_02222068(void* p) { return true; }

extern "C" void* fn_02222070(const void*) { return 0; }

extern "C" bool fn_02222078(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0222208c(void*) {}

extern "C" void* fn_02222090(const void*, unsigned int) { return 0; }

extern "C" bool fn_02222098(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488de8, data_10488de4, data_10059c0c, Token,
                            data_10485ed4, data_10486d3c, data_10059bfc, Token, data_10485ed0,
                            data_10486d38, data_10059bec);

extern "C" bool fn_022220a0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
