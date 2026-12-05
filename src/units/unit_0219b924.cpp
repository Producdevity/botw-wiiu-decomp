#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0219ab28(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* handle = bytes + 0x48;
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 0x64), 2);
        fn_0378da14(handle);
        fn_030eb73c(bytes + 4, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int fn_0219ab9c(void* object) {
    *(char**)(*(char**)((char*)object + 16)) = (char*)object + 184;
    return 1;
}

extern "C" bool fn_0219c03c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0219c080(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0219c0c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0219c0d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0219c0dc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0219c0e8(void* p) { return false; }

extern "C" bool fn_0219c0f0(void* p) { return false; }

extern "C" bool fn_0219c0f8(void* p) { return true; }

extern "C" bool fn_0219c100(void* p) { return false; }

extern "C" bool fn_0219c108(void* p) { return false; }

extern "C" bool fn_0219c110(void* p) { return true; }

extern "C" void* fn_0219c11c(void*, void*) { return 0; }

extern "C" int fn_0219c124(const void*) { return 0; }

extern "C" bool fn_0219c12c(void* p) { return true; }

extern "C" void* fn_0219c134(const void*) { return 0; }

extern "C" bool fn_0219c13c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0219c150(void*) {}

extern "C" void* fn_0219c154(const void*, unsigned int) { return 0; }

extern "C" bool fn_0219c62c(void*, const void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0219c634(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104882ec, data_104882f0, data_1003c364, Token,
                            data_10485ed4, data_10486d3c, data_1003c324, Token, data_10485ed0,
                            data_10486d38, data_1003c314);

extern "C" bool fn_0219c6ec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
