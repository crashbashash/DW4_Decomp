-- bck_e_mecha4.lua
-- Called by the standing and walking sequences of the boss e_mecha4. Unless the boss is bound, it plays SQ_BEND,
-- which has no visible movement of its own: it sets the boss's usual way of moving (AIMAP) again and lets it stand.
-- So a boss whose bind is over can move again; while it is still bound nothing happens.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
