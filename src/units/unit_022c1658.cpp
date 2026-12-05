#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"

extern "C" void fn_022c059c(void* object, unsigned flags);

extern "C" void fn_022c0058(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022c059c, 0, 0>(object, release_flags);
}

extern "C" void fn_022c0714(void*, void*);

extern "C" void fn_022c00b0(void* self, void* params) { fn_022c0714(self, params); }

extern "C" bool fn_022c026c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c0278(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022c0284(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022c0290(void* p) { return false; }

extern "C" bool fn_022c0298(void* p) { return false; }

extern "C" bool fn_022c02a0(void* p) { return true; }

extern "C" bool fn_022c02a8(void* p) { return false; }

extern "C" bool fn_022c02b0(void* p) { return false; }

extern "C" bool fn_022c02b8(void* p) { return true; }

extern "C" void* fn_022c02c4(void*, void*) { return 0; }

extern "C" int fn_022c02cc(const void*) { return 0; }

extern "C" bool fn_022c02d4(void* p) { return true; }

extern "C" void* fn_022c02dc(const void*) { return 0; }

extern "C" bool fn_022c02e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c02f8(void*) {}

extern "C" void* fn_022c02fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c0304(void*, const void*) { return true; }

extern "C" const unsigned char data_10549dd0[];

extern "C" const void* fn_022c0310() { return data_10549dd0; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487764, data_10487760, data_10074588, Pointer,
                            data_1048775c, data_10487758, data_10074578, Pointer, data_10485ed4,
                            data_10486d3c, data_10074568, Pointer, data_10485ed0, data_10486d38,
                            data_10074558);

extern "C" bool fn_022c031c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022c059c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022c05f0(void* p) { return true; }

extern "C" int fn_02c1b6c0(void*, void*);

extern "C" void fn_022c0a0c(void* object) { fn_02c1b6c0(*(void**)object, 0); }

extern "C" void* fn_037966a8(void* object);

extern "C" void fn_02b744a0(void* object, float value);

extern "C" void fn_022c13c4(void* p) {
    void* object = fn_037966a8(*(void**)p);
    if (object)
        fn_02b744a0(object, **(float**)((char*)p + 32));
}

extern "C" bool fn_022c16ac(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022c16f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c16fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022c1708(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022c1714(void* p) { return false; }

extern "C" bool fn_022c171c(void* p) { return false; }

extern "C" bool fn_022c1724(void* p) { return true; }

extern "C" bool fn_022c172c(void* p) { return false; }

extern "C" bool fn_022c1734(void* p) { return false; }

extern "C" bool fn_022c173c(void* p) { return true; }

extern "C" void* fn_022c1748(void*, void*) { return 0; }

extern "C" int fn_022c1750(const void*) { return 0; }

extern "C" bool fn_022c1758(void* p) { return true; }

extern "C" void* fn_022c1760(const void*) { return 0; }

extern "C" bool fn_022c1768(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c177c(void*) {}

extern "C" void* fn_022c1780(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c1918(void*, const void*) { return true; }
