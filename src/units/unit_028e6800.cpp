#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

typedef unsigned char u8;

extern "C" int fn_0253e5b4(void*);

namespace {
struct Object {
    char unknown_0[0xB0];
    u8 active;
};
} // namespace

extern "C" u8 fn_028e57bc(void* object) {
    Object* self = (Object*)object;

    int result = 0;

    if (self->active != 0 && fn_0253e5b4(self) != 0) {
        result = 1;
    }
    return result;
}

typedef int s32;

namespace {
struct Node {
    unsigned char unknown_0[0xB0];
    u8 enabled;
};
} // namespace

extern "C" int fn_0253e718(void*);

extern "C" u8 fn_028e5804(void* object) {
    Node* node = (Node*)object;
    s32 result = 0;
    if (node->enabled != 0 && fn_0253e718(object) != 0) {
        result = 1;
    }
    return result;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028e5950(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_028e59a4(void* p) { return true; }

extern "C" bool fn_028e6a28(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_028e6a6c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_028e6ab0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028e6c24(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028e6c30(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028e6c3c(void* p) { return false; }

extern "C" bool fn_028e6c44(void* p) { return false; }

extern "C" bool fn_028e6c4c(void* p) { return true; }

extern "C" bool fn_028e6c54(void* p) { return false; }

extern "C" bool fn_028e6c5c(void* p) { return false; }

extern "C" bool fn_028e6c64(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028e70e8(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_028e70f0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028e7110(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028e7118(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dbb4, data_1048dbb0, data_1015b700, Token,
                            data_10485ed8, data_10486e88, data_1015b6f0, Token, data_10485ed0,
                            data_10486d38, data_1015b6e0);

extern "C" bool fn_028e7124(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
