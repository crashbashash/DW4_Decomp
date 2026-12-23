-- bck_e_ldknight.lua
-- Called while the boss LordKnightmon (e_ldknight) stands or walks (SQ_WAIT, SQ_WALK): unless a bind effect holds it,
-- that copy plays its switch-off sequence SQ_SWOF. Other enemies' bck_ scripts play SQ_BEND here, the return to their
-- usual behaviour. What SQ_SWOF shows or ends on this boss is not known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
end
