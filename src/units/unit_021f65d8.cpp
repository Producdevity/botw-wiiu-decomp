#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void fn_021f64ec(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" void fn_021f6594() {}

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_1004f1e4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021f6598(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004f1e4;
    }
    fn_030ea284(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104ab804;

extern "C" float data_104ab808;

extern "C" float data_104ab80c;

extern "C" unsigned data_104ab810;

extern "C" const float data_1004f1f8;

extern "C" const float data_1004f1fc;

extern "C" void fn_021f65d8() {
    data_104ab804 = 0;
    data_104ab808 = data_1004f1f8;
    data_104ab80c = data_1004f1fc;
    data_104ab810 = 0x8004efu;
}

extern "C" bool fn_021f6618(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021f6624(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021f6630(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021f663c(void* p) { return false; }

extern "C" bool fn_021f6644(void* p) { return false; }

extern "C" bool fn_021f664c(void* p) { return true; }

extern "C" bool fn_021f6654(void* p) { return false; }

extern "C" bool fn_021f665c(void* p) { return false; }

extern "C" bool fn_021f6664(void* p) { return true; }

extern "C" void* fn_021f6670(void*, void*) { return 0; }

extern "C" int fn_021f6678(const void*) { return 0; }

extern "C" bool fn_021f6680(void* p) { return true; }

extern "C" void* fn_021f6688(const void*) { return 0; }

extern "C" bool fn_021f6690(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021f66a4(void*) {}

extern "C" void* fn_021f66a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f66b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_10488980, data_10488984, data_1004f180, Pointer,
                               data_10488988, data_1048898c, data_1004f190, Pointer, data_10485ecc,
                               data_10487120, data_1004f150);

extern "C" bool fn_021f6730(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_021f67ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
