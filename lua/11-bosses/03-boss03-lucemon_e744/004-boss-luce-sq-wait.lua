-- gl2_f_luce.lua
-- Called by Lucemon's sequence SQ_MISSILECHK, before he fires: if his missile objects (x_035factn06a) 0, 1 and 2 are
-- all still there he goes back to waiting, otherwise he plays his missile sequence. A missile object breaks when it
-- lands a hit, so he does not fire while all three are still out.

-- Copy 0 is asked for twice, which changes nothing. Whether a fourth copy was meant is not known.
if be:MDLisLive("x_035factn06a", 0) == 1 and be:MDLisLive("x_035factn06a", 1) == 1 and be:MDLisLive("x_035factn06a", 2) == 1 and be:MDLisLive("x_035factn06a", 0) == 1 then
    be:sd("MODELCTRL", "f_luce", 0, "SQ_WAIT", 0)
else
    be:sd("MODELCTRL", "f_luce", 0, "SQ_MISSILE", 0)
end
