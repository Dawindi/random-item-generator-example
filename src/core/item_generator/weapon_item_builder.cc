#include "weapon_item_builder.h"
#include "item_damage_type.h"
#include "item_serialization.h"

#include <filesystem>
#include <optional>
#include <utility>

WeaponItemBuilder::WeaponItemBuilder() = default;

auto WeaponItemBuilder::withDamage(item::DamageType type, int amount)
  -> WeaponItemBuilder&
{
  item().setDamage(type, amount);
  return *this;
}

auto WeaponItemBuilder::withRangeInMeters(float range) -> WeaponItemBuilder&
{
  item().setRangeInMeters(range);
  return *this;
}

auto WeaponItemBuilder::fromJson(const nlohmann::json& data)
  -> std::optional<WeaponItem>
{
  const auto payload = item::verifyItem(data);
  if (!payload.has_value())
  {
    return std::nullopt;
  }

  auto common = item::parseCommonFields(*payload);
  if (!common.has_value())
  {
    return std::nullopt;
  }

  const nlohmann::json& jsonData = *payload;
  if (!jsonData.contains("damage") || !jsonData["damage"].is_object())
  {
    return std::nullopt;
  }
  if (!jsonData.contains("rangeInMeters") ||
      !jsonData["rangeInMeters"].is_number())
  {
    return std::nullopt;
  }

  WeaponItemBuilder builder;
  builder.applyCommonFields(std::move(*common));
  builder.withRangeInMeters(static_cast<float>(jsonData["rangeInMeters"]));

  for (const auto& [key, value] : jsonData["damage"].items())
  {
    if (!value.is_number_integer())
    {
      continue;
    }
    auto damageType = item::damageTypeFromString(key);
    if (damageType.has_value())
    {
      builder.withDamage(*damageType, static_cast<int>(value));
    }
  }

  return builder.build();
}

auto WeaponItemBuilder::fromJson(const std::filesystem::path& path)
  -> std::optional<WeaponItem>
{
  const auto data = item::readJsonFile(path);
  if (!data.has_value())
  {
    return std::nullopt;
  }
  return fromJson(*data);
}
