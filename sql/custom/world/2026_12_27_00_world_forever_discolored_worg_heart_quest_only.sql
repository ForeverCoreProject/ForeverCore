-- Wild Hearts (429, Rane Yorick 1950, Silverpine Forest): the Discolored Worg Heart 3164 dropped from the worgs for everyone, also
-- without the quest (Discord bug report by MalformedPacket, 2026-12-27).
-- The sniff import (2026_10_01_04) had it as a quest drop on Worg 1765, Mottled Worg 1766 and Bloodsnout Worg 1923. The VMaNGOS loot
-- import (2026_10_24_10) replaced those rows with plain drops.
-- Source: creature query of the Forever client (build 70124, `creature_questitem`) lists 3164 as a quest item of 1765, 1766 and 1923.
-- Gorefang 12431 is not in that data: he drops the same heart for the same quest, so he gets the same flag. Chances stay as they are.
-- Safe to run more than once.
UPDATE `creature_loot_template` SET `QuestRequired` = 1
WHERE `ItemType` = 0 AND `Item` = 3164 AND `Entry` IN (1765, 1766, 1923, 12431);
