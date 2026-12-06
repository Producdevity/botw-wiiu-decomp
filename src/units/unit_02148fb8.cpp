#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1002d374[];

extern "C" void* fn_02148d30(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1002d374;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 28) = 1;
    return storage;
}

extern "C" void fn_02148dac(void* object) {
    *(int*)((char*)object + 24) = *(int*)(*(char**)((char*)object + 16));
}

typedef int s32;

extern "C" void fn_02148dac(void*);

extern "C" void fn_02148dbc(void);

extern "C" void fn_02daa580(void*, void*, void*);

extern "C" void fn_030ea2cc(void*);

extern "C" void* data_10463fe8;

namespace {
struct ValueArgumentHolder {
    char unknown_0[0x18];
    s32 value;
    void* argument;
};
} // namespace

extern "C" void fn_02148dd8(void* object) {
    s32 value;
    ValueArgumentHolder* self = reinterpret_cast<ValueArgumentHolder*>(object);

    fn_030ea2cc(object);
    fn_02148dac(object);
    fn_02148dbc();
    if (data_10463fe8 != 0) {
        value = self->value;
        fn_02daa580(data_10463fe8, &value, self->argument);
    }
}

extern "C" unsigned data_104a1fe8;

extern "C" float data_104a1fec;

extern "C" float data_104a1ff0;

extern "C" unsigned data_104a1ff4;

extern "C" const float data_1002d36c;

extern "C" const float data_1002d370;

extern "C" void fn_02148fb8() {
    data_104a1fe8 = 0;
    data_104a1fec = data_1002d36c;
    data_104a1ff0 = data_1002d370;
    data_104a1ff4 = 0x8004efu;
}

extern "C" bool fn_02148ff8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0214903c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02149048(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02149054(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02149060(void*) { return false; }

extern "C" bool fn_02149068(void*) { return false; }

extern "C" bool fn_02149070(void* p) { return true; }

extern "C" bool fn_02149078(void*, void*) { return true; }

extern "C" void fn_02149080(void*) {}

extern "C" bool fn_02149084(void* p) { return false; }

extern "C" bool fn_0214908c(void* p) { return false; }

extern "C" bool fn_02149094(void*) { return true; }

extern "C" void fn_0214909c(void*) {}

extern "C" void* fn_021490a0(void*, void*) { return 0; }

extern "C" int fn_021490a8(const void*) { return 0; }

extern "C" bool fn_021490b0(void*, void*, void*) { return true; }

extern "C" void* fn_021490b8(const void*) { return 0; }

extern "C" bool fn_021490c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021490d4(void*) {}

extern "C" void* fn_021490d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02149274(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487d00, data_10487d04, data_1002d34c, Token,
                            data_10485ed4, data_10486d3c, data_1002d33c, Token, data_10485ed0,
                            data_10486d38, data_1002d32c);

extern "C" bool fn_0214927c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
