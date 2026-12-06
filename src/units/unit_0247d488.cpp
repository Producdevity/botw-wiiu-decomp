#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"

extern "C" bool fn_0247c0c0(void* p) { return true; }

extern "C" void fn_0247c0c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef int s32;

extern "C" void* fn_02c1974c(void*, int);

namespace {
struct Entry {
    unsigned char unknown_0[0x1C];
    unsigned char payload[4];
};

struct OwnerKindContext {
    unsigned char unknown_0[8];
    void* owner;
    unsigned char unknown_c[0x34];
    s32 kind;
};
} // namespace

extern "C" void* fn_0247c7bc(void* object_ptr) {
    OwnerKindContext* object = static_cast<OwnerKindContext*>(object_ptr);
    if (object->kind == 0) {
        Entry* entry = (Entry*)fn_02c1974c(object->owner, 0);
        if (entry != 0) {
            return entry->payload;
        }
    }
    return 0;
}

extern "C" bool fn_0247d4fc(void* p) { return false; }

extern "C" const float data_100c06d8;

extern "C" float fn_0247d504(void* p) { return data_100c06d8; }

extern "C" bool fn_0247d510(void* p) { return false; }

extern "C" bool fn_0247d518(void* p) { return false; }

extern "C" bool fn_0247d524(void* p) { return true; }

extern "C" unsigned fn_0247d530(void* p) { return *(unsigned*)((char*)p + 44); }

extern "C" unsigned fn_0247d538(void* p) { return *(unsigned*)((char*)p + 48); }

extern "C" unsigned fn_0247d540(void* p) { return *(unsigned*)((char*)p + 52); }

extern "C" unsigned fn_0247d548(void* p) { return *(unsigned*)((char*)p + 60); }

extern "C" bool fn_0247d550(void* p) { return false; }

extern "C" bool fn_0247d558(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486a9c, data_1048b0b0, data_100c0690, Token,
                            data_1048624c, data_104864ac, data_100c0668, Token, data_1048623c,
                            data_104864a8, data_100c0648);

extern "C" bool fn_0247d568(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_02afac1c(void* context);

extern "C" void fn_0247c94c(void* context);

extern "C" void fn_0247d624(void* context) {
    __schedule_barrier();
    fn_02afac1c(context);
    fn_0247c94c(context);
}
