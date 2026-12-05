#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_10131dcc;

namespace {
struct Triple {
    int first;
    int second;
    int third;
};

struct Object {
    char padding_0[0xC];
    int* vtable;
    char padding_10[0x10];
    Triple list;
    unsigned char flag;
};
} // namespace

extern "C" void* fn_027c6084(void* self, const void* source) {
    if (self != 0 || (self = fn_0308e578(0x30)) != 0) {
        fn_037b7cf0(self, source);
        Triple* list = &((Object*)self)->list;
        ((Object*)self)->vtable = &data_10131dcc;
        if (list != 0 || (list = (Triple*)fn_0308e578(sizeof(Triple))) != 0) {
            list->first = 0;
            list->second = 0;
            list->third = 0;
        }
        ((Object*)self)->flag = 0;
    }
    return self;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027c6114(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027c6168(void* p) { return true; }

extern "C" bool fn_027c6fcc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_027c7010(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_027c7054(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_027c71a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027c71b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027c71bc(void* p) { return false; }

extern "C" bool fn_027c71c4(void* p) { return false; }

extern "C" bool fn_027c71cc(void* p) { return true; }

extern "C" bool fn_027c71d4(void* p) { return false; }

extern "C" bool fn_027c71dc(void* p) { return false; }

extern "C" bool fn_027c71e4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027c76ac(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_027c76b4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027c76d4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027c76dc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ceb8, data_1048cebc, data_10131b1c, Token,
                            data_10485ed8, data_10486e88, data_10131b0c, Token, data_10485ed0,
                            data_10486d38, data_10131afc);

extern "C" bool fn_027c76e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
