#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_024328f0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02432944(void* p) { return true; }

extern "C" void fn_02c64378(void*);

extern "C" void fn_0243294c(void* self, void* params) { fn_02c64378(self); }

extern "C" void fn_02432950() {}

extern "C" void fn_02432954() {}

extern "C" bool fn_02434a50(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02434a94(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02434ad8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02434b1c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02434b60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02434b6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02434b78(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02434b84(void* p) { return false; }

extern "C" bool fn_02434b8c(void* p) { return false; }

extern "C" bool fn_02434b94(void* p) { return true; }

extern "C" bool fn_02434b9c(void* p) { return false; }

extern "C" bool fn_02434ba4(void* p) { return false; }

extern "C" bool fn_02434bac(void* p) { return true; }

extern "C" void* fn_02434bb8(void*, void*) { return 0; }

extern "C" int fn_02434bc0(const void*) { return 0; }

extern "C" bool fn_02434bc8(void* p) { return true; }

extern "C" void* fn_02434bd0(const void*) { return 0; }

extern "C" bool fn_02434bd8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02434bec(void*) {}

extern "C" void* fn_02434bf0(const void*, unsigned int) { return 0; }

extern "C" bool fn_024353e8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104899a4, data_104899a8, data_100b436c, Pointer,
                            data_1048999c, data_104899a0, data_100b435c, Pointer, data_10487130,
                            data_10487158, data_100b433c, Token, data_10485ed4, data_10486d3c,
                            data_100b432c, Token, data_10485ed0, data_10486d38, data_100b431c);

extern "C" bool fn_024353f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned fn_02435538(void* p) { return *(unsigned*)((char*)p + 124); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02435540(void* storage) {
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
