-- hit_g_bush01z02.lua, hit_g_bush02z02.lua, hit_g_woodencasez02.lua, hit_g_torchz02.lua, hit_g_bbarrelsz02.lua,
-- hit_g_bossymbolz02.lua, hit_g_darktower.lua
-- Works out a hit on breakable objects such as bushes, wooden cases, torches, barrels and the dark tower. A technique
-- does nothing; other hits take 50 HP or, if the helper for 'Tame' attacks recognises them, destroy the object at
-- once.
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
