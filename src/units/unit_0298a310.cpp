#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02988e74(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02988ec8(void* p) { return true; }

typedef int s32;

namespace {
struct Object {
    void* owner;
    char unknown_4[0x44];
    void* entry;
};

struct Entry {
    char unknown_0[8];
    s32 state;
};
} // namespace

extern "C" int fn_02a27aa8(int, void*);

extern "C" void* data_1046378c;

extern "C" void fn_0298a108(void* object) {
    Entry* entry;
    void* manager = (char*)data_1046378c + 0x5C0;
    if (manager == 0 || fn_02a27aa8((s32)manager, ((Object*)object)->owner) == 0) {
        entry = (Entry*)((Object*)object)->entry;
        if (entry != 0) {
            entry->state = 2;
        }
    }
}

extern "C" bool fn_0298a370(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0298a3b4(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0298a528(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_0298a534(void* p) { return false; }

extern "C" bool fn_0298a53c(void* p) { return false; }

extern "C" bool fn_0298a544(void* p) { return true; }

extern "C" bool fn_0298a54c(void* p) { return false; }

extern "C" bool fn_0298a554(void* p) { return false; }

extern "C" bool fn_0298a55c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0298a850(const void* object) {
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

extern "C" void* fn_0298a858(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0298a878(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0298a880(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e320, data_1048e324, data_10174a70, Token,
                            data_10485ed8, data_10486e88, data_10174a50, Token, data_10485ed0,
                            data_10486d38, data_10174a40);

extern "C" bool fn_0298a88c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
