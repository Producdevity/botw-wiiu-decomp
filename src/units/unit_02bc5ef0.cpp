#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02bc5c98(void* p) { return false; }

extern "C" unsigned data_1050e7b0;

extern "C" float data_1050e7b4;

extern "C" float data_1050e7b8;

extern "C" unsigned data_1050e7bc;

extern "C" const float data_101b8780;

extern "C" const float data_101b8784;

extern "C" void fn_02bc5ef0() {
    data_1050e7b0 = 0;
    data_1050e7b4 = data_101b8780;
    data_1050e7b8 = data_101b8784;
    data_1050e7bc = 0x8004efu;
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" unsigned char data_101b8888[];

extern "C" void fn_02bc5f30(void* self, int flags) {
    unsigned char* vtable = data_101b8888;
    if (self != 0) {
        *(unsigned char**)((char*)self + 20) = vtable;
        fn_030eb73c((char*)self + 4, 2);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" bool fn_02bc5f90(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bc5fd4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bc5fe0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bc5fec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bc5ff8(void*) { return false; }

extern "C" bool fn_02bc6000(void*) { return false; }

extern "C" bool fn_02bc6008(void*, void*) { return true; }

extern "C" void fn_02bc6014(void*) {}

extern "C" bool fn_02bc6018(void* p) { return false; }

extern "C" bool fn_02bc6020(void* p) { return false; }

extern "C" bool fn_02bc6028(void*) { return true; }

extern "C" void fn_02bc6030(void*) {}

extern "C" void* fn_02bc6034(void*, void*) { return 0; }

extern "C" int fn_02bc603c(const void*) { return 0; }

extern "C" bool fn_02bc6044(void*, void*, void*) { return true; }

extern "C" void* fn_02bc604c(const void*) { return 0; }

extern "C" bool fn_02bc6054(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bc6068(void*) {}

extern "C" void* fn_02bc606c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bc6208(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fc64, data_104905c8, data_101b8760, Token,
                            data_10485ed4, data_10486d3c, data_101b8750, Token, data_10485ed0,
                            data_10486d38, data_101b8740);

extern "C" bool fn_02bc6210(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
