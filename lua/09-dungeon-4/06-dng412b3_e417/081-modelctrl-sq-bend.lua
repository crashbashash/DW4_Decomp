-- bck_e_mecha4.lua, bck_e_infermo.lua
-- Called by the sequences SQ_WAIT and SQ_WALK of e_mecha4 and SQ_BINDCK of e_infermo: brings the enemy back to its
-- usual way of moving through SQ_BEND, which shows nothing by itself. While it is still bound (status BIND) this is
-- left out, so that it stays held.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
