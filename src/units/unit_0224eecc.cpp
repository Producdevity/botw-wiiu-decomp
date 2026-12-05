#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020d40b8(void*, const void*);

extern "C" unsigned char data_100616e8[];

extern "C" void* fn_0224ecc0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_020d40b8(storage, arg);
    *(const void**)((char*)storage + 12) = data_100616e8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0224ed24(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0224ed78(void*, void*) { return true; }

extern "C" bool fn_0224f0f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0224f100(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0224f10c(void*) { return false; }

extern "C" bool fn_0224f114(void*) { return false; }

extern "C" bool fn_0224f11c(void* p) { return true; }

extern "C" bool fn_0224f124(void* p) { return false; }

extern "C" bool fn_0224f12c(void* p) { return false; }

extern "C" bool fn_0224f134(void*) { return true; }

extern "C" void fn_0224f13c(void*) {}

extern "C" void* fn_0224f140(void*, void*) { return 0; }

extern "C" int fn_0224f148(const void*) { return 0; }

extern "C" bool fn_0224f150(void*, void*, void*) { return true; }

extern "C" void* fn_0224f158(const void*) { return 0; }

extern "C" bool fn_0224f160(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0224f174(void*) {}

extern "C" void* fn_0224f178(const void*, unsigned int) { return 0; }

extern "C" bool fn_0224f180(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_0224f1d8, Token, data_10488ffc, data_10489000,
                            data_10061674, Token, data_104875a8, data_104875ac, data_10061664,
                            Pointer, data_1048739c, data_104873a0, data_10061654, Token,
                            data_10487388, data_10487384, data_10061644, Token, data_10487130,
                            data_10487158, data_10061634, Pointer, data_10485ed4, data_10486d3c,
                            data_10061624, Token, data_10485ed0, data_10486d38, data_10061614);

extern "C" bool fn_0224f1d8(const void*, const RuntimeTag* other) {
    return RuntimeType_0224f1d8::isDerivedFrom(other);
}
