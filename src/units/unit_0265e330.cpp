#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0398849c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0398849c((char*)object + 80, 2);
        fn_0398849c((char*)object + 48, 2);
        fn_037b7d90(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0265de60(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_0265decc(void* p) { return true; }

extern "C" unsigned char data_10102d74[];

extern "C" unsigned char data_10102d8c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_0265e2bc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10102d74;
        fn_030e9aa8(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10102d8c;
    }
    fn_030e9aa8(self, (char*)self + 40, &key);
}

extern "C" unsigned data_104da06c;

extern "C" float data_104da070;

extern "C" float data_104da074;

extern "C" unsigned data_104da078;

extern "C" const float data_10102da4;

extern "C" const float data_10102da8;

extern "C" void fn_0265e330() {
    data_104da06c = 0;
    data_104da070 = data_10102da4;
    data_104da074 = data_10102da8;
    data_104da078 = 0x8004efu;
}

extern "C" bool fn_0265e370(void* p) { return false; }

extern "C" bool fn_0265e378(void* p) { return false; }

extern "C" bool fn_0265e380(void* p) { return true; }

extern "C" bool fn_0265e388(void* p) { return false; }

extern "C" bool fn_0265e390(void* p) { return false; }

extern "C" bool fn_0265e398(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0265e3b0(const void* object) {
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

extern "C" void* fn_0265e3b8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0265e3d8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0265e3e0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c288, data_1048c28c, data_10102cf4, Token,
                            data_10485ed8, data_10486e88, data_10102ce4, Token, data_10485ed0,
                            data_10486d38, data_10102cd4);

extern "C" bool fn_0265e3ec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
