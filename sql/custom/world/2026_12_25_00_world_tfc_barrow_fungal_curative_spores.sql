-- Barrow Deeps: Fungal Abomination (260433) and Fungal Brute (265713) could not be killed. The trash spells update
-- (2026_12_14_82) had them cast Curative Spores 1295371 on themselves on aggro, an INFERRED trigger. Client 71346 data for
-- 1295371: apply aura 20 (heal % of max health), 10% every 0.5 s, target the caster, infinite duration, no dispel type.
-- That is 20% of their health a second for the whole fight. The tooltip ("Curative spores flood the air, healing creatures
-- native to the area") describes an area effect, not a self-buff on pull, and we have no data on how live applies it.
-- Remove the aggro cast; both keep their melee, and the Brute keeps Trample and Forceful Howl. Safe to run again.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (260433,265713) AND `action_type` = 11 AND `action_param1` = 1295371;
