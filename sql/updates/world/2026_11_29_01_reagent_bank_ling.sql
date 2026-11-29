-- Ling <Reagent Banker> for LoA MoP (entry 500012, ScriptName npc_reagent_banker)
-- Survives DB recreate when re-applied from /opt/loa/customs or sql/updates.
-- Capitals (Alliance + Horde) + Pandaria shrine vaults.

SET @Entry := 500012;

DELETE FROM `creature` WHERE `id` = @Entry;
DELETE FROM `creature_template_model` WHERE `CreatureID` = @Entry;
DELETE FROM `creature_template` WHERE `entry` = @Entry;

INSERT INTO `creature_template` (
  `entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `difficulty_entry_4`, `difficulty_entry_5`,
  `KillCredit1`, `KillCredit2`, `name`, `femaleName`, `subname`, `IconName`, `gossip_menu_id`,
  `minlevel`, `maxlevel`, `exp`, `exp_unk`, `faction`, `npcflag`, `npcflag2`,
  `speed_walk`, `speed_run`, `scale`, `rank`, `dmgschool`, `DamageModifier`,
  `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`,
  `family`, `trainer_type`, `trainer_class`, `trainer_race`,
  `type`, `type_flags`, `type_flags2`, `lootid`, `pickpocketloot`, `skinloot`,
  `resistance1`, `resistance2`, `resistance3`, `resistance4`, `resistance5`, `resistance6`,
  `spell1`, `spell2`, `spell3`, `spell4`, `spell5`, `spell6`, `spell7`, `spell8`,
  `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`,
  `Health_mod`, `Mana_mod`, `Mana_mod_extra`, `Armor_mod`, `RacialLeader`,
  `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`,
  `movementId`, `RegenHealth`, `VignetteID`, `TrackingQuestID`, `mechanic_immune_mask`, `flags_extra`,
  `ScriptName`, `VerifiedBuild`
) VALUES (
  @Entry, 0, 0, 0, 0, 0,
  0, 0, 'Ling', '', 'Reagent Banker', NULL, 0,
  90, 90, 4, 0, 35, 1, 0,
  1, 1.14286, 1, 0, 0, 1,
  2000, 2000, 1, 0, 0, 0,
  0, 0, 0, 0,
  7, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, '', 0, 1,
  1, 1, 1, 1, 0,
  0, 0, 0, 0, 0, 0,
  0, 1, 0, 0, 0, 2,
  'npc_reagent_banker', 18414
);

INSERT INTO `creature_template_model`
(`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
VALUES
(@Entry, 0, 15965, 1, 1, 18414);

-- Fixed guids (durable across re-apply)
-- Stormwind bank
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`,
 `position_x`, `position_y`, `position_z`, `orientation`,
 `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`)
VALUES
(5127635, @Entry, 0, 1519, 5148, 1, 1, 0, 0,
 -8905.5, 630.2, 99.65, 4.0,
 300, 0, 0, 1, 0, 0);

-- Ironforge bank
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`,
 `position_x`, `position_y`, `position_z`, `orientation`,
 `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`)
VALUES
(5127639, @Entry, 0, 1537, 5719, 1, 1, 0, 0,
 -4882.0, -1008.0, 504.02, 2.4,
 300, 0, 0, 1, 0, 0);

-- Darnassus bank
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`,
 `position_x`, `position_y`, `position_z`, `orientation`,
 `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`)
VALUES
(5127640, @Entry, 1, 1657, 1657, 1, 1, 0, 0,
 9935.0, 2514.0, 1317.66, 5.0,
 300, 0, 0, 1, 0, 0);

-- Exodar bank
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`,
 `position_x`, `position_y`, `position_z`, `orientation`,
 `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`)
VALUES
(5127641, @Entry, 530, 3557, 3557, 1, 1, 0, 0,
 -3910.0, -11548.0, -150.0, 3.1,
 300, 0, 0, 1, 0, 0);

-- Orgrimmar bank (Valley of Strength)
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`,
 `position_x`, `position_y`, `position_z`, `orientation`,
 `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`)
VALUES
(5127636, @Entry, 1, 1637, 5170, 1, 1, 0, 0,
 1518.0, -4358.0, 21.12, 2.0,
 300, 0, 0, 1, 0, 0);

-- Undercity bank
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`,
 `position_x`, `position_y`, `position_z`, `orientation`,
 `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`)
VALUES
(5127642, @Entry, 0, 1497, 1497, 1, 1, 0, 0,
 1588.0, 245.0, -52.06, 5.5,
 300, 0, 0, 1, 0, 0);

-- Thunder Bluff bank
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`,
 `position_x`, `position_y`, `position_z`, `orientation`,
 `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`)
VALUES
(5127643, @Entry, 1, 1638, 5345, 1, 1, 0, 0,
 -1268.0, 28.0, 128.27, 4.5,
 300, 0, 0, 1, 0, 0);

-- Silvermoon City bank
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`,
 `position_x`, `position_y`, `position_z`, `orientation`,
 `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`)
VALUES
(5127644, @Entry, 530, 3487, 3487, 1, 1, 0, 0,
 9805.0, -7470.0, 13.64, 4.7,
 300, 0, 0, 1, 0, 0);

-- Shrine of Seven Stars (Alliance MoP hub)
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`,
 `position_x`, `position_y`, `position_z`, `orientation`,
 `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`)
VALUES
(5127637, @Entry, 870, 5840, 6552, 1, 1, 0, 0,
 748.0, 286.0, 521.5, 3.9,
 300, 0, 0, 1, 0, 0);

-- Shrine of Two Moons (Horde MoP hub)
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`,
 `position_x`, `position_y`, `position_z`, `orientation`,
 `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`)
VALUES
(5127638, @Entry, 870, 5841, 6554, 1, 1, 0, 0,
 1710.0, 1002.0, 489.09, 3.5,
 300, 0, 0, 1, 0, 0);
