#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102a9adc[];

extern "C" void* fn_032d5cd8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_102a9adc;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032d5d44(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032d5d98(void*, void*) { return true; }

extern "C" void fn_033053bc(void* entry, void* value);

extern "C" void fn_030ea2cc(void* object);

namespace {
struct VTable {
    char unknown_0[0x414];
    void* (*get_entry)(void*);
};
struct Owner {
    char unknown_0[0xE8];
    VTable* vtable;
};
struct OwnerEntryTarget {
    Owner* owner;
    char unknown_4[0xC];
    void* value;
};
} // namespace

extern "C" void fn_032d5da0(void* object) {
    Owner* owner = static_cast<OwnerEntryTarget*>(object)->owner;
    void* entry = owner->vtable->get_entry(owner);
    if (entry != 0) {
        fn_033053bc(entry, static_cast<OwnerEntryTarget*>(object)->value);
    }
    fn_030ea2cc(object);
}

extern "C" unsigned data_1054d414;

extern "C" float data_1054d418;

extern "C" float data_1054d41c;

extern "C" unsigned data_1054d420;

extern "C" const float data_102a9ad4;

extern "C" const float data_102a9ad8;

extern "C" void fn_032d5f5c() {
    data_1054d414 = 0;
    data_1054d418 = data_102a9ad4;
    data_1054d41c = data_102a9ad8;
    data_1054d420 = 0x8004efu;
}

extern "C" bool fn_032d5f9c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_032d5fe0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032d5fec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032d5ff8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032d6004(void*) { return false; }

extern "C" bool fn_032d600c(void*) { return false; }

extern "C" bool fn_032d6014(void* p) { return true; }

extern "C" void fn_032d601c(void*) {}

extern "C" bool fn_032d6020(void* p) { return false; }

extern "C" bool fn_032d6028(void* p) { return false; }

extern "C" bool fn_032d6030(void*) { return true; }

extern "C" void fn_032d6038(void*) {}

extern "C" void* fn_032d603c(void*, void*) { return 0; }

extern "C" int fn_032d6044(const void*) { return 0; }

extern "C" bool fn_032d604c(void*, void*, void*) { return true; }

extern "C" void* fn_032d6054(const void*) { return 0; }

extern "C" bool fn_032d605c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032d6070(void*) {}

extern "C" void* fn_032d6074(const void*, unsigned int) { return 0; }

extern "C" bool fn_032d6210(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104900e0, data_10492d18, data_102a9abc, Token,
                            data_10485ed4, data_10486d3c, data_102a9aac, Token, data_10485ed0,
                            data_10486d38, data_102a9a9c);

extern "C" bool fn_032d6218(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
