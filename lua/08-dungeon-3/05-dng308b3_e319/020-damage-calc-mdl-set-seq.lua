-- hit_g_dcellwall.lua
-- Runs when a g_dcellwall wall is hit: techniques like Freeze, Power Down, sleep or bind (kinds 40040 to 40099) do
-- nothing to it. Any other hit with the fire element, fire techniques included, destroys it; all other hits, also
-- ice, thunder, dark and poison techniques, only make it shake off a small hit.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLPgetAttackZokusei() == "fire" then
    be:MDLsetSeq("SQ_DDMG")
else
    be:MDLsetSeq("SQ_SDMG")
end
