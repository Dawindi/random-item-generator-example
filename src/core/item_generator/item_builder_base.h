#pragma once

#include <optional>
#include <string>
#include <utility>

#include "item_data_types/item_rarity.h"
#include "item_data_types/item_status.h"
#include "item_data_types/item_type.h"
#include "item_serialization.h"
#include "uuid.h"

/// Shared fluent-builder machinery for every concrete item builder.
///
/// `TItem` is the concrete item type the builder constructs (BaseItem,
/// ArmorItem, WeaponItem, …); `Derived` is the concrete builder class, via
/// the curiously recurring template pattern, so the common `with*` methods
/// return `Derived&` and a fluent chain can interleave type-specific methods.
///
/// Concrete builders inherit publicly and add only their type-specific
/// methods. ItemBuilderBase is a friend of the item classes (see base_item.h,
/// armor_item.h, weapon_item.h) so it can default-construct `item_` and call
/// the protected common setters.
template <typename TItem, typename Derived>
class ItemBuilderBase
{
  public:
  ItemBuilderBase() = default;
  ~ItemBuilderBase() = default;

  // Non-copyable (holds a non-copyable UUID via TItem).
  ItemBuilderBase(const ItemBuilderBase&) = delete;
  ItemBuilderBase& operator=(const ItemBuilderBase&) = delete;

  // Movable.
  ItemBuilderBase(ItemBuilderBase&&) noexcept = default;
  ItemBuilderBase& operator=(ItemBuilderBase&&) noexcept = default;

  /// Sets the item's name.
  auto withName(const std::string& name) -> Derived&
  {
    item_.setName(name);
    return self();
  }

  /// Sets the item's description.
  auto withDescription(const std::string& description) -> Derived&
  {
    item_.setDescription(description);
    return self();
  }

  /// Sets the item's weight.
  auto withWeight(float weight) -> Derived&
  {
    item_.setWeight(weight);
    return self();
  }

  /// Sets the item's rarity.
  auto withRarity(item::Rarity rarity) -> Derived&
  {
    item_.setRarity(rarity);
    return self();
  }

  /// Sets the item's type.
  auto withType(item::Type type) -> Derived&
  {
    item_.setType(type);
    return self();
  }

  /// Sets the item's status.
  auto withStatus(item::Status status) -> Derived&
  {
    item_.setStatus(status);
    return self();
  }

  /// Sets the item's owner from an optional UUID.
  auto withOwner(std::optional<UUID> owner) -> Derived&
  {
    item_.setOwner(std::move(owner));
    return self();
  }

  /// Sets the item's owner from a UUID rvalue. The UUID is moved into the
  /// item.
  auto withOwner(UUID&& owner) -> Derived&
  {
    item_.setOwner(std::optional<UUID>(std::move(owner)));
    return self();
  }

  /// Builds and returns the constructed item. After calling build(), the
  /// builder is left in a moved-from state and should not be reused.
  auto build() -> TItem { return std::move(item_); }

  protected:
  /// The item under construction. Concrete builders use this to apply
  /// type-specific fields and to run shared deserialization.
  auto item() noexcept -> TItem& { return item_; }
  auto item() const noexcept -> const TItem& { return item_; }

  /// Applies the shared deserialized fields to the item. ItemBuilderBase is
  /// a friend of BaseItem, so it can set the protected common fields.
  auto applyCommonFields(item::ParsedCommonItem&& common) -> void
  {
    item_.setUUID(std::move(common.uuid));
    item_.setName(common.name);
    item_.setDescription(common.description);
    item_.setWeight(common.weight);
    item_.setRarity(common.rarity);
    item_.setType(common.type);
    item_.setStatus(common.status);
    item_.setOwner(std::move(common.owner));
  }

  private:
  auto self() noexcept -> Derived& { return static_cast<Derived&>(*this); }

  TItem item_;
};
