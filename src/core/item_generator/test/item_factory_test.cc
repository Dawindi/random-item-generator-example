#include <gtest/gtest.h>

#include <cstddef>
#include <random>
#include <string>

#include "item.h"
#include "item_data_types/item_rarity.h"
#include "item_data_types/item_status.h"
#include "item_factory.h"

namespace
{

// gtest's TEST macro expands to `void TestBody()` and its ASSERT/EXPECT
// macros expand to `if` statements, so the trailing-return-type and
// cognitive-complexity checks fire on code we cannot edit. These two checks
// are suppressed for this test file for that reason.
// NOLINTBEGIN(modernize-use-trailing-return-type,
//             readability-function-cognitive-complexity)

using item::CreateItemsRequest;
using item::Filter;
using item::ItemFactory;

const std::string kOwnerUuid{"123e4567-e89b-12d3-a456-426614174000"};

TEST(ItemFactoryTest, GeneratesRequestedCount)
{
  std::mt19937 rng(12345);
  CreateItemsRequest request;
  request.count = 10;

  const auto items = ItemFactory{}.generate(request, rng);
  EXPECT_EQ(items.size(), 10U);
}

TEST(ItemFactoryTest, IsDeterministicForFixedSeed)
{
  CreateItemsRequest request;
  request.count = 50;

  std::mt19937 rngA(42);
  std::mt19937 rngB(42);
  const auto a = ItemFactory{}.generate(request, rngA);
  const auto b = ItemFactory{}.generate(request, rngB);

  ASSERT_EQ(a.size(), b.size());
  for (std::size_t i = 0; i < a.size(); ++i)
  {
    const bool equivalent =
      std::visit([](const auto& lhs, const auto& rhs)
                 { return lhs.isEquivalent(rhs); }, a[i], b[i]);
    EXPECT_TRUE(equivalent);
  }
}

TEST(ItemFactoryTest, RespectsKindIncludeFilter)
{
  std::mt19937 rng(1);
  CreateItemsRequest request;
  request.count = 20;
  request.kinds = Filter<ItemKind>{
    item::FilterInput<ItemKind>{.include = {ItemKind::Weapon}, .exclude = {}}};

  const auto items = ItemFactory{}.generate(request, rng);
  ASSERT_EQ(items.size(), 20U);
  for (const auto& item : items)
  {
    EXPECT_TRUE(std::holds_alternative<WeaponItem>(item));
  }
}

TEST(ItemFactoryTest, RespectsKindExcludeFilter)
{
  std::mt19937 rng(2);
  CreateItemsRequest request;
  request.count = 20;
  request.kinds = Filter<ItemKind>{
    item::FilterInput<ItemKind>{.include = {}, .exclude = {ItemKind::Weapon}}};

  const auto items = ItemFactory{}.generate(request, rng);
  ASSERT_EQ(items.size(), 20U);
  for (const auto& item : items)
  {
    EXPECT_FALSE(std::holds_alternative<WeaponItem>(item));
  }
}

TEST(ItemFactoryTest, RespectsRarityIncludeFilter)
{
  std::mt19937 rng(3);
  CreateItemsRequest request;
  request.count = 20;
  request.rarities = Filter<item::Rarity>{item::FilterInput<item::Rarity>{
    .include = {item::Rarity::Common}, .exclude = {}}};

  const auto items = ItemFactory{}.generate(request, rng);
  ASSERT_EQ(items.size(), 20U);
  for (const auto& item : items)
  {
    const auto rarity =
      std::visit([](const auto& it) { return it.getRarity(); }, item);
    EXPECT_EQ(rarity, item::Rarity::Common);
  }
}

TEST(ItemFactoryTest, AssignsOwnerWhenRequested)
{
  std::mt19937 rng(4);
  CreateItemsRequest request;
  request.count = 10;
  request.owner = kOwnerUuid;

  const auto items = ItemFactory{}.generate(request, rng);
  ASSERT_EQ(items.size(), 10U);
  for (const auto& item : items)
  {
    EXPECT_TRUE(std::visit([](const auto& it)
                           { return it.getOwner().has_value(); }, item));
    EXPECT_EQ(std::visit([](const auto& it)
                         { return it.getOwner().value().toString(); }, item),
              kOwnerUuid);
    EXPECT_EQ(std::visit([](const auto& it) { return it.getStatus(); }, item),
              item::Status::OWNED);
  }
}

TEST(ItemFactoryTest, LeavesUnOwnedWhenOwnerEmpty)
{
  std::mt19937 rng(5);
  CreateItemsRequest request;
  request.count = 10;
  request.owner = "";

  const auto items = ItemFactory{}.generate(request, rng);
  ASSERT_EQ(items.size(), 10U);
  for (const auto& item : items)
  {
    EXPECT_FALSE(std::visit([](const auto& it)
                            { return it.getOwner().has_value(); }, item));
    EXPECT_EQ(std::visit([](const auto& it) { return it.getStatus(); }, item),
              item::Status::NOT_OWNDED);
  }
}

TEST(ItemFactoryTest, TreatsInvalidOwnerAsUnOwned)
{
  std::mt19937 rng(8);
  CreateItemsRequest request;
  request.count = 10;
  request.owner = "not-a-uuid";

  const auto items = ItemFactory{}.generate(request, rng);
  ASSERT_EQ(items.size(), 10U);
  for (const auto& item : items)
  {
    EXPECT_FALSE(std::visit([](const auto& it)
                            { return it.getOwner().has_value(); }, item));
    EXPECT_EQ(std::visit([](const auto& it) { return it.getStatus(); }, item),
              item::Status::NOT_OWNDED);
  }
}

TEST(ItemFactoryTest, GeneratesValidItems)
{
  std::mt19937 rng(6);
  CreateItemsRequest request;
  request.count = 200;

  const auto items = ItemFactory{}.generate(request, rng);
  ASSERT_EQ(items.size(), 200U);
  for (const auto& item : items)
  {
    EXPECT_TRUE(std::visit([](const auto& it) { return it.isValid(); }, item));
  }
}

TEST(ItemFactoryTest, ReturnsEmptyWhenNoKindAllowed)
{
  std::mt19937 rng(7);
  CreateItemsRequest request;
  request.count = 5;
  request.kinds = Filter<ItemKind>{item::FilterInput<ItemKind>{
    .include = {},
    .exclude = {ItemKind::Base, ItemKind::Armor, ItemKind::Weapon}}};

  const auto items = ItemFactory{}.generate(request, rng);
  EXPECT_TRUE(items.empty());
}

// NOLINTEND(modernize-use-trailing-return-type,
//           readability-function-cognitive-complexity)

} // namespace
