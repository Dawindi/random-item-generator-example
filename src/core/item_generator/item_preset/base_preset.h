#pragma once

#include <array>
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>

#include "item_data_types/item_type.h"
#include "item_preset.h"

namespace item
{

/// Blueprint describing how a base item of a given kind is generated.
///
/// Mostly plain old data: a trivially copyable aggregate holding non-owning
/// views into static string data and scalars. Presets hold no randomness
/// themselves and are copied when an item is created from them.
// NOLINTBEGIN (clang-tidy misc-non-private-member-variables-in-classes)
struct BasePreset
{
  /// Base name of the generated item, before rarity modifiers are applied.
  std::string_view name;

  /// Base description of the generated item, before rarity modifiers are
  /// applied.
  std::string_view description;

  /// Item slot of the generated base item.
  Type type = Type::Consumable;

  /// Weight of the generated base item.
  float weight = 0.1F;

  /// Per-rarity modifications applied during generation.
  RarityModifiers rarityModifiers;
  // NOLINTEND (clang-tidy misc-non-private-member-variables-in-classes)

  /// Returns the modifiers for the given rarity.
  [[nodiscard]] constexpr auto modifierFor(Rarity rarity) const
    -> const RarityModifier&
  {
    return rarityModifiers.modifierFor(rarity);
  }

  /// Returns the item name with the given rarity's modifiers applied.
  [[nodiscard]] constexpr std::string nameFor(Rarity rarity) const
  {
    const RarityModifier& modifier = modifierFor(rarity);
    return std::string(modifier.namePrefix) + std::string(name) +
           std::string(modifier.nameSuffix);
  }

  /// Returns the item description with the given rarity's modifiers applied.
  [[nodiscard]] constexpr std::string_view descriptionFor(Rarity rarity) const
  {
    const RarityModifier& modifier = modifierFor(rarity);
    if (!modifier.description.empty())
    {
      return modifier.description;
    }
    return description;
  }

  /// Returns the probability that a value roll yields the maximum of the
  /// preset's value range. Base items have no rolled value range, so the
  /// database keeps these chances at zero.
  [[nodiscard]] constexpr double maxValueChanceFor(Rarity rarity) const
  {
    return modifierFor(rarity).maxValueChance;
  }
};

/// Identifiers for the base presets known to the database.
enum class BasePresetId : std::uint8_t
{
  Consumable,
  Currency,
};

// ---------------------------------------------------------------------------
//  Preset database
//
//  All entries are constexpr: they are fully accessible from anywhere and
//  cannot be modified at runtime, so no further encapsulation is needed.
// ---------------------------------------------------------------------------

/// Blueprint for a consumable: a lightweight single-use item.
inline constexpr BasePreset kConsumablePreset = BasePreset{
  .name = "Potion",
  .description = "A simple potion",
  .type = Type::Consumable,
  .weight = 0.3F,
  .rarityModifiers =
    RarityModifiers{
      .common =
        RarityModifier{
          .namePrefix = "",
          .nameSuffix = "",
          .description = "",
          .maxValueChance = 0.0,
        },
      .uncommon =
        RarityModifier{
          .namePrefix = "Fine ",
          .nameSuffix = "",
          .description = "A fine potion",
          .maxValueChance = 0.0,
        },
      .rare =
        RarityModifier{
          .namePrefix = "Rare ",
          .nameSuffix = "",
          .description = "A well-crafted potion",
          .maxValueChance = 0.0,
        },
      .epic =
        RarityModifier{
          .namePrefix = "Epic ",
          .nameSuffix = "",
          .description = "A masterwork potion",
          .maxValueChance = 0.0,
        },
      .legendary =
        RarityModifier{
          .namePrefix = "Legendary ",
          .nameSuffix = "",
          .description = "A potion of legend",
          .maxValueChance = 0.0,
        },
      .artifact =
        RarityModifier{
          .namePrefix = "Artifact ",
          .nameSuffix = "",
          .description = "An ancient potion of immense power",
          .maxValueChance = 0.0,
        },
    },
};

/// Blueprint for a currency item: a small coin.
inline constexpr BasePreset kCurrencyPreset = BasePreset{
  .name = "Coin",
  .description = "A small coin",
  .type = Type::Currency,
  .weight = 0.1F,
  .rarityModifiers =
    RarityModifiers{
      .common =
        RarityModifier{
          .namePrefix = "",
          .nameSuffix = "",
          .description = "",
          .maxValueChance = 0.0,
        },
      .uncommon =
        RarityModifier{
          .namePrefix = "Fine ",
          .nameSuffix = "",
          .description = "A fine coin",
          .maxValueChance = 0.0,
        },
      .rare =
        RarityModifier{
          .namePrefix = "Rare ",
          .nameSuffix = "",
          .description = "A well-crafted coin",
          .maxValueChance = 0.0,
        },
      .epic =
        RarityModifier{
          .namePrefix = "Epic ",
          .nameSuffix = "",
          .description = "A masterwork coin",
          .maxValueChance = 0.0,
        },
      .legendary =
        RarityModifier{
          .namePrefix = "Legendary ",
          .nameSuffix = "",
          .description = "A coin of legend",
          .maxValueChance = 0.0,
        },
      .artifact =
        RarityModifier{
          .namePrefix = "Artifact ",
          .nameSuffix = "",
          .description = "An ancient coin of immense power",
          .maxValueChance = 0.0,
        },
    },
};

/// All base presets known to the database, in BasePresetId order. Keep this
/// registry in sync with the BasePresetId enum so it can be indexed by it.
inline constexpr std::array<BasePreset, 2> kBasePresets = {
  kConsumablePreset,
  kCurrencyPreset,
};

/// Returns a copy of the preset registered under the given id, or
/// std::nullopt if the id is not registered. Presets have no identity of
/// their own and are trivially cheap to copy (non-owning string views and
/// scalars only), so handing out copies cannot affect the database.
[[nodiscard]] constexpr auto getBasePreset(const BasePresetId identifier)
  -> std::optional<BasePreset>
{
  const auto index = static_cast<std::size_t>(identifier);
  if (index >= kBasePresets.size())
  {
    return std::nullopt;
  }
  return kBasePresets[index];
}

} // namespace item
