#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003d944[];

extern "C" void* fn_021a2998(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003d944;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021a29fc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_030776b4(void* context);

extern "C" int fn_021a2a50(void* context) {
    fn_030776b4(context);
    return true;
}

extern "C" bool fn_021a2a74(void*, void*) { return true; }

extern "C" bool fn_021a2c94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a2ca0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a2cac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a2cb8(void*) { return false; }

extern "C" bool fn_021a2cc0(void*) { return false; }

extern "C" void fn_021a2ccc(void*) {}

extern "C" bool fn_021a2cd0(void* p) { return false; }

extern "C" bool fn_021a2cd8(void* p) { return false; }

extern "C" bool fn_021a2ce0(void*) { return true; }

extern "C" void fn_021a2ce8(void*) {}

extern "C" void* fn_021a2cec(void*, void*) { return 0; }

extern "C" int fn_021a2cf4(const void*) { return 0; }

extern "C" bool fn_021a2cfc(void*, void*, void*) { return true; }

extern "C" void* fn_021a2d04(const void*) { return 0; }

extern "C" bool fn_021a2d0c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a2d20(void*) {}

extern "C" void* fn_021a2d24(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a2d30(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488358, data_1048835c, data_1003d920, Token,
                            data_10485ed4, data_10486d3c, data_1003d910, Token, data_10485ed0,
                            data_10486d38, data_1003d900);

extern "C" bool fn_021a2d38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
