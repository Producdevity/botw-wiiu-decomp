#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_1029dd70[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_032775f0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0327a564(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        {
            const void* const table = data_1029dd70;
            (*(const void**)((char*)object + 12)) = table;
        }
        fn_032775f0(object);
        fn_037b7d90(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_0327a5cc(const unsigned char*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0327a5d4(void* storage) {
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

extern "C" void fn_0327a840(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void fn_0383f67c(void*, void*);

extern "C" void fn_0327ab04(char* object, void* other) { fn_0383f67c(object + 152, other); }

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_0339a2b4(void*);

extern "C" u8 fn_0327c40c(void** objectSlot) {
    s32 result;
    void* object;

    object = *objectSlot;
    result = 0;
    if ((object != 0) && (fn_0339a2b4(object) != 0)) {
        result = 1;
    }
    return result;
}

extern "C" void fn_0339bd38(void*, void*);

extern "C" void fn_0339bd58(void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1029e0d0;

extern "C" void fn_0327e478(void** slot) {
    struct {
        const void* f8;
        const void* fC;
    } sp;

    fn_0339bd58(*slot);
    sp.fC = &data_10263910;
    sp.f8 = &data_1029e0d0;
    fn_0339bd38(*slot, &sp.f8);
}

extern "C" bool fn_0327e618(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0327e624(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0327e630(void* p) { return false; }

extern "C" bool fn_0327e638(void* p) { return false; }

extern "C" bool fn_0327e640(void* p) { return true; }

extern "C" bool fn_0327e648(void* p) { return false; }

extern "C" bool fn_0327e650(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0327e668(const void* object) {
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

extern "C" void* fn_0327e670(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0327e690(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0327e698(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b520, data_1048b524, data_1029deb8, Token,
                            data_10485ed8, data_10486e88, data_1029dea8, Token, data_10485ed0,
                            data_10486d38, data_1029de98);

extern "C" bool fn_0327e6a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
