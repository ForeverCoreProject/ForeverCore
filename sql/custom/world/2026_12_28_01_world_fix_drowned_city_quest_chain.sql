-- Fixes The Drowned City quest chain by adding the correct prerequisites
-- for the Southshore breadcrumb, dungeon quests, and their follow-up quests.

-- Source: In-game testing identified that the dungeon quests and their
-- follow-up quests could be accepted without completing the intended
-- prerequisite quests.

-- Requires completing chain ending with "Troll Witchery" in 
-- Stranglethorn Vale before the breadcrumb to Southshore can be acquired 
UPDATE quest_template_addon
SET PrevQuestID = 205
WHERE ID = 95786;

-- Require breadcrumb quest "An Acquaintance in Southshore" to accept
-- "Magics of the Drowned City" and "Take Two With Water" 
UPDATE quest_template_addon
SET PrevQuestID = 95786
WHERE ID = 95788;

UPDATE quest_template_addon
SET PrevQuestID = 95786
WHERE ID = 95787;

-- Require completion of "Magics of the Drowned City" to begin the reward quest 
-- "The Web of Magic" 
UPDATE quest_template_addon
SET PrevQuestID = 95788
WHERE ID = 95798;

-- Require completion of "Take Two With Water" to begin the reward quest
-- "Findings for the Explorer's League" 
UPDATE quest_template_addon
SET PrevQuestID = 95787
WHERE ID = 95799;
