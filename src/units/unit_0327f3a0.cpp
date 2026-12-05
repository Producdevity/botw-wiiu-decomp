#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0327ee40(void* p) { return true; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" unsigned char data_1029e914[];

extern "C" void fn_0327eee4(void* self, int flags) {
    unsigned char* vtable = data_1029e914;
    if (self != 0) {
        *(unsigned char**)((char*)self + 24) = vtable;
        fn_030eb73c((char*)self + 4, 2);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" bool fn_0327ef44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0327ef50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0327ef5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0327ef68(void* p) { return false; }

extern "C" bool fn_0327ef70(void* p) { return false; }

extern "C" bool fn_0327ef78(void* p) { return true; }

extern "C" bool fn_0327ef80(void* p) { return true; }

extern "C" bool fn_0327ef90(void* p) { return false; }

extern "C" bool fn_0327ef98(void* p) { return true; }

extern "C" void* fn_0327efa4(void*, void*) { return 0; }

extern "C" int fn_0327efac(const void*) { return 0; }

extern "C" bool fn_0327efb4(void* p) { return true; }

extern "C" void* fn_0327efbc(const void*) { return 0; }

extern "C" bool fn_0327efc4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0327efd8(void*) {}

extern "C" void* fn_0327efdc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0327efe4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486d78, data_10486e2c, data_1029e804, Token,
                            data_10485ed4, data_10486d3c, data_1029e7f4, Token, data_10485ed0,
                            data_10486d38, data_1029e7e4);

extern "C" bool fn_0327f004(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_1054cab0;

extern "C" float data_1054cab4;

extern "C" float data_1054cab8;

extern "C" unsigned data_1054cabc;

extern "C" const float data_1029e9dc;

extern "C" const float data_1029e9e0;

extern "C" void fn_0327f3a0() {
    data_1054cab0 = 0;
    data_1054cab4 = data_1029e9dc;
    data_1054cab8 = data_1029e9e0;
    data_1054cabc = 0x8004efu;
}

extern "C" void* fn_0327f3e0(void* p) { return (char*)p + 28; }

extern "C" bool fn_0327f3e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0327f3f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0327f400(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0327f40c(void* p) { return false; }

extern "C" bool fn_0327f414(void* p) { return false; }

extern "C" bool fn_0327f41c(void* p) { return true; }

extern "C" bool fn_0327f42c(void* p) { return false; }

extern "C" bool fn_0327f434(void* p) { return true; }

extern "C" void* fn_0327f440(void*, void*) { return 0; }

extern "C" int fn_0327f448(const void*) { return 0; }

extern "C" bool fn_0327f450(void* p) { return true; }

extern "C" void* fn_0327f458(const void*) { return 0; }

extern "C" bool fn_0327f460(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0327f474(void*) {}

extern "C" void* fn_0327f478(const void*, unsigned int) { return 0; }

extern "C" bool fn_0327f480(void*, const void*) { return true; }
