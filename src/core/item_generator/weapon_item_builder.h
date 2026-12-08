#pragma once

#include <filesystem>
#include <optional>

#include "item_builder_base.h"
#include "item_data_types/item_damage_type.h"
#include "weapon_item.h"

/// Fluent builder for constructing WeaponItem objects.
///
/// The common fluent setters (withName, withDescription, withWeight,
/// withRarity, withType, withStatus, withOwner) and build() are inherited
/// from ItemBuilderBase<WeaponItem, WeaponItemBuilder>.
///
/// Usage:
///   auto sword = WeaponItemBuilder()
///     .withName("Flaming Sword")
///     .withType(item::Type::OneHandedPrimary)
///     .withRarity(item::Rarity::Rare)
///     .withDamage(item::DamageType::Physical, 5)
///     .withDamage(item::DamageType::Fire, 5)
///     .build();
class WeaponItemBuilder : public ItemBuilderBase<WeaponItem, WeaponItemBuilder>
{
  public:
  WeaponItemBuilder();
  ~WeaponItemBuilder() = default;

  // Non-copyable (holds a non-copyable UUID via WeaponItem).
  WeaponItemBuilder(const WeaponItemBuilder&) = delete;
  WeaponItemBuilder& operator=(const WeaponItemBuilder&) = delete;

  // Movable.
  WeaponItemBuilder(WeaponItemBuilder&&) noexcept = default;
  WeaponItemBuilder& operator=(WeaponItemBuilder&&) noexcept = default;

  /// Adds or updates a damage entry for the given damage type. Multiple
  /// calls with different types accumulate damage entries.
  WeaponItemBuilder& withDamage(item::DamageType type, int amount);

  /// Sets the weapon's range in meters.
  WeaponItemBuilder& withRangeInMeters(float range);

  /// Creates a WeaponItem from a signed envelope (as produced by toJson()).
  /// Returns std::nullopt if the envelope is missing, its hash does not match
  /// the payload, required fields are missing or invalid, or the "uuid" field
  /// is absent or malformed. The deserialized item keeps the serialized UUID.
  /// The optional "owner" field is restored when present. An optional "damage"
  /// object maps damage-type strings to integer amounts.
  static std::optional<WeaponItem> fromJson(const nlohmann::json& data);

  /// Creates a WeaponItem from a JSON file at the given path. Returns
  /// std::nullopt if the file cannot be read or the JSON is invalid.
  static std::optional<WeaponItem> fromJson(const std::filesystem::path& path);
};
