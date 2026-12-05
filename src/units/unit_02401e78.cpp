#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b61568((char*)object + 0x94, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02401490(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_024014f0(void* p) { return true; }

extern "C" unsigned char data_100aa6e4[];

extern "C" unsigned char data_100aa6f4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02401e04(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100aa6e4;
        fn_030e9be0(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100aa6f4;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02401ecc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02401ed8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02401ee4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02401ef0(void* p) { return false; }

extern "C" bool fn_02401ef8(void* p) { return false; }

extern "C" bool fn_02401f00(void* p) { return true; }

extern "C" bool fn_02401f08(void* p) { return false; }

extern "C" bool fn_02401f10(void* p) { return false; }

extern "C" bool fn_02401f18(void* p) { return true; }

extern "C" void* fn_02401f24(void*, void*) { return 0; }

extern "C" int fn_02401f2c(const void*) { return 0; }

extern "C" bool fn_02401f34(void* p) { return true; }

extern "C" void* fn_02401f3c(const void*) { return 0; }

extern "C" bool fn_02401f44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02401f58(void*) {}

extern "C" void* fn_02401f5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02401f64(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a9bc, data_1048a9b8, data_100aa6a4, Token,
                            data_10485ed4, data_10486d3c, data_100aa694, Token, data_10485ed0,
                            data_10486d38, data_100aa684);

extern "C" bool fn_02401f6c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
