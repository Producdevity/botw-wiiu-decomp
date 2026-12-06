#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02386174(void* storage) {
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

extern "C" unsigned char data_100953b0[];

extern "C" void* fn_023861b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100953b0;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02386220(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef int s32;

extern "C" int fn_02386274(void*);

extern "C" void fn_0307359c(void*);

namespace {
struct Object {
    char unknown_0[0x10];
    void** slot;
};
} // namespace

extern "C" s32 fn_023862a8(void* object) {
    void** slot;
    s32 index;

    slot = static_cast<Object*>(object)->slot;
    if (slot == 0 || (index = fn_02386274(*slot), index == -1)) {
        return 0;
    }
    fn_0307359c((void*)index);
    return 1;
}

extern "C" bool fn_023862fc(void*, void*) { return true; }

extern "C" bool fn_02386680(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_023866c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023866d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023866dc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023866e8(void*) { return false; }

extern "C" bool fn_023866f0(void*) { return false; }

extern "C" void fn_023866fc(void*) {}

extern "C" bool fn_02386700(void* p) { return false; }

extern "C" bool fn_02386708(void* p) { return false; }

extern "C" bool fn_02386710(void*) { return true; }

extern "C" void fn_02386718(void*) {}

extern "C" void* fn_0238671c(void*, void*) { return 0; }

extern "C" int fn_02386724(const void*) { return 0; }

extern "C" bool fn_0238672c(void*, void*, void*) { return true; }

extern "C" void* fn_02386734(const void*) { return 0; }

extern "C" bool fn_0238673c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02386750(void*) {}

extern "C" void* fn_02386754(const void*, unsigned int) { return 0; }

extern "C" bool fn_023868f0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a2f0, data_1048a2f4, data_10095380, Token,
                            data_10485ed4, data_10486d3c, data_10095370, Token, data_10485ed0,
                            data_10486d38, data_10095360);

extern "C" bool fn_023868f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
