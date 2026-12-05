#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_021063d0(void* p) { return false; }

extern "C" bool fn_021063d8(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_021063e0(void* storage) {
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

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10021dd4[];

extern "C" void* fn_02106420(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10021dd4;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02106490(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021064e4(void*, void*) { return true; }

extern "C" void fn_02106560(void*) {}

extern "C" unsigned char data_10021dac[];

extern "C" unsigned char data_10021dbc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02106564(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10021dac;
        fn_030e9be0(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10021dbc;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" unsigned data_1049f66c;

extern "C" float data_1049f670;

extern "C" float data_1049f674;

extern "C" unsigned data_1049f678;

extern "C" const float data_10021dcc;

extern "C" const float data_10021dd0;

extern "C" void fn_021065d8() {
    data_1049f66c = 0;
    data_1049f670 = data_10021dcc;
    data_1049f674 = data_10021dd0;
    data_1049f678 = 0x8004efu;
}

extern "C" bool fn_02106618(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02106624(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02106630(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0210663c(void*) { return false; }

extern "C" bool fn_02106644(void*) { return false; }

extern "C" bool fn_0210664c(void* p) { return true; }

extern "C" bool fn_02106654(void* p) { return false; }

extern "C" bool fn_0210665c(void* p) { return false; }

extern "C" bool fn_02106664(void*) { return true; }

extern "C" void fn_0210666c(void*) {}

extern "C" void* fn_02106670(void*, void*) { return 0; }

extern "C" int fn_02106678(const void*) { return 0; }

extern "C" bool fn_02106680(void*, void*, void*) { return true; }

extern "C" void* fn_02106688(const void*) { return 0; }

extern "C" bool fn_02106690(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021066a4(void*) {}

extern "C" void* fn_021066a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021066b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487884, data_10487888, data_10021d9c, Token,
                            data_10485ed4, data_10486d3c, data_10021d8c, Token, data_10485ed0,
                            data_10486d38, data_10021d7c);

extern "C" bool fn_021066b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
