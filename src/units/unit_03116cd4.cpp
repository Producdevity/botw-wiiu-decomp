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

extern "C" void* fn_031162b8(void* storage) {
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

extern "C" unsigned char data_102821fc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_03116c8c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_102821fc;
    }
    fn_030e9d18(self, (char*)self + 16, &key);
}

extern "C" bool fn_03116d28(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03116d34(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03116d40(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03116d4c(void* p) { return false; }

extern "C" bool fn_03116d54(void* p) { return false; }

extern "C" bool fn_03116d5c(void* p) { return true; }

extern "C" bool fn_03116d64(void* p) { return true; }

extern "C" bool fn_03116d6c(void* p) { return false; }

extern "C" bool fn_03116d74(void* p) { return false; }

extern "C" bool fn_03116d7c(void* p) { return true; }

extern "C" void* fn_03116d88(void*, void*) { return 0; }

extern "C" int fn_03116d90(const void*) { return 0; }

extern "C" bool fn_03116d98(void* p) { return true; }

extern "C" void* fn_03116da0(const void*) { return 0; }

extern "C" bool fn_03116da8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03116dbc(void*) {}

extern "C" void* fn_03116dc0(const void*, unsigned int) { return 0; }

extern "C" bool fn_03116dc8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104881d4, data_104881d0, data_102821c8, Token,
                            data_10485ed4, data_10486d3c, data_102821b8, Token, data_10485ed0,
                            data_10486d38, data_102821a8);

extern "C" bool fn_03116dd0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
