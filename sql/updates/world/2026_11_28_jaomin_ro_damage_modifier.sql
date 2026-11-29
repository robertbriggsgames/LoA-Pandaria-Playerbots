-- Jaomin Ro (Disciple's Challenge / bridge spar) melee overtune fix — durable SQL.
-- LoA has no mindmg/maxdmg columns; SelectLevel sets weapon damage from
-- creature_classlevelstats.damage_exp4 (L3 warrior = 14 → 14–21).
-- Loading DamageModifier into dmg_multiplier (core change) lets this SQL stick
-- across world recreates. Target retail wiki melee ~3–4.
--
-- 14 * 0.20 = 2.8, 21 * 0.20 = 4.2 (± AP/14) ≈ retail 3–4.

UPDATE `creature_template`
SET `DamageModifier` = 0.20
WHERE `entry` = 54611 AND `name` = 'Jaomin Ro';

-- Stifled Pride trainees (same spar pattern; L1 damage_exp4=8 → 8–12 was placeholder-high).
-- Scale similarly toward ~2–3 retail-ish spar taps.
UPDATE `creature_template`
SET `DamageModifier` = 0.25
WHERE `entry` IN (54587, 65471) AND `name` LIKE 'Tushui Trainee%';
