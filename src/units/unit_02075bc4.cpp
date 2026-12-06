#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02074870(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_02074c58(void*);

extern "C" void fn_02074d90(void*, void*, float);

extern "C" float data_1000c968;

namespace {
struct Source {
    float* value;
};

struct Object {
    char unknown_0[0x18];
    float* source;
    char unknown_1c[0x670 - 0x1C];
    char state[0x3C];
    float value_6ac;
};
} // namespace

extern "C" void fn_02074fd0(void* object) {
    Object* self = (Object*)object;
    fn_02074c58(self);
    fn_02074d90(self, self->state, data_1000c968);
    self->value_6ac = *self->source;
}

extern "C" unsigned char data_1000c9a0[];

extern "C" unsigned char data_1000c9bc[];

extern "C" unsigned char data_1000c9ac[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_0207551c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1000c9bc;
            key.string = (const char*)data_1000c9a0;
            key_ref = &key;
            fn_030e9aa8(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ea03c(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000c9ac;
    }
    last_ref = key_ref;
    fn_030ea03c(self, (char*)self + 28, last_ref);
}

extern "C" bool fn_02075c54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02075c60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02075c6c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02075c78(void*) { return false; }

extern "C" bool fn_02075c80(void*) { return false; }

extern "C" bool fn_02075c88(void*) { return true; }

extern "C" bool fn_02075c90(void*) { return false; }

extern "C" bool fn_02075c98(void*) { return true; }

extern "C" void* fn_02075ca4(void*, void*) { return 0; }

extern "C" int fn_02075cac(const void*) { return 0; }

extern "C" bool fn_02075cb4(void*) { return true; }

extern "C" void* fn_02075cbc(const void*) { return 0; }

extern "C" bool fn_02075cc4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02075cd8(void*) {}

extern "C" void* fn_02075cdc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02075ce4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486e94, data_10486e98, data_1000c918, Token,
                            data_10485ed4, data_10486d3c, data_1000c8c8, Token, data_10485ed0,
                            data_10486d38, data_1000c8b8);

extern "C" bool fn_02075cf0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
