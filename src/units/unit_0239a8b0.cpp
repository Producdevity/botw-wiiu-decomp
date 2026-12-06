#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0239a0ec(void*, const void*);

extern "C" unsigned char data_10098c50[];

extern "C" void* fn_0239a418(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0239a0ec(storage, a);
    *(const void**)((char*)storage + 12) = data_10098c50;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_0239a158(void* object, unsigned flags);

extern "C" void fn_0239a484(void* object, unsigned flags) {
    teardown::destroy<fn_0239a158, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0239a238(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10098c40;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x14];
    unsigned char member_14[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0239a4e8(void* object) {
    TypeRecord record;

    fn_0239a238(object);
    record.base = &data_10263910;
    record.type = &data_10098c40;
    fn_030e9b44(object, static_cast<SubobjectOwner*>(object)->member_14, &record.type);
}

extern "C" unsigned data_104bee28;

extern "C" float data_104bee2c;

extern "C" float data_104bee30;

extern "C" unsigned data_104bee34;

extern "C" const float data_10098c48;

extern "C" const float data_10098c4c;

extern "C" void fn_0239a8b0() {
    data_104bee28 = 0;
    data_104bee2c = data_10098c48;
    data_104bee30 = data_10098c4c;
    data_104bee34 = 0x8004efu;
}

extern "C" bool fn_0239a8f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239a8fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0239a908(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0239a914(void*) { return false; }

extern "C" bool fn_0239a91c(void*) { return false; }

extern "C" bool fn_0239a924(void* p) { return true; }

extern "C" bool fn_0239a92c(void* p) { return false; }

extern "C" bool fn_0239a934(void* p) { return false; }

extern "C" bool fn_0239a93c(void*) { return true; }

extern "C" void fn_0239a944(void*) {}

extern "C" void* fn_0239a948(void*, void*) { return 0; }

extern "C" int fn_0239a950(const void*) { return 0; }

extern "C" bool fn_0239a958(void*, void*, void*) { return true; }

extern "C" void* fn_0239a960(const void*) { return 0; }

extern "C" bool fn_0239a968(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0239a97c(void*) {}

extern "C" void* fn_0239a980(const void*, unsigned int) { return 0; }

extern "C" bool fn_0239a988(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a424, data_1048a428, data_10098c30, Pointer,
                            data_1048a41c, data_1048a420, data_10098c20, Pointer, data_10485ed4,
                            data_10486d3c, data_10098c00, Pointer, data_10485ed0, data_10486d38,
                            data_10098bf0);

extern "C" bool fn_0239a990(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
