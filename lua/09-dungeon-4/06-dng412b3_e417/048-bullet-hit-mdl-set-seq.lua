-- hit_g_dscrap.lua
-- Runs when the scrap object g_dscrap is hit. Techniques like Freeze, Power Down, sleep and bind (kinds 40040 to
-- 40099) and attacks of enemies or traps (ENAT) do nothing. A hit with the element thunder, also a technique,
-- destroys it; any other only makes it shake. Why thunder alone works is not said in the scripts. When it is
-- destroyed, ded_g_dscrap.lua sets that copy's flag, 156 to 159, so that it does not stand there again.
be:MDLsetDMGTurn(0)
-- Leaves out techniques of kinds 40040 to 40099 (Freeze, sleep, bind and the like); fire, thunder and other such
-- techniques count. ENAT is the attack of an enemy or a trap, kinds 70000 and up.
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    -- The element of the hit. BLP functions are otherwise used for enemies' hits on players; why this one is used
    -- here is not known.
    if be:BLPgetAttackZokusei() == "thunder" then
        -- It breaks up and vanishes.
        be:MDLsetSeq("SQ_DDMG")
    else
        -- The small reaction: it stays where it is, and no HP are taken.
        be:MDLsetSeq("SQ_SDMG")
    end
end
