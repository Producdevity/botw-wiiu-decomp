#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cfe9c8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02cfea1c(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_101de0e0[];

extern "C" void* fn_02cfea24(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101de0e0;
    return storage;
}

extern "C" void fn_02cfea88(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02cfeb84(void*, void*) { return true; }

extern "C" bool fn_02cfedb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cfedc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cfedd0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02cfeddc(void*) { return false; }

extern "C" bool fn_02cfede4(void*) { return false; }

extern "C" void fn_02cfedf0(void*) {}

extern "C" bool fn_02cfedf4(void* p) { return false; }

extern "C" bool fn_02cfedfc(void* p) { return false; }

extern "C" bool fn_02cfee04(void*) { return true; }

extern "C" void fn_02cfee0c(void*) {}

extern "C" void* fn_02cfee10(void*, void*) { return 0; }

extern "C" int fn_02cfee18(const void*) { return 0; }

extern "C" bool fn_02cfee20(void*, void*, void*) { return true; }

extern "C" void* fn_02cfee28(const void*) { return 0; }

extern "C" bool fn_02cfee30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cfee44(void*) {}

extern "C" void* fn_02cfee48(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cfee54(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1049010c, data_10491184, data_101de06c, Token,
                            data_10485ed4, data_10486d3c, data_101de05c, Token, data_10485ed0,
                            data_10486d38, data_101de04c);

extern "C" bool fn_02cfee5c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
