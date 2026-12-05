#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02110818(void*, const void*);

extern "C" unsigned char data_10068188[];

extern "C" void* fn_0226dc58(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(76);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02110818(storage, a);
    *(const void**)((char*)storage + 12) = data_10068188;
    *(unsigned*)((char*)storage + 68) = 0;
    *(unsigned*)((char*)storage + 72) = 0;
    return storage;
}

extern "C" void fn_021108f0(void* object, unsigned flags);

extern "C" void fn_0226dcc8(void* object, unsigned flags) {
    teardown::destroy<fn_021108f0, 0, 0>(object, flags);
}

extern "C" unsigned data_104b16c0;

extern "C" float data_104b16c4;

extern "C" float data_104b16c8;

extern "C" unsigned data_104b16cc;

extern "C" const float data_1006817c;

extern "C" const float data_10068180;

extern "C" void fn_0226df74() {
    data_104b16c0 = 0;
    data_104b16c4 = data_1006817c;
    data_104b16c8 = data_10068180;
    data_104b16cc = 0x8004efu;
}

extern "C" bool fn_0226dfb4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0226dff8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0226e004(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0226e010(void*) { return false; }

extern "C" bool fn_0226e018(void*) { return false; }

extern "C" bool fn_0226e020(void* p) { return true; }

extern "C" bool fn_0226e028(void* p) { return false; }

extern "C" bool fn_0226e030(void* p) { return false; }

extern "C" bool fn_0226e038(void*) { return true; }

extern "C" void fn_0226e040(void*) {}

extern "C" void* fn_0226e044(void*, void*) { return 0; }

extern "C" int fn_0226e04c(const void*) { return 0; }

extern "C" bool fn_0226e054(void*, void*, void*) { return true; }

extern "C" void* fn_0226e05c(const void*) { return 0; }

extern "C" bool fn_0226e064(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0226e078(void*) {}

extern "C" void* fn_0226e07c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0226e214(void*, const void*) { return true; }

extern "C" const float data_10068184;

extern "C" float fn_0226e21c(void* p) { return data_10068184; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489298, data_10489294, data_10068150, Pointer,
                            data_10487958, data_10487954, data_10068140, Pointer, data_10485ed4,
                            data_10486d3c, data_10068130, Pointer, data_10485ed0, data_10486d38,
                            data_10068120);

extern "C" bool fn_0226e228(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
