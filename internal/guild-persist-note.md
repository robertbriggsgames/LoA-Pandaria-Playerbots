# Guild member persist (WOW-142)

Live host applies the fix in `src/server/game/Guilds/Guild.cpp`:
1. Serialize profession recipe bytes as `uint32` decimals (not raw `uint8` chars).
2. Commit `guild_member` INSERT before profession UPDATE so a failed recipe write cannot roll back membership.

Root cause of logout loss: AddMember txn rollback after MySQL 1366 on `*_prof_recipes`.
