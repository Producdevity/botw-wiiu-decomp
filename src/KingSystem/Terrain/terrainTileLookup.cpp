// Names are inferred from how the members are used.
#include <cmath>

#include "botw/abi.h"
#include "math/seadPpcMath.h"
#include "math/seadVector.h"

namespace ksys::terrain {

using sead::Vector2f;

/// Part of a tile with the same materials.
struct Cell {
    BOTW_PAD(0x00, 0x08);
    u8 mFlags;
    BOTW_PAD(0x09, 0x03);
    be<u32> mValue;
    BOTW_PAD(0x10, 0x08);
};
BOTW_CHECK_SIZE(Cell, 0x18);

/// Square tile of the terrain's quadtree. Tiles are divided into at most 5x5 cells.
struct Tile {
    static constexpr u32 cCellsPerRow = 5;

    Vector2f mCenter;
    BOTW_PAD(0x008, 0x08);
    Vector2f mCorner;
    be<f32> mSize;
    u8 mCellTypes[25]; // Column count in the upper and row count in the lower 4 bits.
    BOTW_PAD(0x035, 0x01);
    u8 mFirstCell; // Column in the upper and row in the lower 4 bits.
    BOTW_PAD(0x037, 0x03);
    be<s16> mColumnOffsets[10];
    be<s16> mRowOffsets[9];
    Cell mCells[25];
    be<s16> mCellBounds[25][8];
    BOTW_PAD(0x448, 0x18);
};
BOTW_CHECK_SIZE(Tile, 0x460);
BOTW_CHECK_OFFSET(Tile, mCellTypes, 0x1c);
BOTW_CHECK_OFFSET(Tile, mFirstCell, 0x36);
BOTW_CHECK_OFFSET(Tile, mColumnOffsets, 0x3a);
BOTW_CHECK_OFFSET(Tile, mRowOffsets, 0x4e);
BOTW_CHECK_OFFSET(Tile, mCells, 0x60);
BOTW_CHECK_OFFSET(Tile, mCellBounds, 0x2b8);

struct TileLookupResult {
    Vector2f mPosition; // From 0 to 1.
    be<u32> mValue;
    be<u32> mFlags;
    u8 mColumnType;
    u8 mRowType;
    u8 mIsInside;
};
BOTW_CHECK_OFFSET(TileLookupResult, mIsInside, 0x12);

class TileTree {
  public:
    s32 findTile(const Vector2f* position, u32 num_tiles, f32 margin) const;
    bool lookUp(TileLookupResult* result, const Vector2f* position, s32 tile_index) const;

    u32 getCellsPerRow() const {
        // A signed 3-bit field.
        const s32 level = static_cast<s32>(static_cast<u32>(mFlags) << 21) >> 29;
        return sead::ppc::shiftLeft(1, static_cast<u32>(level));
    }
    const Tile* getTile(u32 index) const {
#if BOTW_GUEST_LAYOUT
        return botw::guest_to_host<const Tile>(mTiles.raw() + index * 0x460u);
#else
        return &mTiles[index];
#endif
    }

