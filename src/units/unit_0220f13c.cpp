#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021fd2dc(void* object, unsigned flags);

extern "C" void fn_0220ef84(void* object, unsigned flags) {
    teardown::destroy<fn_021fd2dc, 0, 0>(object, flags);
}

extern "C" unsigned char data_10054e3c[];

extern "C" unsigned char data_10054e2c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021fd350(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_0220f0c0(void* self) {
    SafeString key;
    if (true) {
        fn_021fd350(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10054e3c;
        fn_030e9be0(self, (char*)self + 36, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10054e2c;
    }
    fn_030e9be0(self, (char*)self + 40, &key);
}

extern "C" unsigned data_104acc60;

extern "C" float data_104acc64;

extern "C" float data_104acc68;

extern "C" unsigned data_104acc6c;

extern "C" const float data_10054e4c;

extern "C" const float data_10054e50;

extern "C" void fn_0220f13c() {
    data_104acc60 = 0;
    data_104acc64 = data_10054e4c;
    data_104acc68 = data_10054e50;
    data_104acc6c = 0x8004efu;
}

extern "C" bool fn_0220f17c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220f188(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0220f194(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220f1a0(void*) { return false; }

extern "C" bool fn_0220f1a8(void*) { return false; }

extern "C" bool fn_0220f1b0(void* p) { return true; }

extern "C" bool fn_0220f1b8(void* p) { return false; }

extern "C" bool fn_0220f1c0(void* p) { return false; }

extern "C" bool fn_0220f1c8(void*) { return true; }

extern "C" void fn_0220f1d0(void*) {}

extern "C" void* fn_0220f1d4(void*, void*) { return 0; }

extern "C" int fn_0220f1dc(const void*) { return 0; }

extern "C" bool fn_0220f1e4(void*, void*, void*) { return true; }

extern "C" void* fn_0220f1ec(const void*) { return 0; }

extern "C" bool fn_0220f1f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0220f208(void*) {}

extern "C" void* fn_0220f20c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0220f214(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488bd0, data_10488bd4, data_10054e18, Pointer,
                            data_10488a34, data_10488a38, data_10054e08, Pointer, data_10485ed4,
                            data_10486d3c, data_10054df8, Pointer, data_10485ed0, data_10486d38,
                            data_10054de8);

extern "C" bool fn_0220f21c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
