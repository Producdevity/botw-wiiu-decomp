#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021cc944(void*, const void*);

extern "C" unsigned char data_10093580[];

extern "C" void* fn_0237a928(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(84);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021cc944(storage, a);
    *(const void**)((char*)storage + 12) = data_10093580;
    *(unsigned*)((char*)storage + 76) = 0;
    *(unsigned*)((char*)storage + 80) = 0;
    return storage;
}

extern "C" void fn_021cca40(void* object, unsigned flags);

extern "C" void fn_0237a998(void* object, unsigned flags) {
    teardown::destroy<fn_021cca40, 0, 0>(object, flags);
}

extern "C" unsigned char data_1009355c[];

extern "C" unsigned char data_10093568[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021ccea8(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0237aa5c(void* self) {
    SafeString key;
    if (true) {
        fn_021ccea8(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009355c;
        fn_030e9b44(self, (char*)self + 76, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10093568;
    }
    fn_030e9b44(self, (char*)self + 80, &key);
}

extern "C" bool fn_0237ac14(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0237ac20(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0237ac2c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0237ac38(void*) { return false; }

extern "C" bool fn_0237ac40(void*) { return false; }

extern "C" bool fn_0237ac48(void* p) { return true; }

extern "C" bool fn_0237ac50(void* p) { return false; }

extern "C" bool fn_0237ac58(void* p) { return false; }

extern "C" bool fn_0237ac60(void*) { return true; }

extern "C" void fn_0237ac68(void*) {}

extern "C" void* fn_0237ac6c(void*, void*) { return 0; }

extern "C" int fn_0237ac74(const void*) { return 0; }

extern "C" bool fn_0237ac7c(void*, void*, void*) { return true; }

extern "C" void* fn_0237ac84(const void*) { return 0; }

extern "C" bool fn_0237ac8c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0237aca0(void*) {}

extern "C" void* fn_0237aca4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0237acac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a268, data_1048a26c, data_1009354c, Pointer,
                            data_104880c0, data_104880c4, data_1009353c, Pointer, data_10485ed4,
                            data_10486d3c, data_1009352c, Pointer, data_10485ed0, data_10486d38,
                            data_1009351c);

extern "C" bool fn_0237acb4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
