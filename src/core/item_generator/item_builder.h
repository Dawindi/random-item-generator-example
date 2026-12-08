#pragma once

#include <filesystem>
#include <optional>

#include "base_item.h"
#include "item_builder_base.h"

/// Fluent builder for constructing BaseItem objects.
///
/// The common fluent setters (withName, withDescription, withWeight,
/// withRarity, withType, withStatus, withOwner) and build() are inherited
/// from ItemBuilderBase<BaseItem, ItemBuilder>.
///
/// Usage:
///   auto sword = ItemBuilder()
///     .withName("Excalibur")
///     .withType(item::Type::OneHandedPrimary)
///     .withRarity(item::Rarity::Legendary)
///     .build();
class ItemBuilder : public ItemBuilderBase<BaseItem, ItemBuilder>
{
  public:
  ItemBuilder();
  ~ItemBuilder() = default;

  // Non-copyable (holds a non-copyable UUID via BaseItem).
  ItemBuilder(const ItemBuilder&) = delete;
  ItemBuilder& operator=(const ItemBuilder&) = delete;

  // Movable.
  ItemBuilder(ItemBuilder&&) noexcept = default;
  ItemBuilder& operator=(ItemBuilder&&) noexcept = default;

  /// Creates a BaseItem from a signed envelope (as produced by toJson()).
  /// Returns std::nullopt if the envelope is missing, its hash does not match
  /// the payload, required fields are missing or invalid, or the "uuid" field
  /// is absent or malformed. The deserialized item keeps the serialized UUID.
  /// The optional "owner" field is restored when present.
  static std::optional<BaseItem> fromJson(const nlohmann::json& data);

  /// Creates a BaseItem from a JSON file at the given path. Returns
  /// std::nullopt if the file cannot be read or the JSON is invalid.
  static std::optional<BaseItem> fromJson(const std::filesystem::path& path);

  /// Creates a duplicate of the given item with a new UUID. All fields
  /// except the UUID are copied from the original. The owner is set to the
  /// provided optional (defaults to std::nullopt).
  static BaseItem duplicateItem(const BaseItem& original,
                                std::optional<UUID> owner = std::nullopt);
};
