#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02400c2c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_02400d50(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02400da4(void* p) { return true; }

extern "C" unsigned char data_100aa55c[];

extern "C" unsigned char data_100aa568[];

extern "C" unsigned char data_100aa550[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_023fea2c(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_02401008(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_023fea2c(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100aa55c;
            fn_030e9be0(self, (char*)self + 24, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100aa568;
        }
        fn_030e9aa8(self, (char*)self + 28, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100aa55c;
        key.string = (const char*)data_100aa550;
    }
    fn_030e9aa8(self, (char*)self + 36, &key);
}

extern "C" bool fn_02401188(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02401194(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024011a0(void* p) { return false; }

extern "C" bool fn_024011a8(void* p) { return false; }

extern "C" bool fn_024011b0(void* p) { return true; }

extern "C" bool fn_024011b8(void* p) { return false; }

extern "C" bool fn_024011c0(void* p) { return false; }

extern "C" bool fn_024011c8(void* p) { return true; }

extern "C" void* fn_024011d4(void*, void*) { return 0; }

extern "C" int fn_024011dc(const void*) { return 0; }

extern "C" bool fn_024011e4(void* p) { return true; }

extern "C" void* fn_024011ec(const void*) { return 0; }

extern "C" bool fn_024011f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02401208(void*) {}

extern "C" void* fn_0240120c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02401214(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a9b0, data_1048a9b4, data_100aa53c, Pointer,
                            data_10487388, data_10487384, data_100aa52c, Pointer, data_10487130,
                            data_10487158, data_100aa51c, Token, data_10485ed4, data_10486d3c,
                            data_100aa50c, Token, data_10485ed0, data_10486d38, data_100aa4fc);

extern "C" bool fn_0240121c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
