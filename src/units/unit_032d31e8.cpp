#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032d2750(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032d27a4(void* p) { return true; }

typedef void* (*Getter)(void*);

extern "C" void fn_032fdfbc(void* object, int flag);

extern "C" void fn_032d3000(void* self) {
    void* object = *(void**)self;
    void* const* vtable = *(void* const* const*)((char*)object + 232);
    void* result = ((Getter)vtable[1060 / 4])(object);
    if (result)
        fn_032fdfbc((char*)result + 8, 0);
}

extern "C" unsigned data_1054d3d0;

extern "C" float data_1054d3d4;

extern "C" float data_1054d3d8;

extern "C" unsigned data_1054d3dc;

extern "C" const float data_102a94c0;

extern "C" const float data_102a94c4;

extern "C" void fn_032d31e8() {
    data_1054d3d0 = 0;
    data_1054d3d4 = data_102a94c0;
    data_1054d3d8 = data_102a94c4;
    data_1054d3dc = 0x8004efu;
}

extern "C" bool fn_032d3228(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_032d326c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032d3278(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032d3284(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032d3290(void* p) { return false; }

extern "C" bool fn_032d3298(void* p) { return false; }

extern "C" bool fn_032d32a0(void* p) { return true; }

extern "C" bool fn_032d32a8(void* p) { return false; }

extern "C" bool fn_032d32b0(void* p) { return false; }

extern "C" bool fn_032d32b8(void* p) { return true; }

extern "C" void* fn_032d32c4(void*, void*) { return 0; }

extern "C" int fn_032d32cc(const void*) { return 0; }

extern "C" bool fn_032d32d4(void* p) { return true; }

extern "C" void* fn_032d32dc(const void*) { return 0; }

extern "C" bool fn_032d32e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032d32f8(void*) {}

extern "C" void* fn_032d32fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_032d3494(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fdf8, data_10492d0c, data_102a945c, Token,
                            data_10485ed4, data_10486d3c, data_102a944c, Token, data_10485ed0,
                            data_10486d38, data_102a943c);

extern "C" bool fn_032d349c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
