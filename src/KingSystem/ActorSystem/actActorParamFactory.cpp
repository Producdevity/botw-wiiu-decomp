#include <cstddef>
#include <new>
#include <type_traits>

#include "botw/globals.h"
#include "resource/seadResource.h"

namespace ksys::act {
namespace {

struct FactoryParamResource {
    BOTW_PAD(0x00, 0x20);
    be<u32> mObjectVtable;
    BOTW_PAD(0x24, 0x168);
    be<u32> mParamVtable;
    be<u32> mType;
    sead::FixedSafeString<128> mPath;
    be<u32> mResourceVtable;
    BOTW_PAD(0x224, 0x14);
    be<u32> mDataVtable;
    BOTW_PAD(0x23c, 0x04);

    void setVtables(u32 paramVtable) {
        mParamVtable = paramVtable;
        mDataVtable = paramVtable + 0x10;
        mResourceVtable = paramVtable + 0x20;
    }
};
BOTW_CHECK_OFFSET(FactoryParamResource, mObjectVtable, 0x20);
BOTW_CHECK_OFFSET(FactoryParamResource, mParamVtable, 0x18c);
BOTW_CHECK_OFFSET(FactoryParamResource, mType, 0x190);
BOTW_CHECK_OFFSET(FactoryParamResource, mPath, 0x194);
BOTW_CHECK_OFFSET(FactoryParamResource, mResourceVtable, 0x220);
BOTW_CHECK_OFFSET(FactoryParamResource, mDataVtable, 0x238);
BOTW_CHECK_SIZE(FactoryParamResource, 0x240);

struct ParamHeap {
    BOTW_PAD(0x00, 0x0c);
    gptr<be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ParamHeap, mVtable, 0x0c);

struct ParamStorage {
    be<u32> mCount;
    gptr<void> mData;
};
BOTW_CHECK_SIZE(ParamStorage, 8);

[[maybe_unused]] void* heapManager() { return botw::global_at<gptr<void>, 0x1046c8b0>(); }

class ParamFactory : public sead::DirectResourceFactoryBase {
  public:
    ParamFactory(f32 workScale, u32 workAdd, u32 vtable, u32 disposerVtable)
        : mWorkScale(workScale), mWorkAdd(workAdd) {
#if BOTW_GUEST_LAYOUT
        mExt.mVtable = gptr<const void>::from_raw(0x1030be18);
#endif
        setVtables(vtable, disposerVtable);
    }

    void setDisposerVtable(u32 vtable) {
#if BOTW_GUEST_LAYOUT
        mDisposerVtable = gptr<const void>::from_raw(vtable);
#endif
    }

    ~ParamFactory() { setVtables(0x1030c608, 0x1030bee8); }

