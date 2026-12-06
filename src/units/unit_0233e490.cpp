#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" bool fn_0233c838(void* p) { return true; }

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

namespace {
struct PointerPairTarget {
    char unknown_0[0x10];
    void** first;
    void** second;
};
} // namespace

extern "C" void fn_0233c8b4(void* object) {
    if (fn_03794838(object, *static_cast<PointerPairTarget*>(object)->first,
                    *static_cast<PointerPairTarget*>(object)->second) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" void fn_0233c900() {}

extern "C" unsigned char data_10088b58[];

extern "C" unsigned char data_10088b64[];

extern "C" unsigned char data_10088b70[];

extern "C" unsigned char data_10088b50[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

struct Fn0233c904Self {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_0233c904(void* object) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10088b58;
    if (true) {
        fn_030e9b44(object, &static_cast<Fn0233c904Self*>(object)->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10088b64;
    }
    if (true) {
        fn_030e9b44(object, &static_cast<Fn0233c904Self*>(object)->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10088b70;
    }
    if (true) {
        fn_030e9d18(object, &static_cast<Fn0233c904Self*>(object)->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10088b50;
    }
    fn_030e9aa8(object, &static_cast<Fn0233c904Self*>(object)->params[3], &key);
}

extern "C" bool fn_0233c9b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0233c9c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0233c9d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0233c9dc(void* p) { return false; }

extern "C" bool fn_0233c9e4(void* p) { return false; }

extern "C" bool fn_0233c9ec(void* p) { return true; }

extern "C" bool fn_0233c9f4(void* p) { return false; }

extern "C" bool fn_0233c9fc(void* p) { return false; }

extern "C" bool fn_0233ca04(void* p) { return true; }

extern "C" void* fn_0233ca10(void*, void*) { return 0; }

extern "C" int fn_0233ca18(const void*) { return 0; }

extern "C" bool fn_0233ca20(void* p) { return true; }

extern "C" void* fn_0233ca28(const void*) { return 0; }

extern "C" bool fn_0233ca30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0233ca44(void*) {}

extern "C" void* fn_0233ca48(const void*, unsigned int) { return 0; }

extern "C" bool fn_0233ca50(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487f8c, data_10487f90, data_10088b3c, Token,
                            data_10485ed4, data_10486d3c, data_10088b2c, Token, data_10485ed0,
                            data_10486d38, data_10088b1c);

extern "C" bool fn_0233ca58(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0233cb14(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

namespace {
struct Owner {
    unsigned char unknown_0[0x4A6];
    unsigned short flags;
};
} // namespace

extern "C" int fn_0233d270(void** object) {
    static_cast<Owner*>(*object)->flags |= 2;
    return 1;
}

extern "C" bool fn_0233e6b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0233e6c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0233e6d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0233e6dc(void* p) { return false; }

extern "C" bool fn_0233e6e4(void* p) { return false; }

extern "C" bool fn_0233e6ec(void* p) { return true; }

extern "C" bool fn_0233e6f4(void* p) { return false; }

extern "C" bool fn_0233e6fc(void* p) { return true; }

extern "C" void* fn_0233e708(void*, void*) { return 0; }

extern "C" int fn_0233e710(const void*) { return 0; }

extern "C" bool fn_0233e718(void* p) { return true; }

extern "C" void* fn_0233e720(const void*) { return 0; }

extern "C" bool fn_0233e728(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0233e73c(void*) {}

extern "C" void* fn_0233e740(const void*, unsigned int) { return 0; }

extern "C" bool fn_0233e748(void*, const void*) { return true; }
