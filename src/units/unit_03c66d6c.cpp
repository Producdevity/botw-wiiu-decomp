extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWordPair {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03c65f30(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWordPair));
        if (!storage)
            return storage;
    }
    ZeroedWordPair* result = static_cast<ZeroedWordPair*>(storage);
    result->first = 0;
    result->second = 0;
    return result;
}

extern "C" int fn_03c6de80(void*);

extern "C" void fn_03c6de9c(void*);

extern "C" void fn_03c6e09c(void*, int);

extern "C" void fn_03c6e170(void);

extern "C" void fn_03c66c64(void* object) {
    if (fn_03c6de80(object) == 0) {
        fn_03c6de9c(object);
        fn_03c6e170();
        fn_03c6e09c(object, 1);
    }
}

extern "C" void fn_03c6e4ac(void);

extern "C" void fn_03c66d20(void* object) {
    if (fn_03c6de80(object) != 0) {
        fn_03c6de9c(object);
        fn_03c6e4ac();
        fn_03c6e09c(object, 0);
    }
}
