#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_02420b68(void* p) { return (char*)p + 16; }

extern "C" void fn_024211a0(void* object, unsigned flags);

extern "C" void fn_02420c14(void* object, unsigned flags) {
    teardown::destroy<fn_024211a0, 0, 0>(object, flags);
}

extern "C" unsigned char data_100b07a0[];

extern "C" unsigned char data_100b0798[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02421aa8(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02420d60(void* self) {
    SafeString key;
    if (true) {
        fn_02421aa8(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b07a0;
        fn_030e9be0(self, (char*)self + 72, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b0798;
    }
    fn_030e9be0(self, (char*)self + 76, &key);
}

extern "C" void* fn_02420e40(void* p) { return (char*)p + 80; }

extern "C" bool fn_02420e9c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02420ea8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02420eb4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02420ec0(void* p) { return false; }

extern "C" bool fn_02420ec8(void* p) { return false; }

extern "C" bool fn_02420ed0(void* p) { return true; }

extern "C" bool fn_02420ed8(void* p) { return false; }

extern "C" bool fn_02420ee0(void* p) { return false; }

extern "C" bool fn_02420ee8(void* p) { return true; }

extern "C" void* fn_02420ef4(void*, void*) { return 0; }

extern "C" int fn_02420efc(const void*) { return 0; }

extern "C" bool fn_02420f04(void* p) { return true; }

extern "C" void* fn_02420f0c(const void*) { return 0; }

extern "C" bool fn_02420f14(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02420f28(void*) {}

extern "C" void* fn_02420f2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02420f34(void*, const void*) { return true; }

extern "C" unsigned fn_02420f44(void* p) { return *(unsigned*)(*(char**)((char*)p + 16) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048abcc, data_1048abd0, data_100b0778, Pointer,
                            data_10487038, data_10487034, data_100b0768, Pointer, data_10485ed4,
                            data_10486d3c, data_100b0758, Pointer, data_10485ed0, data_10486d38,
                            data_100b0748);

extern "C" bool fn_02420f70(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
