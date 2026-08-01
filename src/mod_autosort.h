/*
 * Credits: silviu20092
 */

#ifndef _MOD_AUTOSORT_H_
#define _MOD_AUTOSORT_H_

#include "Player.h"
#include "Item.h"

#include <algorithm>
#include <vector>
#include <unordered_map>

namespace ModAutosort
{
    using SlotPos = std::pair<uint8, uint8>;

    struct SortScope
    {
        std::vector<SlotPos> mainPool;
        std::vector<std::vector<SlotPos>> specialPools;
        std::vector<SlotPos> allPositions;
    };

    inline std::unordered_map<ObjectGuid, time_t> lastSortTime;

    uint16 MakePos(uint8 bag, uint8 slot);
    int32 BagOrderKey(uint8 bagSlot);
    bool IsNormalBag(Bag* bag);

    bool IsEnabled();
    bool MergeStacks();
    bool SortEnabled();
    bool SortOnLogin();
    uint32 SortCooldown();
    std::string GetPinnedItems();
    bool IsPeriodicEnabled();
    uint32 PeriodicInterval();
    bool SkipPeriodicIfLooting();
    bool SkipPeriodicIfInCombat();
    bool SortBankOnPeriodic();
    std::string PeriodicSortMessage();

    bool IsOnCooldown(const Player* player);
    void RefreshCooldown(Player* player);

    std::unordered_map<uint32, uint32> BuildPinnedPriorityMap();

    int32 GetClassSortWeight(uint32 itemClass);
    bool CompareItems(Item* a, Item* b);
    void MergeStacksInSlots(Player* player, std::vector<SlotPos> const& positions);
    void SortPositions(Player* player, std::vector<SlotPos> const& orderedPositions, std::unordered_map<uint32, uint32> const& pinnedPriority);

    SortScope BuildScope(Player* player, uint8 itemStart, uint8 itemEnd, uint8 bagStart, uint8 bagEnd);
    SortScope BuildBagScope(Player* player);
    SortScope BuildBankScope(Player* player);
    void RunScope(Player* player, SortScope const& scope, bool merge, bool sort, std::unordered_map<uint32, uint32> const& pinnedPriority);

    void DoSort(Player* player, bool doBags, bool doBank);

    bool ShouldSkipPeriodicSort(Player* player);
}

#endif // _MOD_AUTOSORT_H_
