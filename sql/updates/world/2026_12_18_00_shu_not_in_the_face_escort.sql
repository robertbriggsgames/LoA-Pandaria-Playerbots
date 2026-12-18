-- WOW-156: Shu escort stalls mid-route (Talk → Follow Shu)
-- Host: v02uawowmop01p / loa_world
--
-- Quest players hit: 29774 "Not In the Face!" (Zygor often still shows the prior
-- Singing Pools guide title "The Lesson of the Balanced Rock" / "Follow Shu to
-- the Balanced Rock"). Quest 29663 itself has no Shu escort — only pole monks.
--
-- Flow:
--   Ji 55477 accepts 29774 → summons gossip Shu 55556 + Wugou 57760
--   Gossip on 55556 → credit 55548, summon walker 55558, despawn gossip
--   55558 SmartAI path 55558 → pause at Wugou → splash → wake credit 55547
--
-- Root cause:
--   Path 55558 had 12 points with several Z values ~1.5–2y above nearby ground
--   spawns and a post-splash loop (WP6–12) back through the pond. SmartAI
--   MovePoint defaults generatePath=true; incomplete/water-edge nav meshes
--   leave Shu idle mid-route before WAYPOINT_ENDED / despawn.
--
-- Fix (idempotent):
--   Land-hugging 5-point path ending at Wugou; WAYPOINT_ENDED on point 5;
--   Ground+Swim movement template for 55558.
--
-- Apply:
--   docker exec -e MYSQL_PWD=... -i pandaemu-db mysql -uroot loa_world < this.sql
-- Then recreate loa-world (waypoints + creature_template_movement load at boot).
-- reload smart_scripts alone is NOT enough for the waypoints table.

-- 1) Shorter land path: pool shore → Wugou (631.5, 3140.7, 87.84)
DELETE FROM `waypoints` WHERE `entry` = 55558;
INSERT INTO `waypoints`
(`entry`,`pointid`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`point_comment`)
VALUES
(55558, 1, 655.80, 3132.40, 88.55, NULL, 0, 'Shu - shore toward Wugou'),
(55558, 2, 642.40, 3126.20, 88.35, NULL, 0, 'Shu - south bank'),
(55558, 3, 630.80, 3127.40, 88.15, NULL, 0, 'Shu - toward Ji'),
(55558, 4, 626.20, 3134.60, 87.95, NULL, 0, 'Shu - approach Wugou'),
(55558, 5, 624.20, 3140.40, 87.85, NULL, 0, 'Shu - splash Wugou');

-- 2) End-of-path events must match last point id (was 12)
UPDATE `smart_scripts`
SET `event_param1` = 5,
    `comment` = 'Shu - On Waypoint Ended (point 5) - Cast Water Spirit Laugh'
WHERE `entryorguid` = 55558 AND `source_type` = 0 AND `id` = 7
  AND `event_type` = 58;

-- Keep WP5 pause/splash chain; tighten comment for operators
UPDATE `smart_scripts`
SET `comment` = 'Shu - On Waypoint 5 Reached - Waypoint Pause 6s (splash window)'
WHERE `entryorguid` = 55558 AND `source_type` = 0 AND `id` = 1
  AND `event_type` = 40;

-- 3) Ensure walker can use ground + water nav (no flight-only like Pool Shu 65493)
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 55558;
INSERT INTO `creature_template_movement`
(`CreatureId`,`Ground`,`Swim`,`Flight`,`Rooted`,`Chase`,`Random`,`InteractionPauseTimer`)
VALUES
(55558, 1, 1, 0, 0, NULL, NULL, NULL);

-- 4) Walker stays passive/immune so pond critters cannot freeze the escort
UPDATE `creature_template`
SET `unit_flags` = 33536,  -- IMMUNE_TO_PC|IMMUNE_TO_NPC|SWIMMING (spirit)
    `AIName` = 'SmartAI',
    `ScriptName` = ''
WHERE `entry` = 55558;
