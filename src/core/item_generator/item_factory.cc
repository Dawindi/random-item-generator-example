#include "item_factory.h"

#include "armor_item_builder.h"
#include "item_builder.h"
#include "item_data_types/item_damage_type.h"
#include "item_data_types/item_status.h"
#include "item_preset/armor_preset.h"
#include "item_preset/base_preset.h"
#include "item_preset/weapon_preset.h"
#include "uuid.h"
#include "weapon_item_builder.h"

#include <cstddef>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace item
{

template <typename Builder>
auto ItemFactory::applyOwner(Builder& builder, const std::string& owner) const
  -> void
{
  if (!owner.empty())
  {
    auto parsedOwner = UUID::fromString(owner);
    if (parsedOwner.has_value())
    {
      builder.withStatus(Status::OWNED);
      builder.withOwner(std::move(*parsedOwner));
      return;
    }
  }
  builder.withStatus(Status::NOT_OWNDED);
}

auto ItemFactory::rollInRange(const RollRange& range, std::mt19937& rng) -> int
{
  std::uniform_real_distribution<double> chance(0.0, 1.0);
  if (chance(rng) < range.maxValueChance)
  {
    return range.max;
  }
  std::uniform_int_distribution<int> roll(range.min, range.max);
  return roll(rng);
}

auto ItemFactory::buildBaseItem(const BasePreset& preset, Rarity rarity,
                                const std::string& owner) const -> BaseItem
{
  ItemBuilder builder;
  builder.withName(preset.nameFor(rarity))
    .withDescription(std::string(preset.descriptionFor(rarity)))
    .withWeight(preset.weight)
    .withRarity(rarity)
    .withType(preset.type);
  applyOwner(builder, owner);
  return builder.build();
}

auto ItemFactory::buildArmorItem(const ArmorPreset& preset, Rarity rarity,
                                 std::mt19937& rng,
                                 const std::string& owner) const -> ArmorItem
{
  const RollRange resistance{
    .min = preset.minResistance,
    .max = preset.maxResistance,
    .maxValueChance = preset.maxValueChanceFor(rarity),
  };
  ArmorItemBuilder builder;
  builder.withName(preset.nameFor(rarity))
    .withDescription(std::string(preset.descriptionFor(rarity)))
    .withWeight(preset.weight)
    .withRarity(rarity)
    .withType(preset.type)
    .withResistance(DamageType::Physical,
                    static_cast<float>(rollInRange(resistance, rng)));
  applyOwner(builder, owner);
  return builder.build();
}

auto ItemFactory::buildWeaponItem(const WeaponPreset& preset, Rarity rarity,
                                  std::mt19937& rng,
                                  const std::string& owner) const -> WeaponItem
{
  const RollRange damage{
    .min = preset.minDamage,
    .max = preset.maxDamage,
    .maxValueChance = preset.maxValueChanceFor(rarity),
  };
  WeaponItemBuilder builder;
  builder.withName(preset.nameFor(rarity))
    .withDescription(std::string(preset.descriptionFor(rarity)))
    .withWeight(preset.weight)
    .withRarity(rarity)
    .withType(preset.type)
    .withDamage(preset.damageType, rollInRange(damage, rng))
    .withRangeInMeters(preset.rangeInMeters);
  applyOwner(builder, owner);
  return builder.build();
}

auto ItemFactory::generate(const CreateItemsRequest& request,
                           std::mt19937& rng) const -> std::vector<Item>
{
  std::vector<Item> items;
  items.reserve(request.count);

  std::vector<ItemKind> allowedKinds;
  for (const ItemKind kind :
       {ItemKind::Base, ItemKind::Armor, ItemKind::Weapon})
  {
    if (request.kinds.contains(kind))
    {
      allowedKinds.push_back(kind);
    }
  }

  std::vector<Rarity> allowedRarities;
  std::vector<double> rarityWeights;
  for (const Rarity rarity : kAllRarities)
  {
    if (request.rarities.contains(rarity))
    {
      allowedRarities.push_back(rarity);
      rarityWeights.push_back(rarityWeight(rarity));
    }
  }

  if (allowedKinds.empty() || allowedRarities.empty())
  {
    return items;
  }

  std::uniform_int_distribution<std::size_t> kindPick(0,
                                                      allowedKinds.size() - 1);
  std::uniform_int_distribution<std::size_t> basePresetPick(
    0, kBasePresets.size() - 1);
  std::uniform_int_distribution<std::size_t> armorPresetPick(
    0, kArmorPresets.size() - 1);
  std::uniform_int_distribution<std::size_t> weaponPresetPick(
    0, kWeaponPresets.size() - 1);

  // std::discrete_distribution renormalizes the weights over the allowed
  // rarities, so excluding a rarity redistributes its probability to the
  // remaining ones.
  std::discrete_distribution<std::size_t> rarityPick(rarityWeights.begin(),
                                                     rarityWeights.end());

  for (std::size_t i = 0; i < request.count; ++i)
  {
    const ItemKind kind = allowedKinds[kindPick(rng)];
    const Rarity rarity = allowedRarities[rarityPick(rng)];

    switch (kind)
    {
      case ItemKind::Base:
      {
        const BasePreset& preset = kBasePresets[basePresetPick(rng)];
        items.emplace_back(buildBaseItem(preset, rarity, request.owner));
        break;
      }
      case ItemKind::Armor:
      {
        const ArmorPreset& preset = kArmorPresets[armorPresetPick(rng)];
        items.emplace_back(buildArmorItem(preset, rarity, rng, request.owner));
        break;
      }
      case ItemKind::Weapon:
      {
        const WeaponPreset& preset = kWeaponPresets[weaponPresetPick(rng)];
        items.emplace_back(buildWeaponItem(preset, rarity, rng, request.owner));
        break;
      }
    }
  }

  return items;
}

} // namespace item
