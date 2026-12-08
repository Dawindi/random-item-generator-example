#pragma once

#include <cstddef>
#include <random>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "item.h"
#include "item_data_types/item_rarity.h"

namespace item
{

struct ArmorPreset;
struct BasePreset;
struct WeaponPreset;

template <typename T>
struct FilterInput
{
  std::set<T> include;
  std::set<T> exclude;
};

/// Include/exclude filter over a set of allowed values.
///
/// An empty `include` means "everything included"; otherwise only values in
/// `include` pass. Values in `exclude` are always rejected. With both empty,
/// every value is allowed.
template <typename T>
class Filter
{
  public:
  Filter() = default;

  /// Builds a filter. `include` lists the allowed values (empty means every
  /// value is allowed); `exclude` lists values that are always rejected.
  Filter(FilterInput<T> filterInput)
    : include(std::move(filterInput.include)),
      exclude(std::move(filterInput.exclude))
  {
  }

  [[nodiscard]] auto contains(const T& value) const -> bool
  {
    if (!include.empty() && !include.contains(value))
    {
      return false;
    }
    return !exclude.contains(value);
  }

  private:
  std::set<T> include;
  std::set<T> exclude;
};

/// A request to generate a batch of items.
struct CreateItemsRequest
{
  /// Number of items to generate.
  std::size_t count = 0;

  /// Which item kinds (Base/Armor/Weapon) may be generated.
  Filter<ItemKind> kinds;

  /// Which rarities may be assigned. The selection weights renormalize over
  /// this subset, so excluding a rarity redistributes its probability.
  Filter<Rarity> rarities;

  /// Owner of every generated item, as a UUID string. Empty (or a non-UUID
  /// string) leaves items unowned (Status::NOT_OWNDED); a valid UUID string
  /// assigns that UUID as the owner of every generated item (Status::OWNED).
  std::string owner;
};

/// Randomly generates batches of items from the preset database.
class ItemFactory
{
  public:
  /// Generates `request.count` items honoring the request's kind and rarity
  /// filters. Returns an empty vector when the filters leave no kinds or
  /// rarities to pick from.
  [[nodiscard]] auto generate(const CreateItemsRequest& request,
                              std::mt19937& rng) const -> std::vector<Item>;

  private:
  /// A value range to roll within, plus the chance of rolling the maximum.
  struct RollRange
  {
    int min;
    int max;
    double maxValueChance;
  };

  /// Rolls a value in [min, max]; with probability maxValueChance returns
  /// max instead.
  static auto rollInRange(const RollRange& range, std::mt19937& rng) -> int;

  /// Applies the request's owner (a UUID string) to the item. An empty or
  /// invalid string leaves the item unowned; a valid UUID string assigns
  /// that UUID as the owner.
  template <typename Builder>
  auto applyOwner(Builder& builder, const std::string& owner) const -> void;

  auto buildBaseItem(const BasePreset& preset, Rarity rarity,
                     const std::string& owner) const -> BaseItem;
  auto buildArmorItem(const ArmorPreset& preset, Rarity rarity,
                      std::mt19937& rng, const std::string& owner) const
    -> ArmorItem;
  auto buildWeaponItem(const WeaponPreset& preset, Rarity rarity,
                       std::mt19937& rng, const std::string& owner) const
    -> WeaponItem;
};

} // namespace item
