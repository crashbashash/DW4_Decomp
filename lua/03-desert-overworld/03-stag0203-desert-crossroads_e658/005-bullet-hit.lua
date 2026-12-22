-- hit_e_mecha1.lua, hit_e_mecha2.lua
-- Works out a hit on the enemies e_mecha1 and e_mecha2: a PCBA bullet only pushes them, a failed hit check makes them
-- guard, any other hit takes a fixed 35 HP. With less than 30 HP left they are finished and experience is given.
if be:MDLgetBulletName() == "PCBA" then
    be:MDLsetSeq("SQ_PUSHED")
elseif be:BLTisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARD")
else
    be:MDLaddHp(-35)
    if be:MDLgetHp() >= 30 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
        be:MDLsetSeq("SQ_DDMG")
        be:BLTcalcEXPUp()
    end
end
