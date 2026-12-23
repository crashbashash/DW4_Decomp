-- bck_e_infermo.lua, bck_e_mecha4.lua
-- Brings e_infermo and e_mecha4 back to their usual behaviour: unless the enemy is held by a bind effect, it plays
-- SQ_BEND, which shows nothing but makes it move in its usual way again. Called from SQ_BINDCK of e_infermo and from
-- SQ_WAIT and SQ_WALK of e_mecha4.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