    be<f32> mWorkScale;
    be<u32> mWorkAdd;
};
BOTW_CHECK_OFFSET(ParamFactory, mWorkScale, 0x50);
BOTW_CHECK_OFFSET(ParamFactory, mWorkAdd, 0x54);
BOTW_CHECK_SIZE(ParamFactory, 0x58);

[[maybe_unused]] void destroyFactoryBase(ParamFactory* factory, u32 flags) {
    if (!factory)
        return;
    factory->~ParamFactory();
    if (flags & 1)
        botw::abi::call<void>(0x0308e6d0, factory);
}

template <u32 DisposerVtable, u32 ResourceDestructor, u32 ParamVtable = 0>
void destroyFactory(ParamFactory* factory, u32 flags) {
    if (!factory)
        return;
    factory->setDisposerVtable(DisposerVtable);
    if constexpr (ResourceDestructor) {
        botw::abi::call<void>(ResourceDestructor, factory + 1, 2u);
    } else {
        auto& resource = *reinterpret_cast<FactoryParamResource*>(factory + 1);
        resource.setVtables(ParamVtable);
        if constexpr (ParamVtable == 0x1030bb14) {
            botw::abi::call<void>(0x0420cd64, &resource + 1, 26u, 20u, 0x037212f4u, 0u, 0u);
        } else if constexpr (ParamVtable == 0x102f21c8) {
            resource.mObjectVtable = 0x102f2130;
            auto* storage = reinterpret_cast<ParamStorage*>(&resource + 1);
            if (void* data = storage->mData) {
                auto* heap = botw::abi::call<ParamHeap*>(0x030a9eb8, heapManager(), data);
                botw::abi::call<void>(heap->mVtable[15], heap, static_cast<void*>(storage->mData));
                storage->mCount = 0;
                storage->mData = nullptr;
            }
        } else if constexpr (ParamVtable == 0x10316b90) {
            resource.setVtables(0x10316a60);
        }
        botw::abi::call<void>(0x037e58bc, &resource.mResourceVtable, 0u);
        resource.mParamVtable = 0x1030beb8;
    }
    destroyFactoryBase(factory, flags);
}

template <u32 Size, auto Constructor, u32 ResourceOffset = 0x220>
u8* createResource(ParamFactory*, sead::Heap* heap, s32 alignment) {
    auto* resolved = botw::abi::call<sead::Heap*>(0x037d36f8, heap);
    u32 previous = 1;
    if (resolved)
        previous = botw::abi::call<u32>(0x030aa420, heapManager(), resolved);

    botw::GuestLocal<be<u32>> nothrowTag(0u);
    auto* storage = botw::abi::call<u8*>(0x0308e5f8, Size, resolved, alignment, nothrowTag.ptr());
    auto* resource = storage;
    if (storage) {
        if constexpr (std::is_integral_v<decltype(Constructor)>)
            resource = botw::abi::call<u8*>(Constructor, storage);
        else
            Constructor(reinterpret_cast<FactoryParamResource*>(storage));
    }
    if (previous != 1)
        botw::abi::call<void>(0x030aa420, heapManager(), previous);
    return resource ? resource + ResourceOffset : nullptr;
}

struct ParamValue {
    BOTW_PAD(0x00, 0x08);
    be<u32> mVtable;
    BOTW_PAD(0x0c, 0x04);

    void init(u32 vtable) {
        botw::abi::call<void>(0x03acfe58, this);
        mVtable = vtable;
    }
};
BOTW_CHECK_SIZE(ParamValue, 0x10);

struct ParamObject {
    BOTW_PAD(0x00, 0x18);
    be<u32> mVtable;

    void init() {
        botw::abi::call<void>(0x03ad4ed0, this);
        mVtable = 0x1030c5c0;
    }
};
BOTW_CHECK_SIZE(ParamObject, 0x1c);

struct ParamArrays {
    ParamObject mObject;
    ParamValue mValue;
    ParamStorage mFirst;
    ParamStorage mSecond;

    void init() {
        mObject.init();
        mValue.init(0x1030c238);
        mFirst = {};
        mSecond = {};
    }
};
BOTW_CHECK_SIZE(ParamArrays, 0x3c);

struct ParamList {
    BOTW_PAD(0x00, 0x20);
    be<u32> mVtable;
    ParamObject mObject;
    u8 mParameters[0x54];
    ParamValue mValue;
    ParamStorage mStorage;

    void init() {
        botw::abi::call<void>(0x03ad417c, this);
        mVtable = 0x1030c508;
        mObject.init();
        botw::abi::call<void>(0x035e0dc8, mParameters);
        mValue.init(0x1030c1a8);
        mStorage = {};
    }
};
BOTW_CHECK_SIZE(ParamList, 0xac);
BOTW_CHECK_OFFSET(ParamList, mObject, 0x24);
BOTW_CHECK_OFFSET(ParamList, mParameters, 0x40);
BOTW_CHECK_OFFSET(ParamList, mValue, 0x94);

template <u32 Name, u32 ObjectVtable, u32 Vtable, typename Fields>
void initParamResource(FactoryParamResource* resource) {
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(Name));
    botw::abi::call<void>(0x03ad3140, resource, name.ptr(), 0u);
    resource->mType = 28;
    resource->mObjectVtable = 0x1030c550;
    resource->mParamVtable = 0x1030beb8;
    new (&resource->mPath) sead::FixedSafeString<128>(0x1030bd38u);
    botw::abi::call<void>(0x037e591c, &resource->mResourceVtable);
    resource->mObjectVtable = ObjectVtable;
    resource->setVtables(Vtable);
    auto* fields = reinterpret_cast<Fields*>(resource + 1);
    if constexpr (requires { fields->init(); })
        fields->init();
    else
        *fields = {};
    if constexpr (Vtable == 0x10316a60) {
        resource->mObjectVtable = 0x10316af0;
        resource->setVtables(0x10316b90);
    }
}

template <u32 Size, u32 Vtable, u32 DisposerVtable, auto Constructor>
ParamFactory* constructFactory(ParamFactory* storage, u32 workAdd, f32 workScale) {
    if (!storage)
        storage = botw::abi::call<ParamFactory*>(0x0308e578, Size);
    if (!storage)
        return nullptr;
    auto* factory = new (storage) ParamFactory(workScale, workAdd, Vtable, DisposerVtable);
    auto* resource = reinterpret_cast<FactoryParamResource*>(factory + 1);
    if constexpr (std::is_integral_v<decltype(Constructor)>)
        botw::abi::call<void>(Constructor, resource);
    else
        Constructor(resource);
    return factory;
}

struct ParamString {
    BOTW_PAD(0x00, 0x08);
    be<u32> mVtable;
    sead::SafeString mValue;

