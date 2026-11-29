-- Quest NPCs that took damage then ooc-regen'd to full: faction was not hostile to players,
-- so _IsTargetAcceptable failed, threat went offline, SelectVictim EnterEvadeMode(OTHER),
-- then CREATURE_REGEN (MaxHP/3 per 2s) snapped the bar. No evade floating text.
UPDATE `creature_template` SET `faction`=2146 WHERE `entry`=44724; -- Twilight Landshaper (was 7)
UPDATE `creature_template` SET `faction`=16 WHERE `entry`=45380;   -- Ashtail (was 2200)
