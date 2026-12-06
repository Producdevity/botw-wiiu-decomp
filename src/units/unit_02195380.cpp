#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_032676b0(void*, const void*);

extern "C" unsigned char data_1003b474[];

extern "C" void* fn_0219527c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_032676b0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003b474;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021952e0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

namespace {
struct Entry {
    unsigned char unknown_0[0x6C];
    int state;
};
} // namespace

extern "C" int fn_03267614(void*);

extern "C" void fn_03267784(void*);

extern "C" void fn_0219533c(void* object) {
    fn_03267784(object);
    Entry* entry = (Entry*)fn_03267614(object);
    if (entry != 0) {
        entry->state = 2;
    }
}

extern "C" unsigned data_104a6fa4;

extern "C" float data_104a6fa8;

extern "C" float data_104a6fac;

extern "C" unsigned data_104a6fb0;

extern "C" const float data_1003b46c;

extern "C" const float data_1003b470;

extern "C" void fn_02195380() {
    data_104a6fa4 = 0;
    data_104a6fa8 = data_1003b46c;
    data_104a6fac = data_1003b470;
    data_104a6fb0 = 0x8004efu;
}

extern "C" bool fn_021953c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021953cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021953d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021953e4(void*) { return false; }

extern "C" bool fn_021953ec(void*) { return false; }

extern "C" bool fn_021953f4(void* p) { return true; }

extern "C" bool fn_021953fc(void*, void*) { return true; }

extern "C" bool fn_02195404(void* p) { return false; }

extern "C" bool fn_0219540c(void* p) { return false; }

extern "C" bool fn_02195414(void*) { return true; }

extern "C" void fn_0219541c(void*) {}

extern "C" void* fn_02195420(void*, void*) { return 0; }

extern "C" int fn_02195428(const void*) { return 0; }

extern "C" bool fn_02195430(void*, void*, void*) { return true; }

extern "C" void* fn_02195438(const void*) { return 0; }

extern "C" bool fn_02195440(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02195454(void*) {}

extern "C" void* fn_02195458(const void*, unsigned int) { return 0; }

extern "C" bool fn_02195460(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048827c, data_10488280, data_1003b45c, Pointer,
                            data_10486efc, data_10486f00, data_1003b44c, Pointer, data_10485ed4,
                            data_10486d3c, data_1003b43c, Pointer, data_10485ed0, data_10486d38,
                            data_1003b42c);

extern "C" bool fn_02195468(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
