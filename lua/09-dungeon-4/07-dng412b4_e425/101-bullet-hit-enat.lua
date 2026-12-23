-- hit_g_dscrap.lua
-- Runs when one of the two g_dscrap objects is hit. A blow or technique of the element thunder destroys it, and
-- ded_g_dscrap.lua then keeps it from coming back; other elements only make it play a small hit. Techniques such as
-- Freeze, Power Down, sleep and bind (kinds 40040 to 40099) and attacks of enemies or traps (ENAT) do nothing. What
-- the object looks like is not known.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    if be:BLPgetAttackZokusei() == "thunder" then
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
