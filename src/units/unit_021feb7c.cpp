#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10051108;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_021ead54(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021fe910(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021ead54(storage, a);
    *(const void**)((char*)storage + 12) = &data_10051108;
    void* member = (char*)storage + 40;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_021eadec(void* object, unsigned flags);

extern "C" void fn_021fe9a4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_021eadec, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104abf08;

extern "C" float data_104abf0c;

extern "C" float data_104abf10;

extern "C" unsigned data_104abf14;

extern "C" const float data_10051100;

extern "C" const float data_10051104;

extern "C" void fn_021feb7c() {
    data_104abf08 = 0;
    data_104abf0c = data_10051100;
    data_104abf10 = data_10051104;
    data_104abf14 = 0x8004efu;
}

extern "C" bool fn_021febbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021febc8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021febd4(void* p) { return false; }

extern "C" bool fn_021febdc(void* p) { return false; }

extern "C" bool fn_021febe4(void* p) { return true; }

extern "C" bool fn_021febec(void* p) { return false; }

extern "C" bool fn_021febf4(void* p) { return false; }

extern "C" bool fn_021febfc(void* p) { return true; }

extern "C" void* fn_021fec08(void*, void*) { return 0; }

extern "C" int fn_021fec10(const void*) { return 0; }

extern "C" bool fn_021fec18(void* p) { return true; }

extern "C" void* fn_021fec20(const void*) { return 0; }

extern "C" bool fn_021fec28(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021fec3c(void*) {}

extern "C" void* fn_021fec40(const void*, unsigned int) { return 0; }

extern "C" bool fn_021fedf8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488a5c, data_10488a60, data_100510e4, Pointer,
                            data_1048888c, data_10488890, data_100510d4, Pointer, data_10485ed4,
                            data_10486d3c, data_100510c4, Pointer, data_10485ed0, data_10486d38,
                            data_100510b4);

extern "C" bool fn_021fee00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
