#pragma once

#include <filesystem>
#include <optional>

#include "armor_item.h"
#include "item_builder_base.h"
#include "item_data_types/item_damage_type.h"

/// Fluent builder for constructing ArmorItem objects.
///
/// The common fluent setters (withName, withDescription, withWeight,
/// withRarity, withType, withStatus, withOwner) and build() are inherited
/// from ItemBuilderBase<ArmorItem, ArmorItemBuilder>.
///
/// Usage:
///   auto helmet = ArmorItemBuilder()
///     .withName("Iron Helmet")
///     .withType(item::Type::HeadGear)
///     .withRarity(item::Rarity::Common)
///     .withResistance(item::DamageType::Physical, 15.0f)
///     .withResistance(item::DamageType::Fire, 5.0f)
///     .build();
class ArmorItemBuilder : public ItemBuilderBase<ArmorItem, ArmorItemBuilder>
{
  public:
  ArmorItemBuilder();
  ~ArmorItemBuilder() = default;

  // Non-copyable (holds a non-copyable UUID via ArmorItem).
  ArmorItemBuilder(const ArmorItemBuilder&) = delete;
  ArmorItemBuilder& operator=(const ArmorItemBuilder&) = delete;

  // Movable.
  ArmorItemBuilder(ArmorItemBuilder&&) noexcept = default;
  ArmorItemBuilder& operator=(ArmorItemBuilder&&) noexcept = default;

  /// Adds or updates a damage-resistance entry for the given damage type.
  /// Multiple calls with different types accumulate resistance entries.
  ArmorItemBuilder& withResistance(item::DamageType type, float amount);

  /// Creates an ArmorItem from a signed envelope (as produced by toJson()).
  /// Returns std::nullopt if the envelope is missing, its hash does not match
  /// the payload, required fields are missing or invalid, or the "uuid" field
  /// is absent or malformed. The deserialized item keeps the serialized UUID.
  /// The optional "owner" field is restored when present. An optional
  /// "damage_resistance" object maps damage-type strings to float amounts.
  static std::optional<ArmorItem> fromJson(const nlohmann::json& data);

  /// Creates an ArmorItem from a JSON file at the given path. Returns
  /// std::nullopt if the file cannot be read or the JSON is invalid.
  static std::optional<ArmorItem> fromJson(const std::filesystem::path& path);
};
