#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009a2d4[];

extern "C" void* fn_023a0f8c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009a2d4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a0ff0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a1098(void*, void*) { return true; }

extern "C" bool fn_023a10a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a10b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a10bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a10c8(void*) { return false; }

extern "C" bool fn_023a10d0(void*) { return false; }

extern "C" void fn_023a10dc(void*) {}

extern "C" bool fn_023a10e0(void* p) { return false; }

extern "C" bool fn_023a10e8(void* p) { return false; }

extern "C" bool fn_023a10f0(void*) { return true; }

extern "C" void fn_023a10f8(void*) {}

extern "C" void* fn_023a10fc(void*, void*) { return 0; }

extern "C" int fn_023a1104(const void*) { return 0; }

extern "C" bool fn_023a110c(void*, void*, void*) { return true; }

extern "C" void* fn_023a1114(const void*) { return 0; }

extern "C" bool fn_023a111c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a1130(void*) {}

extern "C" void* fn_023a1134(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a1140(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a494, data_1048a498, data_1009a2bc, Token,
                            data_10485ed4, data_10486d3c, data_1009a2ac, Token, data_10485ed0,
                            data_10486d38, data_1009a29c);

extern "C" bool fn_023a1148(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_023a1290(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a1324(void* p) { return true; }

extern "C" bool fn_023a18b8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_023a18fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a1908(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a1914(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a1920(void* p) { return false; }

extern "C" bool fn_023a1928(void* p) { return false; }

extern "C" bool fn_023a1938(void* p) { return false; }

extern "C" bool fn_023a1940(void* p) { return false; }

extern "C" bool fn_023a1948(void* p) { return true; }

extern "C" void* fn_023a1954(void*, void*) { return 0; }

extern "C" int fn_023a195c(const void*) { return 0; }

extern "C" bool fn_023a1964(void* p) { return true; }

extern "C" void* fn_023a196c(const void*) { return 0; }

extern "C" bool fn_023a1974(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a1988(void*) {}

extern "C" void* fn_023a198c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a1b28(void*, const void*) { return true; }
