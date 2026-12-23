-- bck_e_infermo.lua
-- Called by the sequence SQ_BINDCK of the enemy Infermo: unless this Infermo is bound, it plays SQ_BEND, in which one
-- sees nothing: it stands and takes up its usual way of moving again. A bound one cannot act, so it is left as it is.
-- When Infermo plays SQ_BINDCK is not known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
end
