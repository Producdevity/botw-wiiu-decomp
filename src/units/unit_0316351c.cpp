extern "C" bool fn_031605c4(void* p) { return false; }

extern "C" bool fn_031605cc(void* p) { return false; }

extern "C" bool fn_031605d4(void* p) { return true; }

extern "C" bool fn_031605dc(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_031605e8(void* storage) {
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

extern "C" unsigned data_1054b630;

extern "C" float data_1054b634;

extern "C" float data_1054b638;

extern "C" unsigned data_1054b63c;

extern "C" const float data_102890ec;

extern "C" const float data_102890f0;

extern "C" void fn_0316351c() {
    data_1054b630 = 0;
    data_1054b634 = data_102890ec;
    data_1054b638 = data_102890f0;
    data_1054b63c = 0x8004efu;
}
