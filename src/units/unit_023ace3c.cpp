#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009d324[];

extern "C" void* fn_023acb88(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1009d324;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023acbf8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023acc4c(void*, void*) { return true; }

extern "C" void fn_023acc54(void* p) { *(int*)((char*)p + 20) = 0; }

extern "C" void fn_023accd0(void*) {}

extern "C" bool fn_023ad050(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_023ad094(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023ad0a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023ad0ac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023ad0b8(void*) { return false; }

extern "C" bool fn_023ad0c0(void*) { return false; }

extern "C" bool fn_023ad0c8(void* p) { return true; }

extern "C" bool fn_023ad0d0(void* p) { return false; }

extern "C" bool fn_023ad0d8(void* p) { return false; }

extern "C" bool fn_023ad0e0(void*) { return true; }

extern "C" void fn_023ad0e8(void*) {}

extern "C" void* fn_023ad0ec(void*, void*) { return 0; }

extern "C" int fn_023ad0f4(const void*) { return 0; }

extern "C" bool fn_023ad0fc(void*, void*, void*) { return true; }

extern "C" void* fn_023ad104(const void*) { return 0; }

extern "C" bool fn_023ad10c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ad120(void*) {}

extern "C" void* fn_023ad124(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ad2bc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a5c4, data_1048a5c8, data_1009d2f0, Token,
                            data_10485ed4, data_10486d3c, data_1009d2e0, Token, data_10485ed0,
                            data_10486d38, data_1009d2d0);

extern "C" bool fn_023ad2c4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
