#pragma once

#include <algorithm>
#include <array>
#include <cctype>
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>

namespace item
{

enum class Rarity : int
{
  Common,
  Uncommon,
  Rare,
  Epic,
  Legendary,
  Artifact,
};

/// Every rarity, in Rarity order, for iteration (e.g. filtering a create
/// request).
inline constexpr std::array<Rarity, 6> kAllRarities = {
  Rarity::Common, Rarity::Uncommon,  Rarity::Rare,
  Rarity::Epic,   Rarity::Legendary, Rarity::Artifact,
};

/// Base selection weight for a rarity during random item generation. Higher
/// means more likely. A create request renormalizes these weights over the
/// rarities it allows, so excluding a rarity redistributes its probability
/// to the remaining ones.
[[nodiscard]] constexpr double rarityWeight(Rarity rarity)
{
  switch (rarity)
  {
    case Rarity::Common:
      return 60.0;
    case Rarity::Uncommon:
      return 25.0;
    case Rarity::Rare:
      return 10.0;
    case Rarity::Epic:
      return 3.0;
    case Rarity::Legendary:
      return 1.5;
    case Rarity::Artifact:
      return 0.5;
  }
  return 0.0;
}

[[nodiscard]] static constexpr const char* rarityToString(Rarity rarity)
{
  switch (rarity)
  {
    case Rarity::Common:
      return "Common";
    case Rarity::Uncommon:
      return "Uncommon";
    case Rarity::Rare:
      return "Rare";
    case Rarity::Epic:
      return "Epic";
    case Rarity::Legendary:
      return "Legendary";
    case Rarity::Artifact:
      return "Artifact";
  }
  return "";
}

[[nodiscard]] inline std::optional<Rarity> rarityFromString(std::string_view s)
{
  if (s.empty())
    return std::nullopt;

  std::string lower(s);
  std::transform(lower.begin(), lower.end(), lower.begin(),
                 [](unsigned char c) { return std::tolower(c); });

  if (lower == "common")
    return Rarity::Common;
  else if (lower == "uncommon")
    return Rarity::Uncommon;
  else if (lower == "rare")
    return Rarity::Rare;
  else if (lower == "epic")
    return Rarity::Epic;
  else if (lower == "legendary")
    return Rarity::Legendary;
  else if (lower == "artifact")
    return Rarity::Artifact;
  return std::nullopt;
}

} // namespace item
