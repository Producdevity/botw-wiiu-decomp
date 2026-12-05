#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021c6bec(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021c6c40(void* p) { return true; }

typedef void (*Method)(void*);

extern "C" void* fn_021c6c48(void* object);

extern "C" void fn_031cb974(int manager, int value);

extern "C" int data_1046d3ac;

namespace {
struct Source {
    unsigned char padding_0[0x10];
    int* value;
};

struct Table {
    unsigned char padding_0[0x264];
    Method method_264;
};

struct Target {
    unsigned char padding_0[0xC];
    Table* table;
};
} // namespace

extern "C" void fn_021c6f00(void* object) {
    fn_031cb974(data_1046d3ac, *((Source*)object)->value);
    if (data_1046d3ac != 0) {
        Target* target = (Target*)fn_021c6c48(object);
        if (target != 0) {
            target->table->method_264(target);
        }
    }
}

extern "C" bool fn_021c7b1c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021c7b60(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021c7ba4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021c7bb0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021c7bbc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021c7bc8(void* p) { return false; }

extern "C" bool fn_021c7bd0(void* p) { return false; }

extern "C" bool fn_021c7bd8(void* p) { return true; }

extern "C" bool fn_021c7be0(void* p) { return false; }

extern "C" bool fn_021c7be8(void* p) { return false; }

extern "C" bool fn_021c7bf0(void* p) { return true; }

extern "C" void* fn_021c7bfc(void*, void*) { return 0; }

extern "C" int fn_021c7c04(const void*) { return 0; }

extern "C" bool fn_021c7c0c(void* p) { return true; }

extern "C" void* fn_021c7c14(const void*) { return 0; }

extern "C" bool fn_021c7c1c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021c7c30(void*) {}

extern "C" void* fn_021c7c34(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c7f5c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104885c0, data_104885c4, data_10044320, Token,
                            data_10485ed4, data_10486d3c, data_10044310, Token, data_10485ed0,
                            data_10486d38, data_10044300);

extern "C" bool fn_021c7f64(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