    void init() {
        botw::abi::call<void>(0x03acfe58, this);
        mVtable = 0x1030c478;
        mValue = sead::SafeString::fromGuestAddr(0x10263a00);
    }
};
BOTW_CHECK_SIZE(ParamString, 0x14);

enum ParamKind : u32 {
    Bool = 0x1030c1a8,
    Int = 0x1030c238,
    Float = 0x1030c2c8,
    Vec3 = 0x1030c358,
};

template <std::size_t N> void initValues(ParamValue (&values)[N], const ParamKind (&types)[N]) {
    for (std::size_t i = 0; i < N; ++i)
        values[i].init(types[i]);
}

struct LodParams {
    ParamObject mObject;
    ParamValue mValues[7];

    void init() {
        mObject.init();
        initValues(mValues, {Bool, Bool, Int, Bool, Float, Bool, Bool});
    }
};
BOTW_CHECK_SIZE(LodParams, 0x8c);

struct LifeConditionParams {
    ParamObject mObjects[7];
    ParamStorage mFirst[2];
    ParamValue mValue;
    ParamString mStrings[2];
    ParamStorage mLast[2];

    void init() {
        for (auto& obj : mObjects)
            obj.init();
        for (auto& storage : mFirst)
            storage = {};
        mValue.init(Float);
        for (auto& str : mStrings)
            str.init();
        for (auto& storage : mLast)
            storage = {};
    }
};
BOTW_CHECK_SIZE(LifeConditionParams, 0x11c);

struct ParamVector {
    ParamValue mValue;
    BOTW_PAD(0x10, 0x08);
};
BOTW_CHECK_SIZE(ParamVector, 0x18);

struct NamedVectors {
    ParamString mName;
    ParamValue mFirstScalar;
    ParamVector mFirstVector;
    ParamValue mSecondScalar;
    ParamVector mSecondVector;
    ParamValue mThirdScalar;
    ParamValue mEnabled;

    void init() {
        mName.init();
        mFirstScalar.init(Float);
        mFirstVector.mValue.init(Vec3);
        mSecondScalar.init(Float);
        mSecondVector.mValue.init(Vec3);
        mThirdScalar.init(Float);
        mEnabled.init(Bool);
    }
};
BOTW_CHECK_SIZE(NamedVectors, 0x84);

struct ActorResourceParams {
    BOTW_PAD(0x00, 0x20);
    be<u32> mListVtable;
    ParamObject mObjects[4];
    ParamStorage mStorage[2];
    ParamString mName;
    ParamValue mInitialValues[26];
    NamedVectors mVectors[2];
    ParamValue mRemainingValues[69];

