#include "botw/runtime_tag_query.h"
#include "botw/teardown.h"

using runtime_tag_query::Pointer;

extern "C" void* fn_0308e578(unsigned size);
extern "C" void* fn_0315a034(void*, const void*);
extern "C" void fn_0315a098(void* object, unsigned flags);

extern "C" unsigned char data_100fa660[];
extern "C" unsigned data_104d7730;
extern "C" float data_104d7734;
extern "C" float data_104d7738;
extern "C" unsigned data_104d773c;
extern "C" const float data_100fa658;
extern "C" const float data_100fa65c;

extern "C" unsigned data_1048c064;
extern "C" RuntimeTag data_1048c068;
extern "C" const RuntimeVTable data_100fa648;
extern "C" unsigned data_1048b1e4;
extern "C" RuntimeTag data_1048b1e8;
extern "C" const RuntimeVTable data_100fa638;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_100fa628;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100fa618;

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

typedef Pointer<&data_1048c064, &data_1048c068, &data_100fa648> Type0;
typedef Pointer<&data_1048b1e4, &data_1048b1e8, &data_100fa638> Type1;
typedef Pointer<&data_10485ed8, &data_10486e88, &data_100fa628> Type2;
typedef Pointer<&data_10485ed0, &data_10486d38, &data_100fa618> Type3;

inline unsigned level3(const RuntimeTag* other) {
    return (other == Type3::get()) & 0xffu;
}

inline unsigned level2(const RuntimeTag* other) {
    return other == Type2::get() ? 1u : level3(other) != 0;
}

inline unsigned level1(const RuntimeTag* other) {
    return other == Type1::get() ? 1u : level2(other) != 0;
}
}

extern "C" void* fn_02628a3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0315a034(storage, arg);
    *(const void**)((char*)storage + 12) = data_100fa660;
    return storage;
}

extern "C" void fn_02628aa0(void* object, unsigned flags) {
    teardown::destroy<fn_0315a098, 0, 0>(object, flags);
}

extern "C" void fn_02628b08() {
    data_104d7730 = 0;
    data_104d7734 = data_100fa658;
    data_104d7738 = data_100fa65c;
    data_104d773c = 0x8004efu;
}

extern "C" bool fn_02628b48(void* p) { return false; }

extern "C" bool fn_02628b50(void* p) { return false; }

extern "C" bool fn_02628b58(void* p) { return true; }

extern "C" bool fn_02628b60(void* p) { return true; }

extern "C" unsigned fn_02628b78(void* p) { return *(unsigned*)((char*)p + 24); }

extern "C" void* fn_02628b80(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02628ba0(void* p) { return false; }

extern "C" bool fn_02628bb4(const void*, const RuntimeTag* other) {
    if (other == Type0::get())
        return true;
    bool result = level1(other);
    return result;
}
