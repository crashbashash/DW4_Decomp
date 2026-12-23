-- hit_g_d2bkstone.lua
-- Runs when the breakable stone (g_d2bkstone) is hit. Techniques like Freeze, Power Down, sleep and bind do nothing,
-- a charged blow breaks it at once, any other hit, also a fire or ice technique, takes 20 HP. When it breaks,
-- ded_g_d2bkstone.lua sets flag 138 for stone 0, so that this stone is not put into the stage again.
be:MDLsetDMGTurn(0)
-- Only techniques of the kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like) leave the stone
-- unharmed. Fire, ice, thunder, dark and poison techniques hit like any other blow.
if funcTechWazaHitCheck() == 1 then
else
    -- Asks for the charged blow (PCCA, kind 20000): 0 is any other hit, otherwise the stone loses all its HP.
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-20)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
