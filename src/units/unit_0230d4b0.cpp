#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef void (*Action)(void*);

extern "C" unsigned fn_0230d048(void* p) {
    char* object = (char*)p + 24;
    void* const* vtable = *(void* const* const*)((char*)p + 28);
    ((Action)vtable[7])(object);
    return *(unsigned*)object;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0230d0fc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0230d150(void*, void*) { return true; }

extern "C" void fn_0230d344(void*) {}

extern "C" bool fn_0230d6d8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0230d71c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0230d728(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230d734(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0230d740(void*) { return false; }

extern "C" bool fn_0230d748(void*) { return false; }

extern "C" bool fn_0230d750(void* p) { return true; }

extern "C" bool fn_0230d758(void* p) { return false; }

extern "C" bool fn_0230d760(void* p) { return false; }

extern "C" bool fn_0230d768(void*) { return true; }

extern "C" void fn_0230d770(void*) {}

extern "C" void* fn_0230d774(void*, void*) { return 0; }

extern "C" int fn_0230d77c(const void*) { return 0; }

extern "C" bool fn_0230d784(void*, void*, void*) { return true; }

extern "C" void* fn_0230d78c(const void*) { return 0; }

extern "C" bool fn_0230d794(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230d7a8(void*) {}

extern "C" void* fn_0230d7ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230d944(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489c78, data_10489c7c, data_10081a84, Token,
                            data_10485ed4, data_10486d3c, data_10081a74, Token, data_10485ed0,
                            data_10486d38, data_10081a64);

extern "C" bool fn_0230d94c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
