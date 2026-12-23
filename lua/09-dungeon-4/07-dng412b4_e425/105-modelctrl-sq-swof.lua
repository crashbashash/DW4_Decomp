-- bck_e_ldknight.lua
-- Called by LordKnightmon's sequences SQ_WAIT and SQ_WALK, so each time the boss stands or walks. Makes this copy of
-- him play SQ_SWOF, a switch-off sequence, unless he has the status BIND (held in place by a player's technique).
-- What SQ_SWOF switches off on him, and why not while he is bound, is not known; his shield sequence is started by
-- wht_e_ldknight.lua.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
end
