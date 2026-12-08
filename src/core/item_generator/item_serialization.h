#pragma once

#include <filesystem>
#include <nlohmann/json.hpp>
#include <optional>
#include <string>
#include <string_view>

#include "item_data_types/item_rarity.h"
#include "item_data_types/item_status.h"
#include "item_data_types/item_type.h"
#include "uuid.h"

namespace item
{

/// Computes the SHA-256 digest of `data` and returns it as a lowercase hex
/// string.
[[nodiscard]] std::string sha256Hex(std::string_view data);

/// Wraps an item payload in a signed envelope:
///   { "payload": <payload>, "hash": "<sha256 of payload.dump()>" }
[[nodiscard]] nlohmann::json signItem(const nlohmann::json& payload);

/// Verifies a signed envelope and returns the payload when the hash matches.
/// Returns std::nullopt when the envelope is malformed or was tampered with.
[[nodiscard]] std::optional<nlohmann::json>
verifyItem(const nlohmann::json& envelope);

/// Parses the serialized UUID from a verified item payload. Returns
/// std::nullopt when the "uuid" field is absent, is not a string, or is not a
/// valid UUID.
[[nodiscard]] std::optional<UUID> parseUuid(const nlohmann::json& payload);

/// Validates the fields shared by every item payload.
[[nodiscard]] bool hasValidCommonFields(const nlohmann::json& payload);

/// The fields every item payload carries. Owns the deserialized values so a
/// concrete builder can move them onto its item. Non-copyable (holds a UUID).
struct ParsedCommonItem
{
  UUID uuid;
  std::string name;
  std::string description;
  float weight;
  item::Rarity rarity;
  item::Type type;
  item::Status status;
  std::optional<UUID> owner;
};

/// Parses the fields shared by every item from a verified payload. Returns
/// std::nullopt when any common field is missing, is of the wrong type, or
/// has an unknown enum value.
[[nodiscard]] std::optional<ParsedCommonItem>
parseCommonFields(const nlohmann::json& payload);

/// Reads and parses a JSON file at the given path. Returns std::nullopt when
/// the file cannot be opened or its contents are not valid JSON.
[[nodiscard]] std::optional<nlohmann::json>
readJsonFile(const std::filesystem::path& path);

} // namespace item