    be<u32> mUnused;
    gptr<const Tile> mTiles;
    BOTW_PAD(0x08, 0x08);
    be<f32> mTexelSize;
    be<u32> mFlags;
};

BOTW_CHECK_OFFSET(TileTree, mTexelSize, 0x10);
BOTW_CHECK_OFFSET(TileTree, mFlags, 0x14);

/// Returns the last tile that contains a position. Tiles with more detail follow the coarser ones.
s32 TileTree::findTile(const Vector2f* position, u32 num_tiles, f32 margin) const {
    constexpr f32 cBorderTexels = 4.5f;
    const f32 border =
        mTexelSize * static_cast<f32>(static_cast<s32>(getCellsPerRow())) * cBorderTexels;
    u32 index = num_tiles;
    for (u32 i = num_tiles; i != 0; --i) {
        --index;
        const Tile* tile = getTile(index);
        const f32 x = std::fabs(position->x - tile->mCenter.x);
        const f32 y = std::fabs(position->y - tile->mCenter.y);
        const f32 distance = sead::ppc::select(y - x, y, x);
        if (1.0f - (distance + margin) / (tile->mSize * 0.5f) > border)
            return static_cast<s32>(index);
    }
    return -1;
}

/// Finds the cell at a position. Returns false if the tile does not contain the position.
bool TileTree::lookUp(TileLookupResult* result, const Vector2f* position, s32 tile_index) const {
    constexpr f32 cFixedPointScale = 1.0f / 8192.0f;
    const Tile* tile = getTile(static_cast<u32>(tile_index));
    const f32 size = tile->mSize;
    const f32 half_size = size * 0.5f;
    if (std::fabs(position->x - tile->mCenter.x) > half_size ||
        std::fabs(position->y - tile->mCenter.y) > half_size)
        return false;

    const f32 scale = 1.0f / size;
    const f32 x = (position->x - tile->mCorner.x) * scale;
    const f32 y = (position->y - tile->mCorner.y) * scale;

    const u32 cells_per_row = getCellsPerRow();
    const f32 num_cells = static_cast<f32>(static_cast<s32>(cells_per_row));
    const auto getCellIndex = [&](f32 coordinate, const be<s16>* offsets, u32 first) {
        // Every other value is used for something else.
        const f32 offset = offsets[first * 2];
        const f32 local = sead::ppc::nmsub(offset, cFixedPointScale, coordinate);
        const f32 position_in_cells =
            sead::ppc::madd(local, num_cells, static_cast<f32>(first)) + 1.0f;
        const u32 value = sead::ppc::toUnsigned(position_in_cells);
        const u32 divisor = cells_per_row + 1;
        return (divisor != 0 ? value % divisor : value) & 0xffu;
    };
    const u32 column = getCellIndex(x, tile->mColumnOffsets, tile->mFirstCell >> 4);
    const u32 row = getCellIndex(y, tile->mRowOffsets, tile->mFirstCell & 0xfu);
    const u32 cell = row * Tile::cCellsPerRow + column;

    const f32 texel = mTexelSize;
    result->mPosition.x = x;
    result->mPosition.y = y;
    result->mValue = tile->mCells[cell].mValue;
    result->mFlags = tile->mCells[cell].mFlags;
    const u32 column_type = tile->mCellTypes[cell] >> 4;
    result->mColumnType = static_cast<u8>(column_type);
    result->mRowType = tile->mCellTypes[cell] & 0xfu;
    result->mIsInside = 1;
    if (column_type > 3)
        return true;

    // The cell has a hole if the position is not within its bounds in both directions.
    const be<s16>* bounds = tile->mCellBounds[cell];
    const auto isOutside = [&](f32 coordinate, s32 min, s32 max) {
        return static_cast<f32>(static_cast<s16>(bounds[min])) * cFixedPointScale >
                   coordinate + texel ||
               coordinate - texel >
                   static_cast<f32>(static_cast<s16>(bounds[max])) * cFixedPointScale;
    };
    result->mIsInside = isOutside(x, 0, 1) && isOutside(y, 2, 3) ? 1 : 0;
    return true;
}

namespace {

enum class TileContent : u32 {
    None = 0,
    Special = 1,
    Normal = 2,
};

/// Finds the most detailed tile that has data for a position.
TileContent findTileContent(Vector2f* tile_position, be<s32>* tile_index, const Vector2f* position,
                            const TileTree* tree, u32 num_tiles) {
    *tile_index = tree->findTile(position, num_tiles, 0.0f);
    if (*tile_index == -1)
        return TileContent::None;
    botw::GuestLocal<TileLookupResult> result;
    while (!tree->lookUp(result.ptr(), position, *tile_index) || result->mIsInside == 0) {
        if (*tile_index == 0)
            return TileContent::None;
        *tile_index -= 1;
    }
    tile_position->x = result->mPosition.x;
    tile_position->y = result->mPosition.y;
    return result->mFlags != 0 ? TileContent::Special : TileContent::Normal;
}

struct TerrainInfo {
    u8 mFlags;
    u8 mUnused;
    u8 mNumTiles;
};

/// Continues with less detailed tiles as long as the position in the tile is invalid.
[[maybe_unused]] TileContent findValidTileContent(Vector2f* tile_position, be<s32>* tile_index,
                                                  const Vector2f* position, const TerrainInfo* info,
                                                  const TileTree* tree, u32 max_tiles) {
    constexpr u8 cIsLoaded = 0x2;
    constexpr u8 cIsEnabled = 0x1;
    constexpr f32 cMinCoordinate = -1.0f;
    constexpr f32 cMaxCoordinate = 2.0f;

    if ((info->mFlags & cIsLoaded) == 0 || (info->mFlags & cIsEnabled) == 0)
        return TileContent::None;
    u32 num_tiles = max_tiles <= info->mNumTiles ? max_tiles : info->mNumTiles;
    tile_position->y = 0.0f;
    tile_position->x = 0.0f;
    *tile_index = 0;
    while (true) {
        const TileContent content =
            findTileContent(tile_position, tile_index, position, tree, num_tiles);
        if (content == TileContent::None)
            return content;
        const f32 x = tile_position->x;
        const f32 y = tile_position->y;
        // The comparisons treat NaN in x as valid, but not in y.
        if (!(cMinCoordinate > x) && !(x >= cMaxCoordinate) && !(cMinCoordinate > y) &&
            y < cMaxCoordinate)
            return content;
        if (*tile_index == 0)
            return TileContent::None;
        num_tiles = static_cast<u32>(*tile_index - 1);
    }
}

} // namespace

BOTW_EXPORT(0x03695c7c, &findTileContent);
BOTW_EXPORT(0x03695d78, &findValidTileContent);
BOTW_EXPORT(0x03687b84, &TileTree::findTile);
BOTW_EXPORT(0x03687c60, &TileTree::lookUp);

} // namespace ksys::terrain
