#include "armor_item_builder.h"
#include "item_damage_type.h"
#include "item_serialization.h"

#include <filesystem>
#include <optional>
#include <utility>

ArmorItemBuilder::ArmorItemBuilder() = default;

auto ArmorItemBuilder::withResistance(item::DamageType type, float amount)
  -> ArmorItemBuilder&
{
  item().setDamageResistance(type, amount);
  return *this;
}

auto ArmorItemBuilder::fromJson(const nlohmann::json& data)
  -> std::optional<ArmorItem>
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
  if (!jsonData.contains("damage_resistance") ||
      !jsonData["damage_resistance"].is_object())
  {
    return std::nullopt;
  }

  ArmorItemBuilder builder;
  builder.applyCommonFields(std::move(*common));

  for (const auto& [key, value] : jsonData["damage_resistance"].items())
  {
    if (!value.is_number())
    {
      continue;
    }
    auto damageType = item::damageTypeFromString(key);
    if (damageType.has_value())
    {
      builder.withResistance(*damageType, static_cast<float>(value));
    }
  }

  return builder.build();
}

auto ArmorItemBuilder::fromJson(const std::filesystem::path& path)
  -> std::optional<ArmorItem>
{
  const auto data = item::readJsonFile(path);
  if (!data.has_value())
  {
    return std::nullopt;
  }
  return fromJson(*data);
}
