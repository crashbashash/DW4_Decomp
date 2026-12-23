-- bck_e_infermo.lua
-- Called by the sequence SQ_BINDCK of the enemy Infermo, which checks whether it is still bound (held by a bind
-- technique, unable to act). If it is not, SQ_BEND lets it take up its usual way of moving again and stand; if it is,
-- nothing happens here. What starts SQ_BINDCK, and so when the check comes, is not shown in the scripts.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
