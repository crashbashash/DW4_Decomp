-- bck_f_devl1.lua, bck_e_mecha4bs.lua, bck_f_devl1b.lua
-- Called by a sequence of Devimon, an f_devl1b model or an e_mecha4bs enemy: ends the bound sequence with SQ_BEND
-- once that model no longer has the bind status.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
