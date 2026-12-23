-- bck_e_pharaoh.lua
-- Called from the sequence SQ_BINDCK of the boss Pharaohmon (e_pharaoh), which checks whether he is bound. If he is
-- free he plays SQ_BEND, which shows nothing but lets him take up his usual way of moving again; while he has the
-- status BIND he only stands in SQ_WAIT.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_BEND", 0)
else
    be:sd("MODELCTRL", infoName, ramNo, "SQ_WAIT", 0)
end
