#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0236f594(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10091a4c[];

extern "C" void* fn_0236f5e8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10091a4c;
    return storage;
}

extern "C" void fn_0236f64c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0236f730(void*, void*) { return true; }

extern "C" unsigned data_104bc750;

extern "C" float data_104bc754;

extern "C" float data_104bc758;

extern "C" unsigned data_104bc75c;

extern "C" const float data_10091a44;

extern "C" const float data_10091a48;

extern "C" void fn_0236f73c() {
    data_104bc750 = 0;
    data_104bc754 = data_10091a44;
    data_104bc758 = data_10091a48;
    data_104bc75c = 0x8004efu;
}

extern "C" bool fn_0236f77c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0236f788(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0236f794(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0236f7a0(void*) { return false; }

extern "C" bool fn_0236f7a8(void*) { return false; }

extern "C" void fn_0236f7b4(void*) {}

extern "C" bool fn_0236f7b8(void* p) { return false; }

extern "C" bool fn_0236f7c0(void* p) { return false; }

extern "C" bool fn_0236f7c8(void*) { return true; }

extern "C" void fn_0236f7d0(void*) {}

extern "C" void* fn_0236f7d4(void*, void*) { return 0; }

extern "C" int fn_0236f7dc(const void*) { return 0; }

extern "C" bool fn_0236f7e4(void*, void*, void*) { return true; }

extern "C" void* fn_0236f7ec(const void*) { return 0; }

extern "C" bool fn_0236f7f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0236f808(void*) {}

extern "C" void* fn_0236f80c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0236f818(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a1d8, data_1048a1dc, data_10091a04, Token,
                            data_10485ed4, data_10486d3c, data_100919f4, Token, data_10485ed0,
                            data_10486d38, data_100919e4);

extern "C" bool fn_0236f820(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
