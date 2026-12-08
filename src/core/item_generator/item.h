#pragma once

#include <cstddef>
#include <variant>

#include "armor_item.h"
#include "base_item.h"
#include "weapon_item.h"

// ---------------------------------------------------------------------------
//  Adding a new item type
//
//  1. Add `class XItem : public BaseItem` with its protected type-specific
//     setters and a `friend class XItemBuilder` (see armor_item.h).
//  2. Add a thin `XItemBuilder : ItemBuilderBase<XItem, XItemBuilder>` with
//     only its type-specific methods (see armor_item_builder.h).
//  3. Add `XItem` as an alternative in the Item variant below and a matching
//     ItemKind enumerator, keeping the enumerators in variant order.
//  4. If XItem is generated from a preset, add an XPreset registry and a
//     dispatch case in ItemFactory::generate.
//
//  The static_assert below fails the build if the enum and the variant fall
//  out of sync, so step 3 is checked at compile time.
// ---------------------------------------------------------------------------

/// A type-erased item: any concrete item type this program can hold or
/// generate. Adding a new item type means adding one more alternative here
/// (see the checklist above).
using Item = std::variant<BaseItem, ArmorItem, WeaponItem>;

/// The concrete item kinds the generator can produce. The enumerators are
/// ordered to match the std::variant alternatives in Item, so an item's
/// alternative index (Item::index()) is its kind.
enum class ItemKind : std::size_t
{
  Base = 0,
  Armor = 1,
  Weapon = 2,
};

/// Guards against the enum and the variant silently drifting apart.
static_assert(std::variant_size_v<Item> == 3,
              "ItemKind must stay in sync with the Item variant alternatives");

/// Returns the std::variant alternative index for a kind.
[[nodiscard]] constexpr auto kindIndex(ItemKind kind) noexcept -> std::size_t
{
  return static_cast<std::size_t>(kind);
}

/// Returns the kind of an item variant (its current alternative).
[[nodiscard]] inline auto kindOf(const Item& item) noexcept -> ItemKind
{
  return static_cast<ItemKind>(item.index());
}
