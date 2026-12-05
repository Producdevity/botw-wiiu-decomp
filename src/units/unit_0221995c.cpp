#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10057a98[];

extern "C" void* fn_02219798(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10057a98;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02219804(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02219858(void*, void*) { return true; }

extern "C" void fn_02219918(void*) {}

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_10057a84[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0221991c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10057a84;
    }
    fn_030e9b44(self, (char*)self + 16, &key);
}

extern "C" bool fn_022199b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022199bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022199c8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022199d4(void*) { return false; }

extern "C" bool fn_022199dc(void*) { return false; }

extern "C" bool fn_022199e4(void* p) { return true; }

extern "C" bool fn_022199ec(void* p) { return false; }

extern "C" bool fn_022199f4(void* p) { return false; }

extern "C" bool fn_022199fc(void*) { return true; }

extern "C" void fn_02219a04(void*) {}

extern "C" void* fn_02219a08(void*, void*) { return 0; }

extern "C" int fn_02219a10(const void*) { return 0; }

extern "C" bool fn_02219a18(void*, void*, void*) { return true; }

extern "C" void* fn_02219a20(const void*) { return 0; }

extern "C" bool fn_02219a28(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02219a3c(void*) {}

extern "C" void* fn_02219a40(const void*, unsigned int) { return 0; }

extern "C" bool fn_02219a48(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488cf8, data_10488cfc, data_10057a6c, Token,
                            data_10485ed4, data_10486d3c, data_10057a5c, Token, data_10485ed0,
                            data_10486d38, data_10057a4c);

extern "C" bool fn_02219a50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
