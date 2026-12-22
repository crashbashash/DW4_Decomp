-- hit_g_woodencasez01.lua, hit_g_torchz01.lua, hit_g_bossymbolz01.lua, hit_g_bush01z01.lua, hit_g_numez01.lua,
-- hit_g_bbarrelsz01.lua
-- Runs when a breakable object such as a wooden case, torch, bush or barrel is hit: techniques do nothing here, other
-- hits take 50 HP off or break it at once, and it plays the matching damage sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
