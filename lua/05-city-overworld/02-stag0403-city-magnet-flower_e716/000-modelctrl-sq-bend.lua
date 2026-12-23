-- bck_e_infermo.lua
-- Called by Infermo's sequence SQ_BINDCK, the check whether it is still bound. If it does not have the status BIND,
-- it plays SQ_BEND, which shows nothing: the enemy takes up its usual way of moving again and stands. While it is
-- bound nothing happens, so it stays held.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
