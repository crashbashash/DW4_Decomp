-- hit_g_dscrap.lua
-- Runs when a g_dscrap object, a piece of scrap in the dungeon, is hit. Only a hit of the element thunder, also a
-- thunder technique, destroys it (SQ_DDMG); any other just makes it react with the small-hit sequence. Techniques
-- that only leave a status (Freeze, Power Down, sleep, bind and the like) and the attacks of enemies or traps (ENAT)
-- do nothing.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    if be:BLPgetAttackZokusei() == "thunder" then
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
