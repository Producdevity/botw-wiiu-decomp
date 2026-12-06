#include "botw/teardown.h"

extern "C" void fn_02c12104(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02c1413c(void*);

extern "C" void fn_02c141cc(void*, void*, void*);

extern "C" void fn_02c14a08(void*, void*, void*);

extern "C" void fn_02c18648(void*);

extern "C" void fn_02c186d8(void*, void*, void*);

extern "C" void fn_02c18e58(void*, void*, void*);

namespace {
struct TwoTargetOwner {
    void* owner;
    char unknown_4[8];
    void* first;
    char firstA[8];
    char firstB[8];
    char unknown_20[4];
    void* second;
    char secondA[8];
    char secondB[8];
};
} // namespace

extern "C" void fn_02c1320c(void* object) {
    void* first = static_cast<TwoTargetOwner*>(object)->first;
    if (first != 0) {
        fn_02c1413c(first);
        fn_02c14a08(static_cast<TwoTargetOwner*>(object)->first,
                    static_cast<TwoTargetOwner*>(object)->firstB,
                    static_cast<TwoTargetOwner*>(object)->owner);
        fn_02c141cc(static_cast<TwoTargetOwner*>(object)->first,
                    static_cast<TwoTargetOwner*>(object)->firstA,
                    static_cast<TwoTargetOwner*>(object)->owner);
    }
    void* second = static_cast<TwoTargetOwner*>(object)->second;
    if (second != 0) {
        fn_02c18648(second);
        fn_02c18e58(static_cast<TwoTargetOwner*>(object)->second,
                    static_cast<TwoTargetOwner*>(object)->secondB,
                    static_cast<TwoTargetOwner*>(object)->owner);
        fn_02c186d8(static_cast<TwoTargetOwner*>(object)->second,
                    static_cast<TwoTargetOwner*>(object)->secondA,
                    static_cast<TwoTargetOwner*>(object)->owner);
    }
}

namespace {

struct Record {
    unsigned char unknown_0[76];
};

typedef char RecordSize[sizeof(Record) == 76 ? 1 : -1];

template <typename T, int N> struct SafeArray {
    T buffer[N];
    T& operator[](int index) {
        if (static_cast<unsigned int>(index) < N)
            return buffer[index];
        return buffer[0];
    }
};

struct RecordList {
    SafeArray<Record, 8> records;
    short count;
};

struct Owner {
    unsigned char unknown_0[12];
    RecordList* list;
};

} // namespace

extern "C" Record data_105101d0;

static bool contains(const RecordList* list, int index) { return list != 0 && list->count > index; }

extern "C" void* fn_02c1363c(void* context, int index) {
    RecordList* list = static_cast<Owner*>(context)->list;
    if (contains(list, index))
        return &list->records[index];
    return &data_105101d0;
}
