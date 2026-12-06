#include "botw/lookup_payload.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03479bc8(void*, void*);

extern "C" void* data_1046fe50;

namespace {
struct Object {
    char unknown_0[0x70];
    void* resource;
};
} // namespace

extern "C" void fn_029a0a30(void* object) {
    Object* self;
    void* resource;

    self = (Object*)object;
    resource = self->resource;
    if (resource != 0) {
        fn_03479bc8(data_1046fe50, resource);
        self->resource = 0;
    }
}

typedef int s32;

typedef unsigned char u8;

namespace {
struct Node {
    unsigned char unknown_0[0x40];
    int* state;
};
} // namespace

extern "C" int fn_02b83f20(void*, void*);

extern "C" u8 fn_029a0d18(void* object, void* other) {
    Node* node = (Node*)object;
    s32 result = 0;
    if (*node->state != 4 && fn_02b83f20(object, other) != 0) {
        result = 1;
    }
    return result;
}

extern "C" bool fn_029a2ae0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_029a2c30(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029a2c3c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029a2c48(void* p) { return false; }

extern "C" bool fn_029a2c50(void* p) { return false; }

extern "C" bool fn_029a2c58(void* p) { return true; }

extern "C" bool fn_029a2c60(void* p) { return false; }

extern "C" bool fn_029a2c68(void* p) { return false; }

extern "C" bool fn_029a2c70(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_029a2e18(const void* object) {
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

extern "C" void* fn_029a2e20(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029a2e40(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029a2e48(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_029a2e54(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e3a4, data_1048e3a0, data_10177108, Token,
                            data_10485ed8, data_10486e88, data_101770f8, Token, data_10485ed0,
                            data_10486d38, data_101770e8);

extern "C" bool fn_029a2f1c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
