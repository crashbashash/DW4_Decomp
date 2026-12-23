-- hit_f_luce2.lua
-- Works out a player's hit on f_luce2, the second model of the Lucemon fight, which Lucemon's sequences switch on and
-- off: guard, damage, or exit when its HP run out. A light or middle hit while Lucemon is not on the ground has a one
-- in two chance of setting g_dmgf, which rl2_f_luce.lua checks to decide whether Lucemon goes on waiting.
if not g_dmgf then
    g_dmgf = 0
end
-- PCBA is the push (SQ_ATCK3). It does nothing to f_luce2; the player who pushed is parried.
if be:MDLgetBulletName() == "PCBA" then
    be:MDLsetDMGTurn(0)
    local shootRamNo = be:BLTgetShootRamNo()
    be:sd("PLAYER", be:SYSgetPlayerName(shootRamNo), shootRamNo, "SQ_GUARDR", 0)
-- The hit does not land: f_luce2 guards.
elseif be:BLTisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARD")
else
    local isCritical = be:BLTisCritical()
    local damageValue = be:BLTgetDamageValue(isCritical)
    if damageValue == 0 then
        -- Always 0 here, so only the guard below ever runs; the other two branches are dead. In hit_f_luce.lua this
        -- value is the time of a status effect.
        local local_2 = 0
        if local_2 == 0 then
            be:MDLsetSeq("SQ_GUARD")
            be:BLTcalcSkillUp(0, 0)
        elseif local_2 < 0 then
            be:MDLsetDMGTurn(0)
            be:BLTcalcSkillUp(0, 0)
        else
            be:MDLsetDMGTurn(0)
            be:BLTcalcSkillUp(1, 0)
        end
    else
        be:BLTcalcSkillUp(1, isCritical)
        be:MDLaddHp(-damageValue)
        be:MDLdspDamage(damageValue)
        -- How it reacts: 0 small, 1 middle, 2 large, 3 dead. The first three look the same here.
        local damageRank = be:BLTgetDamageRank(be:MDLgetHp(), isCritical)
        if damageRank == 0 then
            be:MDLsetSeq("SQ_DAMAGE")
            -- g_Ground is 1 while Lucemon is on the ground. g_dmgf tells rl2_f_luce.lua that f_luce2 was hit; a large
            -- hit never sets it.
            if be:SYSgetRandom(2) == 0 and g_Ground ~= 1 then
                g_dmgf = 1
            end
        elseif damageRank == 1 then
            be:MDLsetSeq("SQ_DAMAGE")
            if be:SYSgetRandom(2) == 1 and g_Ground ~= 1 then
                g_dmgf = 1
            end
        elseif damageRank == 2 then
            be:MDLsetSeq("SQ_DAMAGE")
        elseif damageRank == 3 then
            -- HP used up: f_luce2 leaves. Its SQ_EXIT calls cha_f_luce2.lua, which makes Lucemon play SQ_SWITCH3.
            be:MDLsetSeq("SQ_EXIT")
            be:BLTcalcEXPUp()
        end
    end
end