    void init() {
        botw::abi::call<void>(0x03ad417c, this);
        mListVtable = 0x1030c508;
        for (auto& obj : mObjects)
            obj.init();
        for (auto& storage : mStorage)
            storage = {};
        mName.init();
        initValues(mInitialValues, {Bool,  Bool,  Bool,  Bool,  Float, Int,   Bool,  Bool,  Bool,
                                    Bool,  Bool,  Float, Float, Float, Float, Float, Float, Float,
                                    Float, Float, Float, Int,   Float, Float, Int,   Float});
        for (auto& vectors : mVectors)
            vectors.init();
        initValues(mRemainingValues,
                   {Float, Int,  Bool,  Bool,  Bool,  Bool, Int,   Int,  Int,  Int,   Int,   Int,
                    Int,   Int,  Bool,  Bool,  Bool,  Bool, Bool,  Int,  Int,  Bool,  Float, Bool,
                    Bool,  Bool, Bool,  Bool,  Int,   Int,  Bool,  Bool, Bool, Bool,  Int,   Bool,
                    Int,   Int,  Bool,  Float, Int,   Int,  Bool,  Int,  Int,  Float, Int,   Float,
                    Int,   Bool, Int,   Int,   Float, Int,  Float, Bool, Bool, Int,   Int,   Bool,
                    Int,   Int,  Float, Int,   Bool,  Int,  Int,   Int,  Int});
    }
};
BOTW_CHECK_SIZE(ActorResourceParams, 0x7b0);
BOTW_CHECK_OFFSET(ActorResourceParams, mName, 0xa4);
BOTW_CHECK_OFFSET(ActorResourceParams, mVectors, 0x258);
BOTW_CHECK_OFFSET(ActorResourceParams, mRemainingValues, 0x360);

[[maybe_unused]] FactoryParamResource* constructActorResource(FactoryParamResource* storage) {
    if (!storage)
        storage = botw::abi::call<FactoryParamResource*>(0x0308e578, 0x9f0u);
    if (storage)
        initParamResource<0x1030c180, 0x102f13ac, 0x102f1444, ActorResourceParams>(storage);
    return storage;
}

BOTW_EXPORT(0x03726244, &constructActorResource);
BOTW_EXPORT(
    0x0372be40,
    &createResource<0x2cc, &initParamResource<0x1030bc7c, 0x1033db04, 0x1033db9c, LodParams>>);
BOTW_EXPORT(
    0x0372caf0,
    &createResource<0x35c,
                    &initParamResource<0x1030c164, 0x102f1cb0, 0x102f1d48, LifeConditionParams>>);

BOTW_EXPORT(
    0x03727fbc,
    &constructFactory<0x2a0, 0x1030cab8, 0x1030c028,
                      &initParamResource<0x1030bc90, 0x102f2130, 0x102f21c8, ParamStorage>>);
BOTW_EXPORT(0x037248a0,
            &constructFactory<0x344, 0x1030c8d8, 0x1030bfc8,
                              &initParamResource<0x1030c174, 0x102eee38, 0x102eeee0, ParamList>>);
BOTW_EXPORT(0x03725c04,
            &constructFactory<0x29c, 0x1030c978, 0x1030bfe8,
                              &initParamResource<0x1030c14c, 0x10339c8c, 0x10339d1c, be<u32>>>);
BOTW_EXPORT(0x0372a40c,
            &constructFactory<0x2d4, 0x1030cb58, 0x1030c048,
                              &initParamResource<0x1030bc98, 0x102f18f4, 0x102f198c, ParamArrays>>);
BOTW_EXPORT(0x0372ab48,
            &constructFactory<0x2d4, 0x1030cba8, 0x1030c058,
                              &initParamResource<0x1030bca0, 0x102f267c, 0x102f2714, ParamArrays>>);
BOTW_EXPORT(0x0372b284,
            &constructFactory<0x2d4, 0x1030cbf8, 0x1030c068,
                              &initParamResource<0x1030bca8, 0x1033e7fc, 0x1033e894, ParamArrays>>);
BOTW_EXPORT(
    0x0372daa4,
    &constructFactory<0x2a0, 0x1030ce28, 0x1030c0d8,
                      &initParamResource<0x1030c140, 0x103169c0, 0x10316a60, ParamStorage>>);

BOTW_EXPORT(0x03727458, &constructFactory<0xa48, 0x1030c9c8, 0x1030bff8, &constructActorResource>);
BOTW_EXPORT(0x03727824, &constructFactory<0x32c, 0x1030ca18, 0x1030c008, 0x0393c4cc>);
BOTW_EXPORT(0x03727bf0, &constructFactory<0x2b24, 0x1030ca68, 0x1030c018, 0x0393d0e4>);
BOTW_EXPORT(0x0372c248, &constructFactory<0x5bc, 0x1030cc98, 0x1030c088, 0x03939068>);
BOTW_EXPORT(0x0372cf58, &constructFactory<0x29c, 0x1030cd38, 0x1030c0a8, 0x0393e568>);
BOTW_EXPORT(0x0372d324, &constructFactory<0x2a4, 0x1030cd88, 0x1030c0b8, 0x0392b864>);
BOTW_EXPORT(0x0372d6f0, &constructFactory<0x6c, 0x1030cdd8, 0x1030c0c8, 0x030b70fc>);
BOTW_EXPORT(0x0372e1b0, &constructFactory<0x230, 0x1030ce78, 0x1030c0e8, 0x03932ba0>);

BOTW_EXPORT(0x03721254, &destroyFactoryBase);
BOTW_EXPORT(0x03721344, &destroyFactory<0x1030bf48, 0, 0x1030bb14>);
BOTW_EXPORT(0x03721458, &destroyFactory<0x1030bf58, 0, 0x10316a60>);
BOTW_EXPORT(0x0372154c, &destroyFactory<0x1030bf68, 0x0377add8>);
BOTW_EXPORT(0x037215f8, &destroyFactory<0x1030bf78, 0x03777434>);
BOTW_EXPORT(0x037216a4, &destroyFactory<0x1030bf88, 0x037724a4>);
BOTW_EXPORT(0x03721950, &destroyFactory<0x1030bfb8, 0x03775e38>);
BOTW_EXPORT(0x037219fc, &destroyFactory<0x1030bfc8, 0x035ddcc4>);
BOTW_EXPORT(0x03721aa8, &destroyFactory<0x1030bfd8, 0x035de924>);
BOTW_EXPORT(0x03721b54, &destroyFactory<0x1030bfe8, 0, 0x10339d1c>);
BOTW_EXPORT(0x03721c84, &destroyFactory<0x1030bff8, 0, 0x102f1444>);
BOTW_EXPORT(0x03721d78, &destroyFactory<0x1030c008, 0x0393bb8c>);
BOTW_EXPORT(0x03721e24, &destroyFactory<0x1030c018, 0x0393cf78>);
BOTW_EXPORT(0x03721ed0, &destroyFactory<0x1030c028, 0, 0x102f21c8>);
BOTW_EXPORT(0x03722024, &destroyFactory<0x1030c038, 0, 0x1033c3d8>);
BOTW_EXPORT(0x03722118, &destroyFactory<0x1030c048, 0, 0x102f198c>);
BOTW_EXPORT(0x0372220c, &destroyFactory<0x1030c058, 0, 0x102f2714>);
BOTW_EXPORT(0x03722300, &destroyFactory<0x1030c068, 0, 0x1033e894>);
BOTW_EXPORT(0x037223f4, &destroyFactory<0x1030c078, 0, 0x1033db9c>);
BOTW_EXPORT(0x037224e8, &destroyFactory<0x1030c088, 0x039364a0>);
BOTW_EXPORT(0x03722594, &destroyFactory<0x1030c098, 0, 0x102f1d48>);
BOTW_EXPORT(0x03722688, &destroyFactory<0x1030c0a8, 0x0393e470>);
BOTW_EXPORT(0x03722734, &destroyFactory<0x1030c0b8, 0x0392acc8>);
BOTW_EXPORT(0x037227e0, &destroyFactory<0x1030c0c8, 0x030b7184>);
BOTW_EXPORT(0x0372288c, &destroyFactory<0x1030c0d8, 0, 0x10316b90>);
BOTW_EXPORT(0x037229ac, &destroyFactory<0x1030c0e8, 0x0392f54c>);
BOTW_EXPORT(0x037235b0, &createResource<0x4a8, 0x0371a2e4>);
BOTW_EXPORT(0x03723a8c, &createResource<0x508, 0x0377d4bc>);
BOTW_EXPORT(0x03723c54, &createResource<0x2f4, 0x03779170>);
BOTW_EXPORT(0x03724520, &createResource<0x2cc, 0x0393b1d8>);
BOTW_EXPORT(0x037246e8, &createResource<0x2d0, 0x03776acc>);
BOTW_EXPORT(0x0372766c, &createResource<0x9f0, &constructActorResource>);
BOTW_EXPORT(0x03727a38, &createResource<0x2d4, 0x0393c4cc>);
BOTW_EXPORT(0x03727e04, &createResource<0x2acc, 0x0393d0e4>);
BOTW_EXPORT(0x0372c45c, &createResource<0x564, 0x03939068>);
BOTW_EXPORT(0x0372d16c, &createResource<0x244, 0x0393e568>);
BOTW_EXPORT(0x0372d538, &createResource<0x24c, 0x0392b864>);
BOTW_EXPORT(0x0372e3c4, &createResource<0x1d8, 0x03932ba0, 0x18c>);
} // namespace
} // namespace ksys::act
