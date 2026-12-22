-- hit_e_goburi.lua
-- Runs when one of the two Goburi of the developers' stage is hit and raises the attacker's values: copy 0 gives
-- experience and 41 skill gains, copy 1 gives 501 skill gains. The Goburi then plays its hit motion and goes back to
-- sleep.
local ramNo = be:MDLgetRamNo()
local isCritical = be:BLTisCritical()
if ramNo == 0 then
    be:BLTcalcEXPUp()
    for i = 0, 40 do
        be:BLTcalcSkillUp(1, isCritical)
    end
elseif ramNo == 1 then
    for i = 0, 500 do
        be:BLTcalcSkillUp(1, isCritical)
    end
end
be:DMsetSD("MODELCTRL", "e_goburi", ramNo, "SQ_MDMG")
be:DMchkSD("MODELCTRL", "e_goburi", ramNo, "ISSEQNAME", "SQ_MDMG", "!=0")
be:DMsetSD("MODELCTRL", "e_goburi", ramNo, "SQ_SLEP")
be:DMrun()
