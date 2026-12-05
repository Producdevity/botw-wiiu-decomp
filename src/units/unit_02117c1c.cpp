#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0211754c(void* p) { return true; }

extern "C" unsigned data_1049fb20;

extern "C" float data_1049fb24;

extern "C" float data_1049fb28;

extern "C" unsigned data_1049fb2c;

extern "C" const float data_100259f8;

extern "C" const float data_100259fc;

extern "C" void fn_02117c1c() {
    data_1049fb20 = 0;
    data_1049fb24 = data_100259f8;
    data_1049fb28 = data_100259fc;
    data_1049fb2c = 0x8004efu;
}

extern "C" bool fn_02117c5c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02117ca0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02117ce4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02117cf0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02117cfc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02117d08(void* p) { return false; }

extern "C" bool fn_02117d10(void* p) { return false; }

extern "C" bool fn_02117d18(void* p) { return true; }

extern "C" bool fn_02117d20(void* p) { return false; }

extern "C" bool fn_02117d28(void* p) { return true; }

extern "C" void* fn_02117d34(void*, void*) { return 0; }

extern "C" int fn_02117d3c(const void*) { return 0; }

extern "C" bool fn_02117d44(void* p) { return true; }

extern "C" void* fn_02117d4c(const void*) { return 0; }

extern "C" bool fn_02117d54(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02117d68(void*) {}

extern "C" void* fn_02117d6c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02118094(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487a00, data_10487a04, data_100259c8, Pointer,
                            data_104879f8, data_104879fc, data_100259b8, Pointer, data_10485ed4,
                            data_10486d3c, data_10025998, Pointer, data_10485ed0, data_10486d38,
                            data_10025988);

extern "C" bool fn_0211809c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
