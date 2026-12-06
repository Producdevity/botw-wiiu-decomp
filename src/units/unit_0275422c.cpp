#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02753238(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0275328c(void* p) { return true; }

typedef int s32;

typedef unsigned int u32;

extern "C" void fn_02753294(void*);

extern "C" void fn_02753db4(void*);

namespace {
struct Vtable {
    void* unknown_0[9];
    u32* (*get_type)(void**);
};

struct Message {
    Vtable* vtable;
};
} // namespace

extern "C" s32 fn_02754080(void* object, void** message) {
    if (*((Message*)message)->vtable->get_type(message) == 0x03000003U) {
        fn_02753db4(object);
        return 0;
    }
    if (*((Message*)message)->vtable->get_type(message) == 0x03000004U) {
        fn_02753294(object);
    }
    return 0;
}

extern "C" bool fn_02754280(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_027542c4(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02754438(void* p) { return false; }

extern "C" bool fn_02754440(void* p) { return false; }

extern "C" bool fn_02754448(void* p) { return true; }

extern "C" bool fn_02754450(void* p) { return false; }

extern "C" bool fn_02754458(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0275474c(const void* object) {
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

extern "C" void* fn_02754754(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02754774(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0275477c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cb7c, data_1048cb78, data_10124514, Token,
                            data_10485ed8, data_10486e88, data_10124504, Token, data_10485ed0,
                            data_10486d38, data_101244f4);

extern "C" bool fn_02754788(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
