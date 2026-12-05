#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02419b50(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02419ba4(void* p) { return true; }

extern "C" unsigned char data_100aeed8[];

extern "C" unsigned char data_100aeed0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_0241a21c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100aeed8;
        fn_030e9d18(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100aeed0;
    }
    fn_030e9aa8(self, (char*)self + 20, &key);
}

extern "C" bool fn_0241a4c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0241a4d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0241a4dc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0241a4e8(void* p) { return false; }

extern "C" bool fn_0241a4f0(void* p) { return false; }

extern "C" bool fn_0241a4f8(void* p) { return true; }

extern "C" bool fn_0241a500(void* p) { return false; }

extern "C" bool fn_0241a508(void* p) { return false; }

extern "C" bool fn_0241a510(void* p) { return true; }

extern "C" void* fn_0241a51c(void*, void*) { return 0; }

extern "C" int fn_0241a524(const void*) { return 0; }

extern "C" bool fn_0241a52c(void* p) { return true; }

extern "C" void* fn_0241a534(const void*) { return 0; }

extern "C" bool fn_0241a53c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0241a550(void*) {}

extern "C" void* fn_0241a554(const void*, unsigned int) { return 0; }

extern "C" bool fn_0241a55c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048900c, data_10489010, data_100aee5c, Token,
                            data_10485ed4, data_10486d3c, data_100aee4c, Token, data_10485ed0,
                            data_10486d38, data_100aee3c);

extern "C" bool fn_0241a564(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
