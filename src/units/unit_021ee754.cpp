#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1004dee4[];

extern "C" void* fn_021ee540(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1004dee4;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021ee5ac(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021ee600(void*, void*) { return true; }

extern "C" void fn_021ee608(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" void fn_021ee710(void*) {}

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_1004dec4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021ee714(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004dec4;
    }
    fn_030ea284(self, (char*)self + 16, &key);
}

extern "C" bool fn_021ee7a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ee7b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ee7c0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ee7cc(void*) { return false; }

extern "C" bool fn_021ee7d4(void*) { return false; }

extern "C" bool fn_021ee7dc(void* p) { return true; }

extern "C" bool fn_021ee7e4(void* p) { return false; }

extern "C" bool fn_021ee7ec(void* p) { return false; }

extern "C" bool fn_021ee7f4(void*) { return true; }

extern "C" void fn_021ee7fc(void*) {}

extern "C" void* fn_021ee800(void*, void*) { return 0; }

extern "C" int fn_021ee808(const void*) { return 0; }

extern "C" bool fn_021ee810(void*, void*, void*) { return true; }

extern "C" void* fn_021ee818(const void*) { return 0; }

extern "C" bool fn_021ee820(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ee834(void*) {}

extern "C" void* fn_021ee838(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ee840(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048891c, data_10488920, data_1004dea4, Token,
                            data_10485ed4, data_10486d3c, data_1004de94, Token, data_10485ed0,
                            data_10486d38, data_1004de84);

extern "C" bool fn_021ee848(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
