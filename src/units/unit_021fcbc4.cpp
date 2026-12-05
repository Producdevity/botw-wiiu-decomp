#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100509a4[];

extern "C" void* fn_021fc9f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100509a4;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021fca60(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021fcab4(void*, void*) { return true; }

extern "C" void fn_021fcb80(void*) {}

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_10050988[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021fcb84(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10050988;
    }
    fn_030ea284(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104abae8;

extern "C" float data_104abaec;

extern "C" float data_104abaf0;

extern "C" unsigned data_104abaf4;

extern "C" const float data_1005099c;

extern "C" const float data_100509a0;

extern "C" void fn_021fcbc4() {
    data_104abae8 = 0;
    data_104abaec = data_1005099c;
    data_104abaf0 = data_100509a0;
    data_104abaf4 = 0x8004efu;
}

extern "C" bool fn_021fcc04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021fcc10(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021fcc1c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021fcc28(void*) { return false; }

extern "C" bool fn_021fcc30(void*) { return false; }

extern "C" bool fn_021fcc38(void* p) { return true; }

extern "C" bool fn_021fcc40(void* p) { return false; }

extern "C" bool fn_021fcc48(void* p) { return false; }

extern "C" bool fn_021fcc50(void*) { return true; }

extern "C" void fn_021fcc58(void*) {}

extern "C" void* fn_021fcc5c(void*, void*) { return 0; }

extern "C" int fn_021fcc64(const void*) { return 0; }

extern "C" bool fn_021fcc6c(void*, void*, void*) { return true; }

extern "C" void* fn_021fcc74(const void*) { return 0; }

extern "C" bool fn_021fcc7c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021fcc90(void*) {}

extern "C" void* fn_021fcc94(const void*, unsigned int) { return 0; }

extern "C" bool fn_021fcc9c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488a28, data_10488a2c, data_10050968, Token,
                            data_10485ed4, data_10486d3c, data_10050958, Token, data_10485ed0,
                            data_10486d38, data_10050948);

extern "C" bool fn_021fcca4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
