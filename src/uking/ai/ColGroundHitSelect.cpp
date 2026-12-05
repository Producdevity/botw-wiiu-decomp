#include "botw/runtime_type_chain.h"
#include "botw/sead/SafeString.h"
#include "botw/uking/ai/ColGroundHitSelect.h"

extern "C" unsigned char data_100dced8[];
extern "C" unsigned data_104d045c;
extern "C" float data_104d0460;
extern "C" float data_104d0464;
extern "C" unsigned data_104d0468;
extern "C" const float data_100dceec;
extern "C" const float data_100dcef0;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

DECLARE_RUNTIME_TYPE_CHAIN3(ColGroundHitSelectTypeChain, Token, data_1048b8c0, data_1048b8c4,
                            data_100dcea8, Token, data_10485ed8, data_10486e88, data_100dce98,
                            Token, data_10485ed0, data_10486d38, data_100dce88);

namespace uking {
namespace ai {

ColGroundHitSelect::ColGroundHitSelect(const InitArg& arg) : Ai(arg), mIsCheckEachFrame_s(0) {}

void ColGroundHitSelect::loadParams_() {
    sead::SafeString key(reinterpret_cast<const char*>(data_100dced8));
    fn_030e9d18(this, &mIsCheckEachFrame_s, &key);
}

} // namespace ai
} // namespace uking

namespace {

struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct AiFields {
    unsigned char unknown_00[24];
    PointerArray array;
};

} // namespace

extern "C" bool fn_0254f4e4(void*, void*) { return true; }

extern "C" void fn_0254f658(void*) {}

extern "C" bool fn_0254f6dc(void*) { return false; }

extern "C" bool fn_0254f6e4(void*) { return false; }

extern "C" bool fn_0254f6ec(void*) { return true; }

extern "C" bool fn_0254f6f4(void*) { return false; }

extern "C" bool fn_0254f6fc(void*) { return false; }

extern "C" bool fn_0254f704(void*) { return true; }

extern "C" void fn_0254f70c(void*) {}

extern "C" int fn_0254f71c(const void* object) {
    return static_cast<const AiFields*>(object)->array.count;
}

extern "C" void* fn_0254f724(const void* object, unsigned int index) {
    const AiFields* fields = static_cast<const AiFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0254f744(void*, const void*) { return false; }

extern "C" void fn_0254f74c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0254f758(const void*, const RuntimeTag* other) {
    if (other == ColGroundHitSelectTypeChain::Class0::address())
        return true;
    return other == ColGroundHitSelectTypeChain::Class1::address()
               ? 1u
               : (other == ColGroundHitSelectTypeChain::Class2::address()) & 0xffu;
}

extern "C" void fn_0254f69c() {
    data_104d045c = 0;
    data_104d0460 = data_100dceec;
    data_104d0464 = data_100dcef0;
    data_104d0468 = 0x8004efu;
}

namespace sead {

template <typename T>
inline SafeStringBase<T>::SafeStringBase(const T* string) : mStringTop(string) {}

} // namespace sead
