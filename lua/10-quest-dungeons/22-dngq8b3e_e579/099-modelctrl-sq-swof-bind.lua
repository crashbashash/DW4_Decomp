-- bck_e_ldknight.lua
-- Called by the standing and walking sequences (SQ_WAIT, SQ_WALK) of the boss e_ldknight (LordKnightmon): sends the
-- boss into its sequence SQ_SWOF (switch off), unless it is bound (status BIND, it cannot act). What the boss does in
-- SQ_SWOF is not known.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
if be:MDLisStatus(infoName, ramNo, "BIND") == 0 then
    be:sd("MODELCTRL", infoName, ramNo, "SQ_SWOF", 0)
end
