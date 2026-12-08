#include "item_builder.h"
#include "item_serialization.h"

#include <filesystem>
#include <optional>
#include <utility>

ItemBuilder::ItemBuilder() = default;

auto ItemBuilder::fromJson(const nlohmann::json& data)
  -> std::optional<BaseItem>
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

  ItemBuilder builder;
  builder.applyCommonFields(std::move(*common));
  return builder.build();
}

auto ItemBuilder::fromJson(const std::filesystem::path& path)
  -> std::optional<BaseItem>
{
  const auto data = item::readJsonFile(path);
  if (!data.has_value())
  {
    return std::nullopt;
  }
  return fromJson(*data);
}

auto ItemBuilder::duplicateItem(const BaseItem& original,
                                std::optional<UUID> owner) -> BaseItem
{
  ItemBuilder builder;
  builder.withName(original.getName())
    .withDescription(original.getDescription())
    .withWeight(original.getWeight())
    .withRarity(original.getRarity())
    .withType(original.getType())
    .withStatus(original.getStatus())
    .withOwner(std::move(owner));
  return builder.build();
}
