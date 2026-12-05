#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02ba8f88(void* p) { return true; }

extern "C" bool fn_02ba8fa0(void* p) { return true; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" unsigned char data_101b5778[];

extern "C" void fn_02ba9be4(void* self, int flags) {
    if (self != 0) {
        void* member = (char*)self + 4;
        *(unsigned char**)((char*)self + 20) = data_101b5778;
        fn_030eb73c(member, 2);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" bool fn_02ba9c44(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02ba9c88(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02ba9ccc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ba9cd8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ba9ce4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02ba9cf0(void*) { return false; }

extern "C" bool fn_02ba9cf8(void*) { return false; }

extern "C" bool fn_02ba9d00(void* p) { return true; }

extern "C" bool fn_02ba9d08(void*, void*) { return true; }

extern "C" void fn_02ba9d14(void*) {}

extern "C" bool fn_02ba9d18(void* p) { return false; }

extern "C" bool fn_02ba9d20(void* p) { return false; }

extern "C" bool fn_02ba9d28(void*) { return true; }

extern "C" void fn_02ba9d30(void*) {}

extern "C" void* fn_02ba9d34(void*, void*) { return 0; }

extern "C" int fn_02ba9d3c(const void*) { return 0; }

extern "C" bool fn_02ba9d44(void*, void*, void*) { return true; }

extern "C" void* fn_02ba9d4c(const void*) { return 0; }

extern "C" bool fn_02ba9d54(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ba9d68(void*) {}

extern "C" void* fn_02ba9d6c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02baa094(void*, const void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02baa09c(void* storage) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fc18, data_1049057c, data_101b5440, Token,
                            data_10485ed4, data_10486d3c, data_101b5430, Token, data_10485ed0,
                            data_10486d38, data_101b5420);

extern "C" bool fn_02baa0dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
