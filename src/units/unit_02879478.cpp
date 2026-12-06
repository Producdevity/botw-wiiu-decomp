#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037b7d90(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x28);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02879110(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028791e0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02879234(void*, void*) { return true; }

extern "C" void fn_0287923c(void* p) { *((unsigned char*)p + 40) = 0; }

extern "C" void fn_02879400(void*) {}

extern "C" unsigned char data_1014bdd4[];

extern "C" unsigned char data_1014bdc4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02879404(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014bdd4;
        fn_030e9b44(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014bdc4;
    }
    fn_030e9be0(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104eadc4;

extern "C" float data_104eadc8;

extern "C" float data_104eadcc;

extern "C" unsigned data_104eadd0;

extern "C" const float data_1014bde0;

extern "C" const float data_1014bde4;

extern "C" void fn_02879478() {
    data_104eadc4 = 0;
    data_104eadc8 = data_1014bde0;
    data_104eadcc = data_1014bde4;
    data_104eadd0 = 0x8004efu;
}

extern "C" bool fn_028794b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028794c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028794d0(void*) { return false; }

extern "C" bool fn_028794d8(void*) { return false; }

extern "C" bool fn_028794e0(void* p) { return true; }

extern "C" bool fn_028794e8(void* p) { return false; }

extern "C" bool fn_028794f0(void* p) { return false; }

extern "C" bool fn_028794f8(void*) { return true; }

extern "C" void fn_02879500(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02879510(const void* object) {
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

extern "C" void* fn_02879518(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02879538(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02879540(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d800, data_1048d804, data_1014bdb4, Token,
                            data_10485ed8, data_10486e88, data_1014bda4, Token, data_10485ed0,
                            data_10486d38, data_1014bd94);

extern "C" bool fn_0287954c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
